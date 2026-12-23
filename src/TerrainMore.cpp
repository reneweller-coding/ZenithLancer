/**
 * @file TerrainMore.cpp
 * @brief The register of the further surfaces and what they share: the pattern's layout (turned, larger or smaller),
 *        noises that are the same numbers in the shader and here, a small relief that casts its own shadows, water one
 *        sees through.
 * @author Rene Weller
 */
#include "TerrainMore.h"

namespace zenith
{

bool isBuilt( const SurfaceKind *k )
{
    for ( int i = 0; i < TownCount; ++i )
        if ( k == &TownKinds[i] ) return true;
    for ( int i = 0; i < WorksCount; ++i )
        if ( k == &WorksKinds[i] ) return !k->m_wild;
    return false;
}

const SurfaceKind *surfaceKind( const std::string &name )
{
    const struct
    {
        const SurfaceKind *m_kinds;
        int                m_n;
    } files[] = { { WildKinds, WildCount }, { GrownKinds, GrownCount }, { TownKinds, TownCount }, { WorksKinds, WorksCount } };
    for ( const auto &f : files )
        for ( int i = 0; i < f.m_n; ++i )
            if ( name == f.m_kinds[i].m_name ) return &f.m_kinds[i];
    return nullptr;
}

Vector2 PropPlace::world( Vector2 p ) const
{
    float c = exact::cos( m_turn ), s = exact::sin( m_turn ), px = p.x - FieldW * 0.5f;
    return { FieldW * 0.5f + m_size * ( c * px - s * p.y ), m_size * ( s * px + c * p.y ) };
}

Vector2 PropPlace::pattern( Vector2 w ) const
{
    float c = exact::cos( m_turn ), s = exact::sin( m_turn ), wx = w.x - FieldW * 0.5f;
    return { FieldW * 0.5f + ( c * wx + s * w.y ) / m_size, ( -s * wx + c * w.y ) / m_size };
}

void PropPlace::cells( float sx, float sy, const std::function<void( int, int, Vector2 )> &f ) const
{
    // The cells the chunk's corners span in the pattern; each belongs to the chunk its middle lies in.
    float ax = 1e9f, bx = -1e9f, ay = 1e9f, by = -1e9f;
    for ( Vector2 w : { Vector2{ m_x0, m_g0 }, Vector2{ m_x1, m_g0 }, Vector2{ m_x0, m_g0 + ChunkLen }, Vector2{ m_x1, m_g0 + ChunkLen } } )
    {
        Vector2 p = pattern( w );
        ax = std::min( ax, p.x );
        bx = std::max( bx, p.x );
        ay = std::min( ay, p.y );
        by = std::max( by, p.y );
    }
    for ( int iy = (int)std::floor( ay / sy ) - 1; iy <= (int)std::floor( by / sy ) + 1; ++iy )
        for ( int ix = (int)std::floor( ax / sx ) - 1; ix <= (int)std::floor( bx / sx ) + 1; ++ix )
        {
            Vector2 w = world( { ( ix + 0.5f ) * sx, ( iy + 0.5f ) * sy } );
            if ( inside( w ) ) f( ix, iy, w );
        }
}

const char *SurfaceCommonFs = R"(
#if STYLE == S_MORE
uniform vec4 form;   // the theme's "form"
uniform vec2 sunP;   // towards the sun, in the pattern
uniform float sunRise;   // how much its ray climbs a unit

// C++'s vnoise: the same numbers, -1..1.
float cn( vec2 p, uint add )
{
    vec2 i = floor( p ), f = p - i;
    vec2 u = f * f * ( 3.0 - 2.0 * f );
    ivec2 c = ivec2( i );
    float a = ihs( c, add ), b = ihs( c + ivec2( 1, 0 ), add ), d = ihs( c + ivec2( 0, 1 ), add ), e = ihs( c + ivec2( 1, 1 ), add );
    return mix( mix( a, b, u.x ), mix( d, e, u.x ), u.y ) * 2.0 - 1.0;
}
float cfbm2( vec2 p, uint add ) { return cn( p, add ) * 0.5 + cn( p * 2.03, add + 101u ) * 0.25; }
float cfbm3( vec2 p, uint add ) { return cfbm2( p, add ) + cn( p * 4.1209, add + 202u ) * 0.125; }

float box2( vec2 p, vec2 b )
{
    vec2 d = abs( p ) - b;
    return length( max( d, 0.0 ) ) + min( max( d.x, d.y ), 0.0 );
}
float line2( vec2 p, vec2 a, vec2 b )
{
    vec2 pa = p - a, ba = b - a;
    return length( pa - ba * clamp( dot( pa, ba ) / max( dot( ba, ba ), 1e-4 ), 0.0, 1.0 ) );
}
float lum3( vec3 c ) { return dot( c, vec3( 0.3, 0.59, 0.11 ) ); }

// Hexagons of width w: the distance to the border (0 there .. w/2), the cell's number.
float hexes( vec2 p, float w, out ivec2 id, out vec2 rel )
{
    vec2 q = p / w;
    const vec2 sv = vec2( 1.0, 1.7320508 );
    vec2 ca = ( floor( q / sv ) + 0.5 ) * sv, cb = ( floor( ( q - sv * 0.5 ) / sv ) + 1.0 ) * sv;
    vec2 c = dot( q - ca, q - ca ) < dot( q - cb, q - cb ) ? ca : cb;
    id = ivec2( round( c.x * 2.0 ), round( c.y / 0.8660254 ) );
    vec2 l = q - c, a = abs( l );
    rel = l * w;
    return ( 0.5 - max( a.x, a.x * 0.5 + a.y * 0.8660254 ) ) * w;
}

// The surface's own small relief (world units above the mesh), lit: its slope, the shadow it throws, its hollows.
#ifdef HAS_FINE
float fine( vec2 p );
float relief2( inout Surf s, vec2 p, float e, float reach, float deep )
{
    float h = fine( p );
    vec2 g = clamp( vec2( fine( p + vec2( e, 0.0 ) ) - h, fine( p + vec2( 0.0, e ) ) - h ) / e, -2.5, 2.5 );
    s.n = normalize( s.n + vec3( -g.x, 0.0, g.y ) );
    float sh = 0.0;
    for ( int i = 1; i <= 5; ++i )
    {
        float t = reach * ( float( i ) - 0.4 ) * 0.2174;
        sh = max( sh, smoothstep( 0.0, 2.0, fine( p + sunP * t ) - h - sunRise * t ) );
    }
    s.sun *= 1.0 - 0.8 * sh;
    s.ao *= 1.0 - 0.3 * sh - 0.35 * smoothstep( 0.0, deep, -h );
    return h;
}
#endif

// The same for a height that costs too much to ask three times: its slope from the neighbouring pixels.
void slope( inout Surf s, vec2 p, float h, float amt )
{
    vec2  dx = dFdx( p ), dy = dFdy( p );
    float hx = dFdx( h ), hy = dFdy( h ), det = dx.x * dy.y - dx.y * dy.x;
    vec2  g = vec2( hx * dy.y - hy * dx.y, hy * dx.x - hx * dy.x ) / ( abs( det ) < 1e-6 ? 1e-6 : det );
    g = clamp( g * amt, -2.0, 2.0 );
    s.n = normalize( s.n + vec3( -g.x, 0.0, g.y ) );
}
// The shadow of a height h2 that stands a distance t towards the sun on one of height h.
void shadowFrom( inout Surf s, float h, float h2, float t )
{
    float sh = smoothstep( 0.0, 2.5, h2 - h - sunRise * t );
    s.sun *= 1.0 - 0.8 * sh;
    s.ao *= 1.0 - 0.3 * sh;
}

// The two nearest of jittered points on a unit grid (their distances), the nearest one's cell and the way to it.
vec2 near2( vec2 p, float jit, out vec2 id, out vec2 rel )
{
    vec2 ip = floor( p ), fp = p - ip;
    vec2 f = vec2( 8.0 );
    id = ip;
    rel = vec2( 0.0 );
    for ( int j = -1; j <= 1; ++j )
        for ( int i = -1; i <= 1; ++i )
        {
            vec2 g = vec2( float( i ), float( j ) );
            vec2 r = g + 0.5 + ( h22( ip + g ) - 0.5 ) * jit - fp;
            float d = dot( r, r );
            if ( d < f.x ) { f.y = f.x; f.x = d; id = ip + g; rel = -r; }
            else f.y = min( f.y, d );
        }
    return sqrt( f );
}

// Small waves: the normal of water, moving.
vec3 waveNormal( vec2 gp, float w )
{
    vec2 q1 = gp / 42.0 + vec2( time * 0.04, time * 0.09 ), q2 = gp / 15.0 + vec2( -time * 0.12, time * 0.05 );
    float e = 0.25;
    float a0 = vn( q1 ) + 0.5 * vn( q2 ), ax = vn( q1 + vec2( e, 0.0 ) ) + 0.5 * vn( q2 + vec2( e, 0.0 ) ),
          az = vn( q1 + vec2( 0.0, e ) ) + 0.5 * vn( q2 + vec2( 0.0, e ) );
    vec2 g = vec2( ax - a0, az - a0 ) / e * w * 0.6;
    return normalize( vec3( -g.x, 1.0, g.y ) );
}

// Water over a bed that was painted before: the deeper the more of its own colour; light dancing on the shallow bed.
void clearWater( inout Surf s, vec2 gp, float depth, float clear )
{
    if ( depth <= 0.0 ) return;
    vec2 w = vec2( vn( gp / 21.0 + time * 0.06 ), vn( gp / 21.0 + 9.0 - time * 0.05 ) ) - 0.5;
    float c1 = glowThread( fbm3( gp / 26.0 + w * 1.6 + time * 0.02 ), 14.0 );
    float k = 1.0 - exp( -depth / max( clear, 0.5 ) );
    vec3 bed = s.alb * ( 0.8 + 0.5 * c1 * ( 1.0 - k ) ) * mix( vec3( 1.0 ), waterCol * 2.2 / max( lum3( waterCol ) * 2.2, 0.05 ), 0.5 * min( 1.0, depth / 3.0 ) );
    s.alb = mix( bed, waterCol, k );
    s.n = normalize( mix( s.n, waveNormal( gp, waves ), 0.35 + 0.65 * k ) );
    s.spec = 0.35;
    s.gloss = 200.0;
    s.sun = mix( s.sun, 1.0, k );
    s.ao = mix( s.ao, 1.0, k );
    s.emit *= 1.0 - k;
}
#endif
)";

const char *SurfaceGroundFs = R"(
#if STYLE == S_MORE && !defined( OWN_THING )
// What a surface builds of its own stuff (material 8), when it says nothing about it.
void thing( inout Surf s ) { s.spec = 0.1; }
#elif STYLE != S_MORE
void thing( inout Surf s ) {}
#endif

#if STYLE >= S_HULL
uniform vec4 lay;   // the pattern's turn (cosine, sine), 1 / its size, its size
// The ground at this pixel in the pattern's own coordinates: turned and sized as the theme says.
void ground( inout Surf s, float h, float raw, vec4 m )
{
    vec2 w = vec2( fragGround.x - 360.0, fragGround.y );
    vec2 gp = vec2( 360.0 + ( lay.x * w.x + lay.y * w.y ) * lay.z, ( -lay.y * w.x + lay.x * w.y ) * lay.z );
    float upp = g_upp;
    g_upp *= lay.z;
    s.n = vec3( lay.x * s.n.x - lay.y * s.n.z, s.n.y, lay.y * s.n.x + lay.x * s.n.z );
    land( s, gp, h, raw, m );
    s.n = vec3( lay.x * s.n.x + lay.y * s.n.z, s.n.y, -lay.y * s.n.x + lay.x * s.n.z );
    g_upp = upp;
}
#else
void ground( inout Surf s, float h, float raw, vec4 m ) { land( s, fragGround, h, raw, m ); }
#endif
)";

}   // namespace zenith
