#include "Film.h"

#if ZENITH_FILM

#include <dav1d/dav1d.h>

#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <thread>

namespace zenith
{

namespace
{

unsigned u16( const unsigned char *p ) { return (unsigned)p[0] | (unsigned)p[1] << 8; }
unsigned u32( const unsigned char *p ) { return u16( p ) | u16( p + 2 ) << 16; }

}   // namespace

Film::~Film() { close(); }

bool Film::exists( const std::string &base ) { return FileExists( ( base + ".ivf" ).c_str() ); }

bool Film::open( const std::string &base, float volume )
{
    close();
    // IVF: a 32-byte header ("DKIF", version, header size, "AV01", width, height, time base), then frames of a 12-byte
    // header (size, time stamp) and the AV1 data.
    FILE *f = fopen( ( base + ".ivf" ).c_str(), "rb" );
    if ( !f ) return false;
    fseek( f, 0, SEEK_END );
    long n = ftell( f );
    fseek( f, 0, SEEK_SET );
    m_file.resize( n > 0 ? (size_t)n : 0 );
    size_t got = m_file.empty() ? 0 : fread( m_file.data(), 1, m_file.size(), f );
    fclose( f );
    if ( got < 32 || memcmp( m_file.data(), "DKIF", 4 ) != 0 || memcmp( m_file.data() + 8, "AV01", 4 ) != 0 )
    {
        m_file.clear();
        return false;
    }
    m_pos = u16( m_file.data() + 6 );
    unsigned rate = u32( m_file.data() + 16 ), scale = u32( m_file.data() + 20 );
    m_fps = rate && scale ? (float)rate / (float)scale : 25.0f;
    if ( m_fps < 1.0f || m_fps > 120.0f ) m_fps = 25.0f;

    Dav1dSettings s;
    dav1d_default_settings( &s );
    s.n_threads = (int)std::clamp( std::thread::hardware_concurrency() / 2u, 2u, 6u );
    s.max_frame_delay = 2;
    if ( dav1d_open( &m_ctx, &s ) != 0 )
    {
        m_ctx = nullptr;
        m_file.clear();
        return false;
    }
    m_shown = -1;
    m_t = 0.0f;
    m_ended = false;
    std::string snd = base + ".ogg";
    if ( FileExists( snd.c_str() ) && IsAudioDeviceReady() )
    {
        m_sound = LoadMusicStream( snd.c_str() );
        m_hasSound = IsMusicValid( m_sound );
        if ( m_hasSound )
        {
            m_sound.looping = false;
            SetMusicVolume( m_sound, volume );
            PlayMusicStream( m_sound );
        }
    }
    // The first picture at once (its size makes the texture).
    if ( !nextPicture() )
    {
        close();
        return false;
    }
    m_shown = 0;
    return true;
}

void Film::close()
{
    if ( m_pending.sz ) dav1d_data_unref( &m_pending );
    m_pending = {};
    if ( m_ctx ) dav1d_close( &m_ctx );
    m_ctx = nullptr;
    if ( m_tex.id ) UnloadTexture( m_tex );
    m_tex = {};
    if ( m_hasSound )
    {
        StopMusicStream( m_sound );
        UnloadMusicStream( m_sound );
    }
    m_hasSound = false;
    m_file.clear();
    m_rgba.clear();
    m_pos = 32;
    m_w = m_h = 0;
}

bool Film::nextPicture()
{
    Dav1dPicture pic = {};
    for ( ;; )
    {
        int r = dav1d_get_picture( m_ctx, &pic );
        if ( r == 0 ) break;
        if ( r != DAV1D_ERR( EAGAIN ) ) return false;
        // The decoder wants data: the frame held back, else the next one of the file. When the file is read, what
        // the decoder still holds comes out on the calls above (it drains when nothing new is sent).
        if ( m_pending.sz == 0 )
        {
            if ( m_pos + 12 > m_file.size() )
            {
                if ( m_ended ) return false;
                m_ended = true;
                continue;
            }
            size_t size = u32( m_file.data() + m_pos );
            if ( m_pos + 12 + size > m_file.size() ) return false;
            uint8_t *buf = dav1d_data_create( &m_pending, size );
            if ( !buf ) return false;
            memcpy( buf, m_file.data() + m_pos + 12, size );
            m_pos += 12 + size;
        }
        int e = dav1d_send_data( m_ctx, &m_pending );
        if ( e != 0 && e != DAV1D_ERR( EAGAIN ) ) return false;
    }
    if ( pic.p.layout != DAV1D_PIXEL_LAYOUT_I420 || pic.p.bpc != 8 )
    {
        dav1d_picture_unref( &pic );
        return false;
    }
    int w = pic.p.w, h = pic.p.h;
    bool window = IsWindowReady();
    if ( w != m_w || h != m_h || ( window && !m_tex.id ) )
    {
        if ( m_tex.id ) UnloadTexture( m_tex );
        m_tex = {};
        m_w = w;
        m_h = h;
        if ( window )
        {
            Image img = GenImageColor( w, h, BLACK );
            m_tex = LoadTextureFromImage( img );
            UnloadImage( img );
            SetTextureFilter( m_tex, TEXTURE_FILTER_BILINEAR );
        }
        m_rgba.assign( (size_t)w * h * 4, 255 );
    }
    // I420 to RGBA (BT.601, limited range), in fixed point.
    const uint8_t *Y = (const uint8_t *)pic.data[0], *U = (const uint8_t *)pic.data[1], *V = (const uint8_t *)pic.data[2];
    ptrdiff_t      ys = pic.stride[0], cs = pic.stride[1];
    for ( int y = 0; y < h; ++y )
    {
        unsigned char *o = m_rgba.data() + (size_t)y * w * 4;
        const uint8_t *yr = Y + y * ys, *ur = U + ( y >> 1 ) * cs, *vr = V + ( y >> 1 ) * cs;
        for ( int x = 0; x < w; ++x, o += 4 )
        {
            int c = 298 * ( yr[x] - 16 ), d = ur[x >> 1] - 128, e = vr[x >> 1] - 128;
            o[0] = (unsigned char)std::clamp( ( c + 409 * e + 128 ) >> 8, 0, 255 );
            o[1] = (unsigned char)std::clamp( ( c - 100 * d - 208 * e + 128 ) >> 8, 0, 255 );
            o[2] = (unsigned char)std::clamp( ( c + 516 * d + 128 ) >> 8, 0, 255 );
        }
    }
    dav1d_picture_unref( &pic );
    if ( m_tex.id ) UpdateTexture( m_tex, m_rgba.data() );
    return true;
}

bool Film::update( float dt )
{
    if ( !m_ctx ) return false;
    // The sound sets the time (the picture never runs ahead of it); without sound, the clock.
    if ( m_hasSound )
    {
        UpdateMusicStream( m_sound );
        m_t = IsMusicStreamPlaying( m_sound ) ? GetMusicTimePlayed( m_sound ) : m_t + dt;
    }
    else
        m_t += dt;
    int want = (int)( m_t * m_fps );
    // At most a few pictures a frame: a slow machine skips ahead rather than freezing.
    for ( int i = 0; m_shown < want && i < 4; ++i )
    {
        if ( !nextPicture() ) return false;
        ++m_shown;
    }
    return true;
}

void Film::draw( int w, int h ) const
{
    ClearBackground( BLACK );
    if ( !m_tex.id ) return;
    float k = std::min( (float)w / m_w, (float)h / m_h );
    float dw = m_w * k, dh = m_h * k;
    DrawTexturePro( m_tex, { 0, 0, (float)m_w, (float)m_h }, { ( w - dw ) * 0.5f, ( h - dh ) * 0.5f, dw, dh }, { 0, 0 }, 0, WHITE );
}

}   // namespace zenith

#else   // a part without films

namespace zenith
{

Film::~Film() = default;
bool Film::open( const std::string &, float ) { return false; }
void Film::close() {}
bool Film::update( float ) { return false; }
void Film::draw( int, int ) const {}
bool Film::exists( const std::string & ) { return false; }

}   // namespace zenith

#endif
