/**
 * @file TerrainShift.cpp
 * @brief The border between two grounds, and the Terrain that keeps both while it is in view.
 * @author Rene Weller
 */
#include "Render.h"
#include "TerrainBuild.h"
#include "TerrainMore.h"

#include <rlgl.h>

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace zenith
{

using namespace ground;

GroundBorder::KindE GroundBorder::kindOf( const std::string &name )
{
    static const std::pair<const char *, KindE> names[] = { { "ragged", KindE::RAGGED }, { "coast", KindE::COAST }, { "river", KindE::RIVER },
                                                            { "wall", KindE::WALL },     { "melt", KindE::MELT } };
    for ( const auto &[n, k] : names )
        if ( name == n ) return k;
    return KindE::NONE;
}

float GroundBorder::reach() const
{
    return m_kind == KindE::COAST ? 135.0f : m_kind == KindE::RAGGED ? 85.0f : m_kind == KindE::RIVER ? 75.0f : m_kind == KindE::WALL ? 45.0f : 40.0f;
}

// The shader's borderD() works out the same line (and roughens it by a few units).
float GroundBorder::distance( float x, float g ) const
{
    float a = ( m_seed % 97 ) * 0.0648f, b = ( m_seed % 89 ) * 0.0706f, d = g - m_g;
    switch ( m_kind )
    {
    case KindE::COAST: return d - 78.0f * exact::sin( x * 0.0072f + a ) - 34.0f * exact::sin( x * 0.0191f + b ) - 14.0f * exact::sin( x * 0.047f + a );
    case KindE::RAGGED: return d - 42.0f * exact::sin( x * 0.0083f + a ) - 22.0f * exact::sin( x * 0.023f + b ) - 11.0f * exact::sin( x * 0.061f + a );
    case KindE::RIVER: return d - 46.0f * exact::sin( x * 0.0064f + a ) - 20.0f * exact::sin( x * 0.0173f + b );
    case KindE::WALL: return d - ( std::floor( hashf( (int)std::floor( ( x + 4000.0f ) / 140.0f ), 9, m_seed % 1000 ) * 3.0f ) - 1.0f ) * 36.0f;
    default: return d - 24.0f * exact::sin( x * 0.006f + a );
    }
}

uint32_t GroundShift::seedOf( uint32_t level, const std::string &theme )
{
    uint32_t h = 2166136261u ^ level;
    for ( char c : theme ) h = ( h ^ (unsigned char)c ) * 16777619u;
    return ( h & 0x7fffffffu ) + 1u;
}

// ---------------------------------------------------------------------------------------------------------------
// The shape near a border.
// ---------------------------------------------------------------------------------------------------------------

void Terrain::setBorder( const GroundBorder &b, int side, const Terrain *other )
{
    m_border = b;
    m_borderSide = side;
    m_other = other;
}

float Terrain::borderShare( float x, float g ) const
{
    if ( m_borderSide == 0 ) return 0.0f;
    return 1.0f - smooth( 0.0f, BorderBlend, std::fabs( m_border.distance( x, g ) ) );
}

float Terrain::rawHeight( float x, float g ) const
{
    if ( m_other && !m_look.m_space && !m_other->m_look.m_space && sideOf( x, g ) < 0.0f ) return m_other->rawHeight( x, g );
    float own = ownHeight( x, g ), k = borderShare( x, g );
    if ( k <= 0.0f || m_look.m_space ) return own;
    // Where a ground ends in space it bends down, as a moon does; a built one just ends.
    if ( m_other && m_other->m_look.m_space ) return own - ( m_border.m_kind == GroundBorder::KindE::WALL ? 0.0f : 90.0f * k * k );
    // At the border both grounds lie at one height, dry on both sides (a river's bed lower): so no gap opens between them,
    // and what fills their low places ends before it.
    auto  level = []( const Terrain &t ) { return t.m_water > -1e8f && !t.m_look.m_space ? t.m_water * t.m_relief : -1e9f; };
    float next = m_other ? m_other->ownHeight( x, g ) : own, wl = std::max( level( *this ), m_other ? level( *m_other ) : -1e9f );
    float meet = clampf( ( own + next ) * 0.5f, -45.0f, 45.0f );
    if ( wl > -1e8f ) meet = std::max( meet, wl + 3.0f );
    if ( m_border.m_kind == GroundBorder::KindE::RIVER ) meet -= 11.0f * ( 1.0f - smooth( 8.0f, 34.0f, std::fabs( m_border.distance( x, g ) ) ) );
    return lerpf( own, meet, k );
}

GroundBorder::KindE Terrain::borderBetween( const Terrain &from, const Terrain &to )
{
    // A sea has a coast; what is built ends at a wall; wild grounds run into each other.
    auto sea = []( const Terrain &t ) { return !t.m_look.m_space && t.m_fluid == FluidE::WATER && t.m_water >= -0.1f; };
    auto made = []( const Terrain &t ) {
        return t.m_style == StyleE::PLATING || t.m_style == StyleE::FOUNDRY || ( t.m_style >= StyleE::HULL && t.m_style <= StyleE::CRUCIBLE ) ||
               isBuilt( t.m_kind );
    };
    if ( from.m_look.m_space && to.m_look.m_space ) return GroundBorder::KindE::MELT;
    if ( sea( from ) != sea( to ) ) return GroundBorder::KindE::COAST;
    if ( made( from ) || made( to ) ) return GroundBorder::KindE::WALL;
    return sea( from ) ? GroundBorder::KindE::MELT : GroundBorder::KindE::RAGGED;
}

float Terrain::sideOf( float x, float g ) const { return m_borderSide == 0 ? 1e6f : m_border.distance( x, g ) * (float)m_borderSide; }

// ---------------------------------------------------------------------------------------------------------------
// Both grounds in the picture.
// ---------------------------------------------------------------------------------------------------------------

const char *BorderFs = R"(
uniform int borderKind;     // 0 none, 1 ragged, 2 coast, 3 river, 4 wall, 5 melt
uniform float borderSide;   // -1 this is the old ground, 1 the new one, 0 no border
uniform vec3 borderAt;      // where it lies, its two phases
uniform int borderSeed;
uniform float borderMask;   // 1: this ground is drawn over the other and fades out at the border
uniform vec4 borderCol;     // the wall's or the river's colour, the river's glow
float g_alpha = 1.0;

float bih( ivec2 p )
{
    uint h = uint( p.x ) * 374761393u + uint( p.y ) * 668265263u + uint( borderSeed ) * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    h ^= h >> 16;
    return float( h & 0xffffffu ) / 16777215.0;
}
// The distance to the border, positive on the new ground (GroundBorder::distance, with a rough edge).
float borderD( vec2 p )
{
    float a = borderAt.y, b = borderAt.z, d = p.y - borderAt.x;
    if ( borderKind == 2 ) return d - 78.0 * sin( p.x * 0.0072 + a ) - 34.0 * sin( p.x * 0.0191 + b ) - 14.0 * sin( p.x * 0.047 + a ) + 22.0 * ( fbm3( p / 27.0 ) - 0.5 );
    if ( borderKind == 1 ) return d - 42.0 * sin( p.x * 0.0083 + a ) - 22.0 * sin( p.x * 0.023 + b ) - 11.0 * sin( p.x * 0.061 + a ) + 46.0 * ( fbm3( p / 31.0 ) - 0.5 ) + 13.0 * ( vn( p / 6.0 ) - 0.5 );
    if ( borderKind == 3 ) return d - 46.0 * sin( p.x * 0.0064 + a ) - 20.0 * sin( p.x * 0.0173 + b ) + 13.0 * ( fbm3( p / 33.0 ) - 0.5 );
    if ( borderKind == 4 )
    {
        // Runs of wall and the corners between them.
        float c = ( p.x + 4000.0 ) / 140.0, i = floor( c ), f = ( c - i ) * 140.0;
        float o = ( floor( bih( ivec2( int( i ), 9 ) ) * 3.0 ) - 1.0 ) * 36.0, l = ( floor( bih( ivec2( int( i ) - 1, 9 ) ) * 3.0 ) - 1.0 ) * 36.0,
              r = ( floor( bih( ivec2( int( i ) + 1, 9 ) ) * 3.0 ) - 1.0 ) * 36.0;
        float s1 = d - o;
        float dl = ( d - l ) * s1 < 0.0 ? f : length( vec2( f, min( abs( d - l ), abs( s1 ) ) ) );
        float dr = ( d - r ) * s1 < 0.0 ? 140.0 - f : length( vec2( 140.0 - f, min( abs( d - r ), abs( s1 ) ) ) );
        if ( l == o ) dl = 1e3;
        if ( r == o ) dr = 1e3;
        return sign( s1 ) * min( abs( s1 ), min( dl, dr ) );
    }
    return d - 24.0 * sin( p.x * 0.006 + a ) + 150.0 * ( fbm3( p / 74.0 ) - 0.5 ) + 40.0 * ( vn( p / 11.0 ) - 0.5 );
}
// How much of this ground is there; false: nothing.
bool borderCut( vec2 p, out float bd )
{
    bd = 1e5;
    if ( borderSide == 0.0 ) return true;
    bd = borderD( p ) * borderSide;
    float wide = borderKind == 5 ? 55.0 : borderKind == 4 ? 0.7 : borderKind == 2 ? 3.0 : 1.4;
    if ( borderMask > 0.5 ) g_alpha = smoothstep( -wide, wide, bd );
    else if ( bd < -wide - 4.0 ) return false;
    return g_alpha > 0.004;
}
void borderPaint( inout Surf s, vec2 p, float bd )
{
    if ( borderSide == 0.0 || bd > 60.0 ) return;
    float toSun = -sunDir.z * -1.0 * borderSide;   // above 0: the shadow of what stands on the border falls to this side
    if ( borderKind == 1 )
    {
        // The new one lies on the old one: a shadow under its edge, its own rim lighter.
        if ( borderSide < 0.0 ) { float u = 1.0 - smoothstep( 0.0, 9.0, bd ); s.sun *= 1.0 - 0.6 * u; s.ao *= 1.0 - 0.3 * u; }
        else s.alb *= 1.0 + 0.3 * ( 1.0 - smoothstep( 0.5, 3.0, bd ) );
    }
    else if ( borderKind == 2 )
    {
        // Sand to both sides, and on the wet side lines of foam coming in.
        bool wet = waterH > -1e5;
        float n = vn( p / 13.0 );
        float sandK = 1.0 - smoothstep( wet ? 2.0 : 9.0, wet ? 7.0 : 20.0 + 9.0 * n, bd );
        vec3 sand = borderCol.rgb * ( 0.85 + 0.25 * vn( p / 3.0 ) );
        s.alb = mix( s.alb, sand, sandK * 0.9 );
        s.n = normalize( mix( s.n, vec3( 0.0, 1.0, 0.0 ), sandK * 0.7 ) );
        s.emit *= 1.0 - sandK;
        s.spec *= 1.0 - sandK;
        if ( wet )
        {
            float w = smoothstep( 0.55, 1.0, sin( bd * 0.33 + time * 0.9 + n * 3.0 ) ) * smoothstep( 5.0, 9.0, bd ) * ( 1.0 - smoothstep( 14.0, 40.0, bd ) );
            float line1 = 1.0 - smoothstep( 0.6, 2.6, abs( bd - 6.5 - 1.6 * sin( time * 0.7 + p.x * 0.03 ) ) );
            s.alb = mix( s.alb, vec3( 0.72, 0.77, 0.8 ), clamp( line1 * 0.8 + w * 0.4 * n * 1.6, 0.0, 0.85 ) );
        }
    }
    else if ( borderKind == 3 )
    {
        float w = 15.0 + 7.0 * vn( vec2( p.x / 60.0, 3.0 ) ), in1 = 1.0 - smoothstep( w - 1.2, w + 1.2, bd );
        s.alb *= 1.0 - 0.4 * ( 1.0 - smoothstep( w, w + 9.0, bd ) );
        s.alb = mix( s.alb, borderCol.rgb * 0.6 + 0.12, ( 1.0 - smoothstep( 0.8, 2.2, abs( bd - w - 1.0 ) ) ) * 0.4 );
        if ( in1 > 0.0 )
        {
            vec2 q = vec2( p.x / 21.0 + time * 0.35, bd / 6.0 );
            float flow = vn( q ) * 0.6 + vn( q * vec2( 2.1, 2.0 ) + 7.0 ) * 0.4;
            vec3 c = borderCol.rgb * ( 0.55 + 0.7 * flow );
            float foam = smoothstep( 0.62, 0.8, flow ) * ( 1.0 - smoothstep( 1.0, 7.0, w - bd ) );
            c = mix( c, vec3( 0.68, 0.73, 0.76 ), foam * 0.5 * ( 1.0 - borderCol.a ) );
            s.alb = mix( s.alb, borderCol.a > 0.1 ? vec3( 0.03 ) : c, in1 );
            s.emit = mix( s.emit, borderCol.rgb * smoothstep( 0.3, 0.8, flow ) * borderCol.a, in1 );
            s.n = normalize( mix( s.n, vec3( ( flow - 0.5 ) * 0.4, 1.0, 0.0 ), in1 ) );
            s.spec = mix( s.spec, 0.4, in1 );
            s.gloss = mix( s.gloss, 140.0, in1 );
            s.sun = mix( s.sun, 1.0, in1 );
        }
    }
    else if ( borderKind == 4 )
    {
        float W = 8.0;
        if ( bd < W )
        {
            float seam = abs( fract( p.x / 31.0 ) - 0.5 ) * 31.0;
            s.alb = borderCol.rgb * ( 0.85 + 0.2 * vn( p / 5.0 ) ) * ( 1.0 - 0.45 * wline( seam, 0.5 ) );
            s.alb = mix( s.alb, borderCol.rgb * 1.5, 1.0 - smoothstep( 0.7, 1.6, abs( bd - W + 1.4 ) ) );
            s.alb *= 1.0 - 0.5 * step( bd, 2.2 );
            s.n = vec3( 0.0, 1.0, 0.0 );
            s.spec = 0.15;
            s.sun = 1.0;
            s.ao = 1.0;
            float lamp = length( vec2( bd - W + 3.0, mod( p.x, 46.0 ) - 23.0 ) );
            s.emit = mix( glowCol, vec3( 1.0, 0.85, 0.6 ), 0.5 ) * ( 1.0 - smoothstep( 0.8, 1.9, lamp ) ) * 0.9;
        }
        else
        {
            float sh = 1.0 - smoothstep( W + 11.0, W + 15.0, bd );
            s.sun *= 1.0 - 0.7 * sh * step( 0.0, toSun );
            s.ao *= 1.0 - 0.35 * ( 1.0 - smoothstep( W, W + 7.0, bd ) );
        }
    }
}
)";

void Terrain::setBorderUniforms( bool mask )
{
    Shader &s = m_ground;
    auto    loc = [&]( const char *n ) { return GetShaderLocation( s, n ); };
    float   side = (float)m_borderSide, over = mask ? 1.0f : 0.0f;
    SetShaderValue( s, loc( "borderSide" ), &side, SHADER_UNIFORM_FLOAT );
    if ( m_borderSide == 0 ) return;
    int     kind = (int)m_border.m_kind, seed = (int)( m_border.m_seed % 1000 );
    Vector3 at = { m_border.m_g, ( m_border.m_seed % 97 ) * 0.0648f, ( m_border.m_seed % 89 ) * 0.0706f };
    SetShaderValue( s, loc( "borderKind" ), &kind, SHADER_UNIFORM_INT );
    SetShaderValue( s, loc( "borderSeed" ), &seed, SHADER_UNIFORM_INT );
    SetShaderValue( s, loc( "borderAt" ), &at, SHADER_UNIFORM_VEC3 );
    SetShaderValue( s, loc( "borderMask" ), &over, SHADER_UNIFORM_FLOAT );
    SetShaderValue( s, loc( "borderCol" ), &m_borderColor, SHADER_UNIFORM_VEC4 );
}

void Terrain::follow( const Catalog &cat, const GroundShift &s )
{
    if ( !m_hasShaders || s.m_n == 0 ) return;
    if ( s.m_n != m_shiftN )
    {
        // A new one. Usually this ground is the one it starts from; after a jump in time it may be an older one.
        float halfW = m_viewHalfW;
        if ( m_next ) endShift();
        if ( !s.m_on ) setup( cat, s.m_to, s.m_toSeed, halfW );
        else
        {
            if ( m_name != s.m_from || m_seed != s.m_fromSeed ) setup( cat, s.m_from, s.m_fromSeed, halfW );
            beginShift( cat, s );
        }
        m_shiftN = s.m_n;
    }
    else if ( !s.m_on && m_next ) endShift();
}

void Terrain::beginShift( const Catalog &cat, const GroundShift &s )
{
    m_next = std::make_unique<Terrain>();
    m_next->setup( cat, s.m_to, s.m_toSeed, m_viewHalfW );
    // The chunks around and beyond the border were built without it.
    if ( m_pending.valid() ) upload( m_pendingK, m_pending.get() );
    int from = (int)std::floor( ( s.m_border.m_g - s.m_border.reach() - BorderBlend ) / ChunkLen );
    for ( auto it = m_chunks.lower_bound( from ); it != m_chunks.end(); )
    {
        for ( int i = 0; i < it->second.m_parts; ++i ) UnloadMesh( it->second.m_mesh[i] );
        it = m_chunks.erase( it );
    }
    setBorder( s.m_border, -1, m_next.get() );
    m_next->setBorder( s.m_border, 1, this );
    // The wall is of both sides' metal, the river of what flows in one of them.
    auto    v = []( Color c ) { return Vector3{ c.r / 255.0f, c.g / 255.0f, c.b / 255.0f }; };
    Vector3 c = Vector3Scale( Vector3Add( v( m_propColor ), v( m_next->m_propColor ) ), 0.45f );
    float   hot = 0.0f;
    if ( s.m_border.m_kind == GroundBorder::KindE::RIVER )
    {
        const Terrain *w = nullptr;
        for ( const Terrain *t : { (const Terrain *)m_next.get(), (const Terrain *)this } )
            if ( t->m_fluid != FluidE::NONE || t->m_water > -1e8f ) w = t;
        c = w ? v( w->m_waterColor ) : Vector3{ 0.05f, 0.1f, 0.13f };
        if ( w && w->m_fluid != FluidE::WATER ) hot = w->m_waterGlow;
    }
    else if ( s.m_border.m_kind == GroundBorder::KindE::COAST )
    {
        // Sand: the paler of what lies on the dry side.
        const Terrain &dry = m_fluid == FluidE::WATER && m_next->m_fluid != FluidE::WATER ? *m_next : *this;
        c = Vector3Lerp( v( dry.m_high ), { 0.62f, 0.56f, 0.42f }, 0.45f );
    }
    m_borderColor = m_next->m_borderColor = { c.x, c.y, c.z, hot };
    m_shown = m_look;
    m_shownShip = m_shipLook;
    m_shownDusk = m_dusk;
}

void Terrain::endShift()
{
    // The old ground goes; the new one moves in here.
    std::unique_ptr<Terrain> n = std::move( m_next );
    if ( n->m_pending.valid() ) n->upload( n->m_pendingK, n->m_pending.get() );
    n->setBorder( GroundBorder(), 0, nullptr );
    GroundFrame f = m_frame;
    int         shift = m_shiftN;
    unload();
    *this = std::move( *n );
    n.reset();
    m_frame = f;
    m_shiftN = shift;
    m_air = 1.0f;
    setStaticUniforms();
}

void Terrain::blendLight( double scroll )
{
    // By where the border is on the screen: the light of the new ground has come when it lies under the pilots.
    float g = m_border.m_g, y = FieldH * 0.5f + (float)( scroll - (double)g ) * GroundFactor, t = smooth( -40.0f, FieldH * 0.92f, y );
    auto  mix = [t]( const Look &a, const Look &b ) {
        Look o;
        o.m_sky = mixColor( a.m_sky, b.m_sky, t );
        o.m_fog = mixColor( a.m_fog, b.m_fog, t );
        o.m_fogDensity = lerpf( a.m_fogDensity, b.m_fogDensity, t );
        o.m_sunDir = Vector3Normalize( Vector3Lerp( a.m_sunDir, b.m_sunDir, t ) );
        o.m_sunColor = mixColor( a.m_sunColor, b.m_sunColor, t );
        o.m_sunPower = lerpf( a.m_sunPower, b.m_sunPower, t );
        o.m_ambUp = mixColor( a.m_ambUp, b.m_ambUp, t );
        o.m_ambDown = mixColor( a.m_ambDown, b.m_ambDown, t );
        o.m_space = a.m_space && b.m_space;
        o.m_exposure = lerpf( a.m_exposure, b.m_exposure, t );
        o.m_bloom = lerpf( a.m_bloom, b.m_bloom, t );
        o.m_groundLight = lerpf( a.m_groundLight, b.m_groundLight, t );
        return o;
    };
    m_shown = mix( m_look, m_next->m_look );
    m_shownShip = mix( m_shipLook, m_next->m_shipLook );
    m_shownDusk = lerpf( m_dusk, m_next->m_dusk, t );
    m_air = 1.0f - t;
    m_next->m_air = t;
    m_next->m_shown = m_shown;
}

// ---------------------------------------------------------------------------------------------------------------
// Programs and pictures all grounds share: the next ground must not stop the picture.
// ---------------------------------------------------------------------------------------------------------------

namespace
{

/** @brief What has been built once in this run and stays. */
struct Shared
{
    std::map<std::string, Shader>         m_programs;   ///< by their defines
    std::map<unsigned int, const Terrain *> m_users;    ///< who set a program's values last
    std::map<int, Texture2D>              m_pictures;
};
Shared &shared()
{
    static Shared s;
    return s;
}

}   // namespace

bool Terrain::sharedPicture( int which, Texture2D &tex )
{
    auto it = shared().m_pictures.find( which );
    if ( it == shared().m_pictures.end() ) return false;
    tex = it->second;
    return true;
}

void Terrain::sharePicture( int which, const Texture2D &tex ) { shared().m_pictures[which] = tex; }

Shader Terrain::program( const std::string &key, const std::function<Shader()> &make )
{
    auto it = shared().m_programs.find( key );
    if ( it != shared().m_programs.end() ) return it->second;
    return shared().m_programs[key] = make();
}

bool Terrain::claim( unsigned int program ) const
{
    const Terrain *&u = shared().m_users[program];
    bool            other = u != this;
    u = this;
    return other;
}

void Terrain::disclaim() const
{
    for ( auto &[id, u] : shared().m_users )
        if ( u == this ) u = nullptr;
}

void Terrain::warm( const Catalog &cat, const std::string &theme, uint32_t seed, float halfW, const std::string &mood )
{
    // The programs of a ground that comes later, and a first triangle with them: some drivers finish a program only then.
    Terrain t;
    t.setup( cat, theme, seed, halfW );
    if ( !mood.empty() ) t.setMood( cat, mood );
    Mesh m = GenMeshPoly( 3, 0.01f );
    DrawMesh( m, t.m_groundMat, MatrixTranslate( 0, -5000.0f, 0 ) );
    if ( t.m_look.m_space )
    {
        t.m_groundMat.shader = t.m_sky;
        DrawMesh( m, t.m_groundMat, MatrixTranslate( 0, -9000.0f, 0 ) );
    }
    UnloadMesh( m );
    t.unload();
}

void Renderer::followGround( const World &w, const Catalog &cat )
{
    if ( w.m_level && m_groundsOf != w.m_level->m_name )
    {
        m_groundsOf = w.m_level->m_name;
        // A ground chosen by hand (--theme) stays.
        const std::string &have = m_terrain.name();
        m_follow = have == w.m_level->m_theme || have == w.m_shift.m_from || have == w.m_shift.m_to;
        for ( const LevelEvent &ev : w.m_level->m_events )
            if ( ev.m_type == "shift" || ev.m_type == "theme" )
                Terrain::warm( cat, ev.m_p.arg( 0 ), GroundShift::seedOf( w.m_level->m_seed, ev.m_p.arg( 0 ) ), m_halfH * m_w / (float)m_h,
                               Mood::choose( cat, ev.m_p.arg( 0 ), *w.m_level ) );
    }
    if ( m_follow ) m_terrain.follow( cat, w.m_shift );
}

}   // namespace zenith
