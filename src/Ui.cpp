/**
 * @file Ui.cpp
 * @brief The interface's drawing.
 * @author Rene Weller
 */
#include "Ui.h"

#include "Lang.h"
#include "Util.h"

#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <vector>

namespace zenith
{
namespace ui
{

const Color Ink = { 226, 236, 248, 255 };
const Color Dim = { 130, 150, 175, 255 };
const Color Accent = { 110, 200, 255, 255 };
const Color Gold = { 255, 205, 100, 255 };
const Color Warn = { 255, 90, 80, 255 };
const Color Good = { 120, 240, 150, 255 };

namespace
{

Font  g_font = {};
bool  g_has = false;
float g_textSize = 1.0f;
float g_smallest = 0.0f;   ///< the smallest text drawn since resetTextStats (pixels; 0 none)
std::string g_smallestWhat;
constexpr int Base = 72;   ///< the size the font is rendered at
Texture2D g_icon[(int)IconE::COUNT] = {};

using Outline = std::vector<Vector2>;

/** @return a circle (or an ellipse) as an outline */
Outline round( float cx, float cy, float rx, float ry )
{
    Outline o;
    for ( int i = 0; i < 48; ++i )
    {
        float a = 2.0f * PI * i / 48.0f;
        o.push_back( { cx + rx * std::cos( a ), cy + ry * std::sin( a ) } );
    }
    return o;
}

/** @return an outline turned by quarters to the right */
Outline turned( Outline o, int quarters )
{
    for ( Vector2 &p : o )
        for ( int q = 0; q < quarters; ++q ) p = { -p.y, p.x };
    return o;
}

/**
 * @brief A white sign from outlines in -1..1 (y down); where outlines lie over each other they cut holes.
 * @param[in] shape  the outlines
 * @return the picture, with smaller ones for small sizes
 */
Texture2D makeIcon( const std::vector<Outline> &shape )
{
    constexpr int Size = 64, Sub = 4;
    Image         img = GenImageColor( Size, Size, { 255, 255, 255, 0 } );
    Color        *px = (Color *)img.data;
    for ( int y = 0; y < Size; ++y )
        for ( int x = 0; x < Size; ++x )
        {
            int in = 0;
            for ( int s = 0; s < Sub * Sub; ++s )
            {
                float u = ( x + ( s % Sub + 0.5f ) / Sub ) / Size * 2.0f - 1.0f, v = ( y + ( s / Sub + 0.5f ) / Sub ) / Size * 2.0f - 1.0f;
                bool  inside = false;
                for ( const Outline &o : shape )
                    for ( size_t i = 0, j = o.size() - 1; i < o.size(); j = i++ )
                        if ( ( o[i].y > v ) != ( o[j].y > v ) && u < ( o[j].x - o[i].x ) * ( v - o[i].y ) / ( o[j].y - o[i].y ) + o[i].x )
                            inside = !inside;
                in += inside ? 1 : 0;
            }
            px[y * Size + x].a = (unsigned char)( 255 * in / ( Sub * Sub ) );
        }
    Texture2D t = LoadTextureFromImage( img );
    UnloadImage( img );
    GenTextureMipmaps( &t );
    SetTextureFilter( t, TEXTURE_FILTER_TRILINEAR );
    return t;
}

void makeIcons()
{
    const Outline arrow = { { 0, -0.9f }, { 0.76f, -0.08f }, { 0.28f, -0.08f }, { 0.28f, 0.86f }, { -0.28f, 0.86f }, { -0.28f, -0.08f }, { -0.76f, -0.08f } };
    const float   a = 0.27f, b = 0.86f;
    auto          make = []( IconE i, const std::vector<Outline> &shape ) { g_icon[(int)i] = makeIcon( shape ); };
    make( IconE::SHIELD, { round( 0, 0, 0.84f, 0.84f ), round( 0, 0, 0.52f, 0.52f ) } );
    make( IconE::ARMOUR, { { { -a, -b }, { a, -b }, { a, -a }, { b, -a }, { b, a }, { a, a }, { a, b }, { -a, b }, { -a, a }, { -b, a }, { -b, -a }, { -a, -a } } } );
    make( IconE::ENERGY, { { { 0.22f, -0.95f }, { -0.58f, 0.14f }, { -0.06f, 0.14f }, { -0.22f, 0.95f }, { 0.58f, -0.2f }, { 0.06f, -0.2f } } } );
    make( IconE::FRONT, { arrow } );
    make( IconE::RIGHT, { turned( arrow, 1 ) } );
    make( IconE::REAR, { turned( arrow, 2 ) } );
    make( IconE::LEFT, { turned( arrow, 3 ) } );
    make( IconE::SPECIAL, { { { 0, -0.95f }, { 0.22f, -0.22f }, { 0.95f, 0 }, { 0.22f, 0.22f }, { 0, 0.95f }, { -0.22f, 0.22f }, { -0.95f, 0 }, { -0.22f, -0.22f } } } );
    make( IconE::SHIP, { { { 0, -0.95f }, { 0.2f, -0.15f }, { 0.9f, 0.5f }, { 0.9f, 0.78f }, { 0.24f, 0.56f }, { 0.18f, 0.9f }, { -0.18f, 0.9f },
                           { -0.24f, 0.56f }, { -0.9f, 0.78f }, { -0.9f, 0.5f }, { -0.2f, -0.15f } } } );
    make( IconE::COIN, { round( 0, 0, 0.88f, 0.88f ), round( 0, 0, 0.64f, 0.64f ), { { 0, -0.42f }, { 0.36f, 0 }, { 0, 0.42f }, { -0.36f, 0 } } } );
    make( IconE::CHAIN, { round( -0.4f, 0, 0.56f, 0.44f ), round( -0.4f, 0, 0.33f, 0.21f ), round( 0.4f, 0, 0.56f, 0.44f ), round( 0.4f, 0, 0.33f, 0.21f ) } );
    make( IconE::TARGET, { { { 0, -0.95f }, { 0.95f, 0 }, { 0, 0.95f }, { -0.95f, 0 } }, { { 0, -0.62f }, { 0.62f, 0 }, { 0, 0.62f }, { -0.62f, 0 } },
                           round( 0, 0, 0.24f, 0.24f ) } );
}

}   // namespace

void init( const std::string &assets )
{
    // Latin-1 and the few marks the texts use.
    std::vector<int> cps;
    for ( int c = 32; c < 127; ++c ) cps.push_back( c );
    for ( int c = 160; c < 384; ++c ) cps.push_back( c );   // Latin-1 and Latin Extended-A (names like Ilić)
    for ( int c : { 0x2013, 0x2014, 0x2018, 0x2019, 0x201A, 0x201C, 0x201D, 0x201E, 0x2026, 0x2022, 0x2192, 0x2190,
                    0x2191, 0x2193, 0x00B7, 0x2122, 0x221E, 0x00D7, 0x25B2, 0x25BC, 0x25C6, 0x2605, 0x2212 } )
        cps.push_back( c );
    std::string path = assets + "/fonts/Barlow-Regular.ttf";
    if ( FileExists( path.c_str() ) )
    {
        g_font = LoadFontEx( path.c_str(), Base, cps.data(), (int)cps.size() );
        GenTextureMipmaps( &g_font.texture );
        SetTextureFilter( g_font.texture, TEXTURE_FILTER_TRILINEAR );
        g_has = true;
    }
    else
        g_font = GetFontDefault();
    makeIcons();
}

void shutdown()
{
    if ( g_has ) UnloadFont( g_font );
    g_has = false;
    for ( Texture2D &t : g_icon ) UnloadTexture( t );
}

void setTextSize( float s ) { g_textSize = s; }

float textSize() { return g_textSize; }

float smallest() { return 15.0f * 1080.0f / 800.0f / std::max( 0.1f, g_textSize ); }

float k() { return GetScreenHeight() / 1080.0f; }

static float px( float size ) { return size * k() * g_textSize; }

float width( const std::string &s, float size )
{
    return MeasureTextEx( g_font, s.c_str(), px( size ), px( size ) * 0.02f ).x;
}

float height( float size ) { return px( size ); }

float text( const std::string &s0, float x, float y, float size, Color c, AlignE align )
{
    // Every text is looked up in the language's table (a whole literal is its own key; data texts, numbers and
    // texts built of parts pass unchanged).
    const std::string s = T( s0 );
    if ( !s.empty() && ( g_smallest <= 0.0f || px( size ) < g_smallest ) )
    {
        g_smallest = px( size );
        g_smallestWhat = s;
    }
    float w = width( s, size );
    if ( align == AlignE::CENTER ) x -= w * 0.5f;
    else if ( align == AlignE::RIGHT ) x -= w;
    DrawTextEx( g_font, s.c_str(), { std::floor( x ), std::floor( y ) }, px( size ), px( size ) * 0.02f, c );
    return w;
}

void resetTextStats()
{
    g_smallest = 0.0f;
    g_smallestWhat.clear();
}

float smallestText( std::string &what )
{
    what = g_smallestWhat;
    return g_smallest;
}

std::vector<std::string> wrap( const std::string &s, float w, float size )
{
    std::vector<std::string> out;
    std::string              line, word;
    auto                     flush = [&]() {
        if ( word.empty() ) return;
        std::string tryLine = line.empty() ? word : line + " " + word;
        if ( !line.empty() && width( tryLine, size ) > w )
        {
            out.push_back( line );
            line = word;
        }
        else
            line = tryLine;
        word.clear();
    };
    for ( char c : s )
    {
        if ( c == ' ' )
            flush();
        else if ( c == '\n' )
        {
            flush();
            out.push_back( line );
            line.clear();
        }
        else
            word += c;
    }
    flush();
    if ( !line.empty() ) out.push_back( line );
    return out;
}

void panel( Rectangle r, float alpha, Color edge )
{
    DrawRectangleGradientV( (int)r.x, (int)r.y, (int)r.width, (int)r.height, { 10, 16, 30, (unsigned char)( 255 * alpha ) },
                            { 4, 8, 16, (unsigned char)( 255 * alpha ) } );
    DrawRectangleLinesEx( r, std::max( 1.0f, k() * 1.5f ), { edge.r, edge.g, edge.b, 140 } );
    // Corner marks.
    float c = 14 * k(), t = std::max( 2.0f, 3 * k() );
    Color e = { edge.r, edge.g, edge.b, 230 };
    DrawRectangleRec( { r.x, r.y, c, t }, e );
    DrawRectangleRec( { r.x, r.y, t, c }, e );
    DrawRectangleRec( { r.x + r.width - c, r.y + r.height - t, c, t }, e );
    DrawRectangleRec( { r.x + r.width - t, r.y + r.height - c, t, c }, e );
}

void bar( Rectangle r, float share, Color c, Color back )
{
    share = share < 0 ? 0 : share > 1 ? 1 : share;
    DrawRectangleRec( r, back );
    Rectangle f = { r.x, r.y, r.width * share, r.height };
    DrawRectangleGradientH( (int)f.x, (int)f.y, (int)f.width, (int)f.height, { (unsigned char)( c.r * 0.6f ), (unsigned char)( c.g * 0.6f ), (unsigned char)( c.b * 0.6f ), 255 }, c );
    DrawRectangleLinesEx( r, std::max( 1.0f, k() ), { 255, 255, 255, 50 } );
}

void pips( float x, float y, int n, int max, float size, Color on, Color off )
{
    float s = size * k(), gap = s * 0.3f;
    for ( int i = 0; i < max; ++i )
    {
        Rectangle r = { x + i * ( s + gap ), y, s, s * 1.4f };
        DrawRectangleRec( r, i < n ? on : off );
    }
}

void icon( IconE i, float x, float y, float size, Color c )
{
    const Texture2D &t = g_icon[(int)i];
    DrawTexturePro( t, { 0, 0, (float)t.width, (float)t.height }, { std::floor( x ), std::floor( y ), size, size }, { 0, 0 }, 0, c );
}

void gauge( Rectangle r, float share, Color c )
{
    share = share < 0 ? 0 : share > 1 ? 1 : share;
    float line = std::max( 1.0f, std::floor( k() * 1.5f ) );
    DrawRectangleRec( r, { 14, 20, 32, 230 } );
    float w = std::floor( r.width * share + 0.5f );
    if ( w > 0 )
    {
        DrawRectangleGradientEx( { r.x, r.y, w, r.height }, scaleColor( c, 0.62f ), scaleColor( c, 0.42f ), scaleColor( c, 0.78f ), c );
        DrawRectangleRec( { r.x + std::max( 0.0f, w - 2 * line ), r.y, std::min( w, 2 * line ), r.height }, mixColor( c, WHITE, 0.55f ) );
    }
    for ( int q = 1; q < 4; ++q ) DrawRectangleRec( { std::floor( r.x + r.width * q / 4.0f ), r.y, line, r.height }, { 4, 8, 16, 150 } );
    DrawRectangleLinesEx( r, line, { 150, 190, 230, 70 } );
}

void segments( Rectangle r, int n, int max, Color on )
{
    float gap = std::max( 1.0f, std::floor( 3 * k() ) ), w = ( r.width - gap * ( max - 1 ) ) / max;
    for ( int i = 0; i < max; ++i )
    {
        float x0 = std::floor( r.x + i * ( w + gap ) ), x1 = std::floor( r.x + i * ( w + gap ) + w );
        DrawRectangleRec( { x0, r.y, x1 - x0, r.height }, i < n ? on : Color{ 40, 52, 74, 230 } );
    }
}

void rule( float x, float y, float w, Color c )
{
    float line = std::max( 1.0f, std::floor( k() * 1.5f ) );
    DrawRectangleGradientH( (int)x, (int)y, (int)w, (int)line, { c.r, c.g, c.b, 110 }, { c.r, c.g, c.b, 10 } );
    DrawRectangleRec( { std::floor( x ), std::floor( y ), 18 * k(), line * 2 }, { c.r, c.g, c.b, 200 } );
}

void highlight( Rectangle r, float t )
{
    float a = 0.55f + 0.2f * std::sin( t * 6.0f );
    DrawRectangleGradientH( (int)r.x, (int)r.y, (int)r.width, (int)r.height, { 60, 150, 230, (unsigned char)( 120 * a ) }, { 60, 150, 230, 0 } );
    DrawRectangleRec( { r.x, r.y, std::max( 2.0f, 4 * k() ), r.height }, Accent );
}

}   // namespace ui
}   // namespace zenith
