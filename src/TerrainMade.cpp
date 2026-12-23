/**
 * @file TerrainMade.cpp
 * @brief Grounds somebody built: a ship's hull, decks and scaffolds, a court of rings, rows of stacks, vault lids,
 *        mirror cells, wrecks under ash, a core of rings, woven streets, dry docks, scrap heaps, crucibles. Each has
 *        its shape here (Terrain::madeHeight) and its surface in the shader text below, drawn by the same numbers.
 * @author Rene Weller
 */
#include "Terrain.h"
#include "TerrainMade.h"

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

/** @brief The same number as the shader's ih() and Terrain.cpp's hashf(). */
float ih( int x, int y, uint32_t seed )
{
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + seed * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    h ^= h >> 16;
    return ( h & 0xffffff ) / 16777215.0f;
}

float sstep( float a, float b, float x )
{
    float t = clampf( ( x - a ) / ( b - a ), 0.0f, 1.0f );
    return t * t * ( 3 - 2 * t );
}

int ifloor( float v ) { return (int)std::floor( v ); }

}   // namespace

float Terrain::madeHeight( float x, float g ) const
{
    const float    R = m_relief;
    const uint32_t s = m_seed;
    switch ( m_style )
    {
    case StyleE::HULL:
    {
        // Strakes along the flight, their plates at three levels, a rib across now and then; the hull falls off aside.
        int   ix = ifloor( x / 96.0f );
        float len = 190.0f + 130.0f * ih( ix, 1, s ), o = ih( ix, 2, s ) * len;
        int   iz = ifloor( ( g + o ) / len );
        float lv = std::floor( ih( ix, iz * 7 + 3, s ) * 3.0f ) * 0.5f;
        float h = ( lv - 0.5f ) * 0.3f * R - ( x - 360.0f ) * ( x - 360.0f ) / 810000.0f * R * 0.7f;
        float rib = std::fabs( std::remainder( g, 430.0f ) );
        return h + 0.3f * R * ( 1.0f - sstep( 7.0f, 13.0f, rib ) );
    }
    case StyleE::DECKS:
    {
        float u = ( x + g ) * 0.70710678f, v = ( g - x ) * 0.70710678f, C = 172.0f;
        int   iu = ifloor( u / C ), iv = ifloor( v / C );
        float fu = std::fabs( std::remainder( u, C ) ), fv = std::fabs( std::remainder( v, C ) ), e = std::min( fu, fv );
        bool  open = ih( iu, iv, s + 3u ) < 0.36f;
        // Shallow steps: the mesh would show deep ones as teeth on a diagonal (the shader makes the depth).
        float h = open ? -0.4f * R : ( ih( iu, iv, s + 4u ) < 0.4f ? 0.12f : 0.0f ) * R;
        return lerpf( 0.08f * R, h, sstep( 5.0f, 15.0f, e ) );
    }
    case StyleE::COURT:
    {
        // Rings of terraces round centres in a staggered row, the lowest in the middle.
        float C = 560.0f;
        int   iz = ifloor( g / C );
        float best = 1e9f;
        for ( int d = -1; d <= 1; ++d )
        {
            float ccx = 360.0f + ( ( ( iz + d ) & 1 ) ? 210.0f : -210.0f ), ccg = ( iz + d + 0.5f ) * C;
            float dd = exact::hypot( x - ccx, g - ccg );
            best = std::min( best, dd );
        }
        float ring = std::floor( std::min( best / 52.0f, 6.0f ) );
        return ( -0.75f + ring * 0.25f ) * R;
    }
    case StyleE::STACKS:
    {
        float bx = std::floor( x / 236.0f );
        int   ix = (int)bx, row = ifloor( g / 46.0f ), blk = ifloor( g / 322.0f );
        float fx = x - bx * 236.0f, fz = g - row * 46.0f, fb = g - blk * 322.0f;
        if ( ih( ix, blk, s + 9u ) < 0.2f ) return -0.45f * R;   // a hall left free
        bool aisle = fx < 24.0f || fz < 15.0f || fb < 22.0f;
        return aisle ? -0.45f * R : ( 0.15f + 0.4f * ih( ix, row, s + 10u ) ) * R;
    }
    case StyleE::VAULTS:
    {
        float sx = 210.0f, sz = 182.0f;
        int   iz = ifloor( g / sz );
        float ox = ( iz & 1 ) ? sx * 0.5f : 0.0f;
        int   ix = ifloor( ( x + ox ) / sx );
        float r = exact::hypot( x + ox - ( ix + 0.5f ) * sx, g - ( iz + 0.5f ) * sz );
        bool  open = ih( ix, iz, s + 12u ) < 0.22f;
        if ( r < 62.0f ) return open ? -1.2f * R : -0.12f * R;
        if ( r < 76.0f ) return 0.32f * R;
        return -0.2f * R + 0.1f * R * ih( ix, iz, s + 13u );
    }
    case StyleE::MIRRORS:
    {
        const float H = 118.0f;
        float       px = x / H, pz = g / H;
        float       ax = std::floor( px ) + 0.5f, az = ( std::floor( pz / 1.7320508f ) + 0.5f ) * 1.7320508f;
        float       bx = std::floor( px - 0.5f ) + 1.0f, bz = ( std::floor( ( pz - 0.8660254f ) / 1.7320508f ) + 1.0f ) * 1.7320508f;
        float       da = ( px - ax ) * ( px - ax ) + ( pz - az ) * ( pz - az ), db = ( px - bx ) * ( px - bx ) + ( pz - bz ) * ( pz - bz );
        float       cx = da < db ? ax : bx, cz = da < db ? az : bz;
        float       lx = std::fabs( px - cx ), lz = std::fabs( pz - cz );
        float       hd = std::max( lx, lx * 0.5f + lz * 0.8660254f ), edge = ( 0.5f - hd ) * H;
        int         ic = (int)std::lround( cx * 2.0f ), jc = (int)std::lround( cz / 0.8660254f );
        float       q = ih( ic, jc, s + 15u );
        float h = q < 0.12f ? -1.1f * R : ( q - 0.5f ) * 0.35f * R;
        return edge < 4.0f ? -0.7f * R : h;
    }
    case StyleE::WRECKS:
    {
        float dune = ( exact::sin( x * 0.013f + 2.0f * exact::sin( g * 0.006f ) ) * 0.35f + exact::sin( g * 0.021f + x * 0.007f ) * 0.25f ) * R;
        float C = 400.0f, best = -1e9f;
        int   cx = ifloor( x / C ), cz = ifloor( g / C );
        for ( int dz = -1; dz <= 1; ++dz )
            for ( int dx = -1; dx <= 1; ++dx )
            {
                int ix = cx + dx, iz = cz + dz;
                if ( ih( ix, iz, s + 17u ) > 0.72f ) continue;
                float ox = ( ix + 0.25f + 0.5f * ih( ix, iz, s + 18u ) ) * C, oz = ( iz + 0.25f + 0.5f * ih( ix, iz, s + 19u ) ) * C;
                float a = ih( ix, iz, s + 20u ) * 6.2831853f, L = 130.0f + 90.0f * ih( ix, iz, s + 21u ), W = 26.0f + 18.0f * ih( ix, iz, s + 22u );
                float u = ( x - ox ) * exact::cos( a ) + ( g - oz ) * exact::sin( a ), v = -( x - ox ) * exact::sin( a ) + ( g - oz ) * exact::cos( a );
                float w = W * std::sqrt( std::max( 0.0f, 1.0f - exact::pow( std::fabs( u / L ), 3.0f ) ) );
                if ( std::fabs( v ) < w ) best = std::max( best, std::sqrt( std::max( 0.0f, 1.0f - ( v / w ) * ( v / w ) ) ) * R * 0.95f - R * 0.25f );
            }
        return std::max( dune, best );
    }
    case StyleE::CORE:
    {
        // Rings round great hubs on the way; every fourth ring is a channel of melt.
        float C = 980.0f;
        int   iz = ifloor( g / C );
        float best = 1e9f, bg = 0;
        int   hub = 0;
        for ( int d = -1; d <= 1; ++d )
        {
            float hx = 360.0f + ( ( ( iz + d ) & 1 ) ? 170.0f : -170.0f ), dd = exact::hypot( x - hx, g - ( iz + d + 0.5f ) * C );
            if ( dd < best ) best = dd, hub = iz + d, bg = exact::atan2( g - ( iz + d + 0.5f ) * C, x - hx );
        }
        int ring = ifloor( best / 44.0f );
        if ( ring % 4 == 3 && std::fabs( best - ( ring + 0.5f ) * 44.0f ) < 15.0f ) return -1.1f * R;
        int seg = ifloor( ( bg / 6.2831853f + 0.5f ) * ( 6.0f + ring * 2.0f ) );
        return ( std::floor( ih( ring * 131 + hub, seg, s + 25u ) * 3.0f ) * 0.5f - 0.2f ) * 0.22f * R;
    }
    case StyleE::WEAVE:
    {
        float C = 220.0f;
        int   ix = ifloor( x / C ), iz = ifloor( g / C );
        float fx = x - ix * C, fz = g - iz * C;
        if ( ih( ix, iz, s + 27u ) < 0.5f ) fx = C - fx;
        float d = std::min( std::fabs( exact::hypot( fx, fz ) - C * 0.5f ), std::fabs( exact::hypot( C - fx, C - fz ) - C * 0.5f ) );
        return lerpf( -0.6f, 0.45f, sstep( 20.0f, 27.0f, d ) ) * R + ( d > 52.0f ? 0.25f * R : 0.0f );
    }
    case StyleE::SLIPS:
    {
        float C = 214.0f;
        int   ix = ifloor( x / C );
        float fx = std::fabs( x - ( ix + 0.5f ) * C ), len = 560.0f, o = ih( ix, 5, s ) * len;
        int   iz = ifloor( ( g + o ) / len );
        float fz = g + o - iz * len;
        bool  bay = fx < 68.0f && fz > 46.0f;
        if ( !bay ) return 0.25f * R;
        float h = -1.0f * R;
        if ( ih( ix, iz, s + 30u ) < 0.62f )
        {
            // A hull on the blocks.
            float u = ( fz - 303.0f ) / 205.0f, w = 40.0f * std::sqrt( std::max( 0.0f, 1.0f - u * u * u * u ) );
            if ( fx < w ) h = ( -0.75f + 0.85f * std::sqrt( std::max( 0.0f, 1.0f - ( fx / w ) * ( fx / w ) ) ) ) * R;
        }
        return h;
    }
    case StyleE::SCRAP:
    {
        float C = 150.0f, f1 = 1e9f, f2 = 1e9f;
        int   cx = ifloor( x / C ), cz = ifloor( g / C );
        float top = 0.0f;
        for ( int dz = -1; dz <= 1; ++dz )
            for ( int dx = -1; dx <= 1; ++dx )
            {
                int   ix = cx + dx, iz = cz + dz;
                float d = exact::hypot( x - ( ix + 0.15f + 0.7f * ih( ix, iz, s + 33u ) ) * C, g - ( iz + 0.15f + 0.7f * ih( ix, iz, s + 34u ) ) * C );
                if ( d < f1 ) f2 = f1, f1 = d, top = 0.5f + 0.7f * ih( ix, iz, s + 35u );
                else f2 = std::min( f2, d );
            }
        float e = f2 - f1;   // to the lane between two heaps
        return ( -0.45f + top * sstep( 14.0f, 95.0f, e ) + 0.12f * exact::sin( x * 0.19f ) * exact::sin( g * 0.23f ) * sstep( 14.0f, 40.0f, e ) ) * R;
    }
    case StyleE::CRUCIBLE:
    {
        float sx = 252.0f, sz = 218.0f, best = 1e9f;
        int   iz0 = ifloor( g / sz );
        bool  chan = false;
        for ( int d = -1; d <= 1; ++d )
        {
            int   iz = iz0 + d;
            float ox = ( iz & 1 ) ? sx * 0.5f : 0.0f;
            int   ix = ifloor( ( x + ox ) / sx );
            for ( int k = 0; k < 2; ++k )
            {
                float px = ( ix + k * ( x + ox - ( ix + 0.5f ) * sx > 0 ? 1 : -1 ) + 0.5f ) * sx - ox, pz = ( iz + 0.5f ) * sz;
                best = std::min( best, exact::hypot( x - px, g - pz ) );
            }
        }
        // Runners from pool to pool along each row.
        float fz = g - ( iz0 + 0.5f ) * sz, ox = ( iz0 & 1 ) ? sx * 0.5f : 0.0f;
        int   gap = ifloor( ( x + ox ) / sx - 0.5f );
        if ( std::fabs( fz ) < 7.0f && ih( gap, iz0, s + 38u ) < 0.6f ) chan = true;
        if ( best < 50.0f || ( chan && best > 60.0f ) || ( chan && best >= 50.0f ) ) return -1.0f * R;
        if ( best < 66.0f ) return 0.55f * R;
        return ( best < 100.0f ? 0.12f : 0.0f ) * R;
    }
    default: return 0.0f;
    }
}

const char *MadeStylesFs = R"(
#if STYLE >= S_HULL
uniform int seedI;
float ih( ivec2 p )
{
    uint h = uint( p.x ) * 374761393u + uint( p.y ) * 668265263u + uint( seedI ) * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    h ^= h >> 16;
    return float( h & 0xffffffu ) / 16777215.0;
}
float ihs( ivec2 p, uint add )
{
    uint h = uint( p.x ) * 374761393u + uint( p.y ) * 668265263u + ( uint( seedI ) + add ) * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    h ^= h >> 16;
    return float( h & 0xffffffu ) / 16777215.0;
}
// Tiles in staggered courses: the distance to a tile's edge, its number in id.
float tiles( vec2 p, vec2 size, out vec2 id )
{
    vec2 q = p / size;
    float row = floor( q.y );
    q.x += fract( row * 0.37 );
    id = vec2( floor( q.x ), row );
    vec2 f = fract( q );
    vec2 e = min( f, 1.0 - f ) * size;
    return min( e.x, e.y );
}
vec2 turn2( vec2 p, float a ) { return vec2( p.x * cos( a ) + p.y * sin( a ), -p.x * sin( a ) + p.y * cos( a ) ); }
#endif

#if STYLE == S_HULL
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // A ship's skin: strakes along the flight with rivets, scorched streaks, rows of ports, a rib across.
    int ix = int( floor( gp.x / 96.0 ) );
    float len = 190.0 + 130.0 * ih( ivec2( ix, 1 ) ), o = ih( ivec2( ix, 2 ) ) * len;
    int iz = int( floor( ( gp.y + o ) / len ) );
    float q = ih( ivec2( ix, iz * 7 + 5 ) );
    vec2 f = vec2( gp.x - float( ix ) * 96.0, gp.y + o - float( iz ) * len );
    vec2 e2 = min( f, vec2( 96.0, len ) - f );
    float e = min( e2.x, e2.y );
    vec3 c = mix( band1, band3, 0.25 + 0.6 * q );
    vec2 id;
    float pe = tiles( gp.yx, vec2( 48.0, 24.0 ), id );
    c *= 0.93 + 0.12 * h12( id + 3.0 );
    c *= 1.0 - 0.28 * wline( pe, 0.25 );
    c *= 1.0 - 0.75 * wline( e, 1.1 );
    // Rivets beside the seams.
    float along = e2.x < e2.y ? f.y : f.x;
    float riv = length( vec2( e - 4.0, abs( fract( along / 7.0 ) - 0.5 ) * 7.0 ) );
    c *= 1.0 + 0.35 * ( 1.0 - smoothstep( 0.6, 1.2, riv ) );
    // Streaks of old entries along the flight.
    c *= 0.72 + 0.4 * vn( vec2( gp.x / 4.0, gp.y / 90.0 ) ) + 0.1 * fbm3( gp / 40.0 );
    // A stripe of paint on some strakes, ports on others.
    float strake = ih( ivec2( ix, 11 ) );
    float stripe = step( strake, 0.22 ) * step( abs( f.x - 48.0 ), 15.0 );
    c = mix( c, mix( glowCol * 0.45, c, 0.35 ), stripe * ( 1.0 - 0.6 * smoothstep( 0.5, 0.8, fbm3( gp / 15.0 ) ) ) );
    if ( strake > 0.62 )
    {
        vec2 w = vec2( abs( f.x - 48.0 ) - 9.0, abs( fract( gp.y / 11.0 ) - 0.5 ) * 11.0 );
        float port = 1.0 - smoothstep( 1.0, 1.9, length( w ) );
        float on = step( h12( vec2( floor( gp.y / 11.0 ), sign( f.x - 48.0 ) + float( ix ) * 3.0 ) ), 0.42 );
        c = mix( c, vec3( 0.02 ), port );
        s.emit += mix( vec3( 1.0, 0.86, 0.6 ), glowCol, 0.4 ) * port * on * 0.8;
    }
    float rib = abs( mod( gp.y + 215.0, 430.0 ) - 215.0 );
    c = mix( c, band2 * 0.8, 1.0 - smoothstep( 9.0, 12.0, rib ) );
    s.emit += glowCol * wline( rib - 3.0, 0.5 ) * step( 0.93, fract( gp.x / 60.0 ) ) * 1.2;
    s.alb = c;
    s.spec = 0.32;
    s.gloss = 34.0;
    s.ao = 1.0 - 0.45 * ( 1.0 - smoothstep( 0.0, 5.0, e ) );
}
#endif

#if STYLE == S_DECKS
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Half built: decks on a diagonal frame, between them the open framework over the dark, welders at work.
    vec2 uv = vec2( gp.x + gp.y, gp.y - gp.x ) * 0.70710678;
    ivec2 c0 = ivec2( floor( uv / 172.0 ) );
    vec2 f = uv - vec2( c0 ) * 172.0, a2 = min( f, 172.0 - f );
    float e = min( a2.x, a2.y );
    bool open = ihs( c0, 3u ) < 0.36;
    float frame = 1.0 - smoothstep( 8.0, 11.0, e );
    vec3 steel = band3 * ( 0.7 + 0.3 * vn( gp / 5.0 ) );
    vec3 c;
    if ( open )
    {
        // Two layers of beams, the lower one darker and turned.
        vec2 g1 = abs( fract( f / 43.0 ) - 0.5 ) * 43.0;
        float b1 = max( 1.0 - smoothstep( 2.6, 3.4, g1.x ), 1.0 - smoothstep( 2.6, 3.4, g1.y ) );
        float x1 = 1.0 - smoothstep( 0.9, 1.6, abs( g1.x - g1.y ) );
        vec2 g2 = abs( fract( ( gp + 9.0 ) / 57.0 ) - 0.5 ) * 57.0;
        float b2 = max( 1.0 - smoothstep( 2.0, 3.0, g2.x ), 1.0 - smoothstep( 2.0, 3.0, g2.y ) );
        c = vec3( 0.012, 0.012, 0.02 );
        c = mix( c, steel * 0.16, b2 );
        c = mix( c, steel * 0.55, x1 * 0.8 );
        c = mix( c, steel * 0.8, b1 );
        // Far below, and where the welders are.
        vec2 lp = fract( gp / 31.0 ) - 0.5;
        float dot0 = ( 1.0 - smoothstep( 0.02, 0.06, length( lp ) ) ) * step( h12( floor( gp / 31.0 ) + 2.0 ), 0.2 );
        s.emit += glowCol * dot0 * 0.6 * ( 1.0 - b1 );
        vec2 wc = floor( f / 43.0 ) + vec2( c0 ) * 7.0;
        float weld = step( h12( wc + 5.0 ), 0.12 ) * step( 0.55, fract( sin( floor( time * 14.0 ) * 12.9 + wc.x ) * 43758.5 ) );
        s.emit += vec3( 0.6, 0.8, 1.0 ) * weld * ( 1.0 - smoothstep( 0.0, 9.0, length( g1 ) ) ) * 2.2;
        s.n = vec3( 0.0, 1.0, 0.0 );
        s.ao = 0.8;
    }
    else
    {
        vec2 id;
        float pe = tiles( f, vec2( 34.0, 17.0 ), id );
        c = mix( band1, band2, 0.3 + 0.7 * h12( id + vec2( c0 ) * 13.0 ) );
        c *= 1.0 - 0.45 * wline( pe, 0.35 );
        // Some plates are still missing, some fresh and bright.
        float k = h12( id + vec2( c0 ) * 7.0 + 40.0 );
        c = mix( c, vec3( 0.02, 0.02, 0.028 ), step( k, 0.05 ) * smoothstep( 0.6, 1.4, pe ) );
        c = mix( c, band3 * 1.15, step( 0.94, k ) * smoothstep( 0.4, 1.0, pe ) );
        c *= 0.8 + 0.3 * fbm3( gp / 21.0 );
        // Lanes for the loaders.
        c = mix( c, glowCol * 0.5, wline( abs( f.x - 86.0 ) - 22.0, 0.7 ) * step( ihs( c0, 5u ), 0.5 ) * 0.7 );
        s.ao = 1.0;
    }
    c = mix( c, steel * 0.9, frame );
    c = mix( c, mix( vec3( 0.5, 0.38, 0.06 ), vec3( 0.04 ), step( 0.5, fract( ( f.x + f.y ) / 9.0 ) ) ), wline( e - 10.5, 1.2 ) * ( open ? 0.85 : 0.0 ) );
    s.alb = c;
    s.spec = 0.22;
    s.gloss = 26.0;
}
#endif

#if STYLE == S_COURT
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Rings of enamel terraces, cut by rays; the inlay of judgement glows in one of them.
    int iz = int( floor( gp.y / 560.0 ) );
    float r = 1e9;
    vec2 rel = vec2( 0.0 );
    for ( int d = -1; d <= 1; ++d )
    {
        vec2 q = gp - vec2( 360.0 + ( ( ( iz + d ) & 1 ) == 1 ? 210.0 : -210.0 ), ( float( iz + d ) + 0.5 ) * 560.0 );
        if ( length( q ) < r ) { r = length( q ); rel = q; }
    }
    float ring = floor( min( r / 52.0, 6.0 ) );
    float e = ring > 5.5 ? r - 312.0 : min( mod( r, 52.0 ), 52.0 - mod( r, 52.0 ) );
    float a = atan( rel.y, rel.x );
    float n = 8.0 + ring * 8.0;
    float seg = ( a / 6.2831853 + 0.5 ) * n;
    float ea = min( fract( seg ), 1.0 - fract( seg ) ) / n * 6.2831853 * r;
    float tone = h12( vec2( ring * 7.0 + 1.0, floor( seg ) ) );
    vec3 c = mix( band1, band3, 0.35 + 0.5 * tone );
    if ( ring > 5.5 )
    {
        vec2 id;
        float pe = tiles( gp, vec2( 70.0, 70.0 ), id );
        c = mix( band0, band1, 0.4 + 0.5 * h12( id ) ) * ( 1.0 - 0.35 * wline( pe, 0.4 ) );
        ea = 99.0;
    }
    c *= 1.0 - 0.5 * wline( ea, 0.45 );
    c *= 1.0 - 0.7 * wline( e, 0.9 );
    // The lip of each step catches the light.
    float lip = ( 1.0 - smoothstep( 1.5, 4.0, mod( r, 52.0 ) ) ) * step( ring, 5.5 );
    c = mix( c, band3 * 1.05, lip * 0.5 );
    c *= 0.86 + 0.18 * fbm3( gp / 35.0 );
    float inlay = wline( r - 182.0, 1.6 ) + wline( r - 26.0, 1.0 );
    float sweep = 0.45 + 0.55 * smoothstep( 0.7, 1.0, sin( a * 3.0 - time * 0.9 ) );
    s.emit += glowCol * inlay * sweep * 0.9;
    // The scales' beam across the innermost circle.
    if ( r < 52.0 ) c = mix( c, band0 * 0.6, max( wline( rel.y, 2.4 ), wline( length( abs( rel ) - vec2( 30.0, 0.0 ) ) - 9.0, 1.1 ) ) );
    s.alb = c;
    s.spec = 0.3;
    s.gloss = 44.0;
    s.ao = 1.0 - 0.3 * ( 1.0 - smoothstep( 0.0, 6.0, 52.0 - mod( r, 52.0 ) ) ) * step( ring, 5.5 );
}
#endif

#if STYLE == S_STACKS
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Rows of stacks with aisles between them, the files standing side by side, a reader's lamp here and there.
    ivec2 b = ivec2( floor( vec2( gp.x / 236.0, gp.y / 322.0 ) ) );
    int row = int( floor( gp.y / 46.0 ) );
    float fx = gp.x - float( b.x ) * 236.0, fz = gp.y - float( row ) * 46.0, fb = gp.y - float( b.y ) * 322.0;
    bool hallway = ihs( b, 9u ) < 0.2;
    bool aisle = hallway || fx < 24.0 || fz < 15.0 || fb < 22.0;
    vec3 c;
    if ( !aisle )
    {
        float slot = floor( gp.x / 3.4 );
        float tone = h12( vec2( slot, float( row ) ) );
        c = mix( band1, band3, 0.2 + 0.75 * tone );
        c = mix( c, c * ( 0.5 + glowCol ), step( 0.9, h12( vec2( floor( slot / 5.0 ), float( row ) + 9.0 ) ) ) * 0.5 );
        c *= 1.0 - 0.55 * wline( abs( fract( gp.x / 3.4 ) - 0.5 ) * 3.4 - 1.7, 0.3 );
        c *= 1.0 - 0.6 * wline( fz - 30.5, 0.7 );   // back to back
        float lip = min( min( fz - 15.0, 46.0 - fz ), min( fx - 24.0, 236.0 - fx ) );
        c = mix( c, band2 * 0.7, 1.0 - smoothstep( 1.4, 2.2, lip ) );
        // Marks that tell which file is asked for.
        float ask = step( 0.985, h12( vec2( slot, float( row ) + 31.0 ) ) ) * step( 0.3, fract( time * 0.4 + tone * 9.0 ) );
        s.emit += glowCol * ask * smoothstep( 2.0, 3.0, lip ) * 0.55;
        s.ao = 1.0;
    }
    else
    {
        vec2 id;
        float pe = tiles( gp, vec2( 23.0, 23.0 ), id );
        c = band0 * ( 0.5 + 0.2 * h12( id ) ) * ( 1.0 - 0.3 * wline( pe, 0.3 ) );
        if ( hallway )
        {
            vec2 q = vec2( fx - 118.0, fb - 161.0 );
            float r = length( q );
            c = mix( c, band2 * 0.75, 1.0 - smoothstep( 88.0, 89.5, r ) );
            c *= 1.0 - 0.5 * ( wline( r - 70.0, 0.9 ) + wline( r - 34.0, 0.7 ) );
            s.emit += glowCol * ( wline( r - 88.0, 0.8 ) * 0.7 + ( 1.0 - smoothstep( 0.0, 26.0, r ) ) * 0.12 );
        }
        else
        {
            // A thin guide of light down the middle of the ways.
            float mid = fb < 22.0 ? fb - 11.0 : fx < 24.0 ? fx - 12.0 : fz - 7.5;
            float run = fx < 24.0 ? gp.y : gp.x;
            s.emit += glowCol * wline( mid, 0.4 ) * ( 0.25 + 0.75 * smoothstep( 0.9, 1.0, fract( run / 90.0 - time * 0.3 ) ) ) * 0.8;
        }
        s.ao = 0.75;
    }
    s.alb = c * ( 0.88 + 0.16 * fbm3( gp / 27.0 ) );
    s.spec = 0.12;
    s.gloss = 22.0;
}
#endif

#if STYLE == S_VAULTS
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Round vault lids side by side in black plate, bolts round their rims, frost over all of it; some stand open.
    int iz = int( floor( gp.y / 182.0 ) );
    float ox = ( iz & 1 ) == 1 ? 105.0 : 0.0;
    int ix = int( floor( ( gp.x + ox ) / 210.0 ) );
    vec2 q = vec2( gp.x + ox - ( float( ix ) + 0.5 ) * 210.0, gp.y - ( float( iz ) + 0.5 ) * 182.0 );
    float r = length( q ), a = atan( q.y, q.x );
    bool open = ihs( ivec2( ix, iz ), 12u ) < 0.22;
    float k = ihs( ivec2( ix, iz ), 14u );
    vec2 id;
    float pe = tiles( gp, vec2( 52.0, 26.0 ), id );
    vec3 c = mix( band0, band1, h12( id + 2.0 ) ) * ( 1.0 - 0.4 * wline( pe, 0.35 ) );
    if ( r < 62.0 )
    {
        if ( open )
        {
            // The shaft: shelves going down, the light of what is kept below.
            float d = r / 62.0;
            c = band0 * 0.25 * d;
            c = mix( c, band1 * 0.7, wline( mod( r, 9.0 ) - 4.5, 0.5 ) * d );
            s.emit += glowCol * ( pow( 1.0 - d, 2.0 ) * 0.5 + wline( r - 60.0, 0.7 ) * 0.8 );
        }
        else
        {
            float sp = fract( a / 6.2831853 * 6.0 + k );
            c = mix( band2, band3, 0.35 * k ) * ( 0.9 + 0.1 * sin( r * 1.9 ) );
            c *= 1.0 - 0.55 * ( wline( r - 44.0, 0.8 ) + wline( r - 17.0, 0.8 ) );
            c *= 1.0 - 0.6 * wline( ( min( sp, 1.0 - sp ) ) * r * 1.047, 1.0 ) * step( 17.0, r ) * step( r, 44.0 );
            c = mix( c, band3, 1.0 - smoothstep( 9.0, 10.5, r ) );
            float lock = step( 0.0, sin( a * 1.0 + k * 9.0 ) );
            s.emit += glowCol * wline( r - 52.0, 0.7 ) * ( 0.25 + 0.5 * lock ) * step( k, glowAmount + 0.2 );
        }
    }
    else if ( r < 76.0 )
    {
        c = band2 * 0.9;
        float bolt = length( vec2( r - 69.0, ( abs( fract( a / 6.2831853 * 18.0 ) - 0.5 ) ) * r * 0.349 ) );
        c = mix( c, band3 * 1.1, 1.0 - smoothstep( 2.4, 3.2, bolt ) );
        c *= 1.0 - 0.4 * wline( bolt - 3.4, 0.4 );
    }
    // Frost, thick in the seams and on the lids' north side.
    float fr = smoothstep( 0.5, 0.78, fbm3( gp / 46.0 ) + 0.18 * vn( gp / 3.0 ) + ( r < 76.0 && r > 62.0 ? 0.08 : 0.0 ) );
    c = mix( c, mix( vec3( 0.55, 0.58, 0.7 ), glowCol, 0.12 ), fr * 0.42 * ( open && r < 62.0 ? 0.0 : 1.0 ) );
    s.n = bump( s.n, gp / 5.0, 0.25 * fr );
    s.alb = c;
    s.spec = mix( 0.3, 0.12, fr );
    s.gloss = 40.0;
    s.ao = 1.0 - 0.45 * ( 1.0 - smoothstep( 0.0, 7.0, abs( r - 76.0 ) ) ) * step( 76.0, r );
}
#endif

#if STYLE == S_MIRRORS
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // A field of mirror cells, each turned a little its own way, the struts and cables of the array below them.
    vec2 p = gp / 118.0;
    const vec2 sv = vec2( 1.0, 1.7320508 );
    vec2 ca = ( floor( p / sv ) + 0.5 ) * sv, cb = ( floor( ( p - sv * 0.5 ) / sv ) + 1.0 ) * sv;
    vec2 ctr = dot( p - ca, p - ca ) < dot( p - cb, p - cb ) ? ca : cb;
    vec2 lp = p - ctr, al = abs( lp );
    float hd = max( al.x, al.x * 0.5 + al.y * 0.8660254 );
    float e = ( 0.5 - hd ) * 118.0;
    float q = ihs( ivec2( round( ctr.x * 2.0 ), round( ctr.y / 0.8660254 ) ), 15u );
    vec2 t = h22( floor( ctr * 4.0 + 0.5 ) + 3.0 ) - 0.5;
    if ( q < 0.12 || e < 4.0 )
    {
        // Below: trusses and a cable that carries the signal.
        vec2 g2 = abs( fract( gp / 29.5 ) - 0.5 ) * 29.5;
        float b2 = max( 1.0 - smoothstep( 1.2, 2.0, min( g2.x, g2.y ) ), 1.0 - smoothstep( 0.8, 1.5, abs( g2.x - g2.y ) ) );
        s.alb = mix( vec3( 0.012, 0.016, 0.024 ), band2 * 0.6, b2 );
        float pul = smoothstep( 0.86, 1.0, fract( ( gp.x + gp.y ) / 210.0 - time * 0.5 ) );
        s.emit += glowCol * wline( e - 1.4, 0.5 ) * step( q, 0.6 + glowAmount * 0.5 ) * ( 0.25 + pul );
        s.spec = 0.1;
        s.ao = 0.7;
        return;
    }
    // The mirror: sky and stars in it by its turn, a graded blue, rings where it was ground.
    vec3 n = normalize( vec3( t.x * 0.5 - lp.x * 0.5, 1.0, -t.y * 0.5 + lp.y * 0.5 ) );
    float sky = clamp( 0.5 + n.x * 1.6 + n.z * 1.1, 0.0, 1.0 );
    vec3 c = mix( band1, band3 * 1.25, sky * sky );
    c = mix( c, glowCol * 0.35, 0.18 * smoothstep( 0.2, 0.5, hd ) );
    float star = step( 0.985, h12( floor( ( gp + n.xz * 300.0 ) / 3.0 ) ) );
    s.emit += vec3( 0.5, 0.6, 0.75 ) * star * 0.22;
    c *= 1.0 - 0.12 * wline( mod( length( lp ) * 118.0, 13.0 ) - 6.5, 0.4 );
    float rim = 1.0 - smoothstep( 6.0, 8.0, e );
    c = mix( c, band2 * 0.7, rim );
    // Actuators in the corners.
    float act = length( vec2( hd * 118.0 - 47.0, ( abs( fract( atan( lp.y, lp.x ) / 1.0471976 ) - 0.5 ) ) * 50.0 ) );
    c = mix( c, band3 * 0.5, 1.0 - smoothstep( 2.6, 3.6, act ) );
    s.n = n;
    s.alb = c;
    s.spec = 0.75 * ( 1.0 - rim );
    s.gloss = 90.0;
}
#endif

#if STYLE == S_WRECKS
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Ash in long ripples, and hulls half sunk in it: ribs, torn plates, holes.
    float d1 = fbm3( gp / 60.0 );
    float w = dot( gp, vec2( 0.42, 0.9 ) ) * 0.55 + d1 * 11.0;
    vec3 c = mix( band0, band2, 0.25 + 0.6 * d1 ) * ( 0.94 + 0.06 * sin( w ) );
    s.n = normalize( s.n + vec3( 0.42, 0.0, -0.9 ) * cos( w ) * 0.14 * detail );
    c *= 0.88 + 0.22 * vn( gp / 2.2 );
    float best = 0.0;
    vec2 bu = vec2( 0.0 );
    float bw = 1.0, bk = 0.0, bL = 1.0;
    ivec2 c0 = ivec2( floor( gp / 400.0 ) );
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            ivec2 i = c0 + ivec2( dx, dz );
            if ( ihs( i, 17u ) > 0.72 ) continue;
            vec2 o = ( vec2( i ) + 0.25 + 0.5 * vec2( ihs( i, 18u ), ihs( i, 19u ) ) ) * 400.0;
            float L = 130.0 + 90.0 * ihs( i, 21u ), W = 26.0 + 18.0 * ihs( i, 22u );
            vec2 q = turn2( gp - o, ihs( i, 20u ) * 6.2831853 );
            float ww = W * sqrt( max( 0.0, 1.0 - pow( abs( q.x / L ), 3.0 ) ) );
            if ( abs( q.y ) < ww ) { best = 1.0; bu = q; bw = ww; bk = ihs( i, 23u ); bL = L; }
        }
    if ( best > 0.5 )
    {
        float v = bu.y / bw;
        vec2 id;
        float pe = tiles( vec2( bu.x, v * 40.0 ), vec2( 26.0, 13.0 ), id );
        vec3 hull = mix( band2, band3, 0.3 + 0.5 * h12( id + bk * 60.0 ) );
        hull *= 1.0 - 0.5 * wline( pe, 0.4 );
        hull = mix( hull, glowCol * 0.4, step( abs( v - 0.3 ), 0.1 ) * step( bk, 0.5 ) * 0.5 );
        // Torn open: the ribs and the dark inside.
        float gone = smoothstep( 0.5, 0.56, fbm3( bu / 33.0 + bk * 40.0 ) );
        float ribs = 1.0 - smoothstep( 1.3, 2.0, abs( mod( bu.x, 13.0 ) - 6.5 ) );
        float spine = 1.0 - smoothstep( 0.04, 0.07, abs( v ) );
        hull = mix( hull, mix( vec3( 0.015 ), band3 * 0.75, max( ribs, spine ) ), gone );
        // Ash has drifted over the lower edge and settled on the plates.
        float over = smoothstep( 0.45, 0.95, abs( v ) + 0.5 * ( fbm3( gp / 17.0 ) - 0.4 ) );
        c = mix( hull, c, clamp( over, 0.0, 1.0 ) );
        s.spec = mix( 0.25, 0.04, over );
        // One lamp still burns in some of them.
        float l = length( bu - vec2( bL * 0.55, 0.0 ) );
        s.emit += glowCol * ( 1.0 - smoothstep( 1.0, 2.2, l ) ) * step( 0.6, bk ) * step( 0.5, fract( time * 0.45 + bk * 5.0 ) ) * 1.6;
    }
    s.alb = c;
    s.ao = mix( 0.75, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
#endif

#if STYLE == S_CORE
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // A great engine: rings round great hubs, their segments at different heights, thin seams of heat.
    int iz = int( floor( gp.y / 980.0 ) );
    float r = 1e9;
    vec2 q = vec2( 0.0 );
    int hub = 0;
    for ( int d = -1; d <= 1; ++d )
    {
        vec2 p = gp - vec2( 360.0 + ( ( ( iz + d ) & 1 ) == 1 ? 170.0 : -170.0 ), ( float( iz + d ) + 0.5 ) * 980.0 );
        if ( length( p ) < r ) { r = length( p ); q = p; hub = iz + d; }
    }
    int ring = int( floor( r / 44.0 ) );
    float fr = r - float( ring ) * 44.0, n = 6.0 + float( ring ) * 2.0;
    float sg = ( atan( q.y, q.x ) / 6.2831853 + 0.5 ) * n;
    int seg = int( floor( sg ) );
    float ea = min( fract( sg ), 1.0 - fract( sg ) ) / n * 6.2831853 * r;
    float e = min( min( fr, 44.0 - fr ), ea );
    float k = ihs( ivec2( ring * 131 + hub, seg ), 26u );
    vec3 c = mix( band0, band2, 0.25 + 0.7 * k );
    c *= 0.82 + 0.3 * fbm3( gp / 13.0 );
    c = mix( c, band3 * 0.85, ( 1.0 - smoothstep( 1.0, 3.0, e ) ) * 0.6 );
    c *= 1.0 - 0.75 * wline( e, 0.7 );
    // Script on some segments: short strokes along the ring.
    if ( k > 0.6 )
    {
        float col = floor( fract( sg ) * 14.0 ), rw = floor( fr / 5.5 );
        float mark = step( 0.5, h12( vec2( col + float( seg ) * 17.0, rw + float( ring ) * 9.0 ) ) );
        vec2 mf = vec2( fract( fract( sg ) * 14.0 ), fract( fr / 5.5 ) );
        mark *= step( 0.2, mf.x ) * step( mf.x, 0.8 ) * step( 0.25, mf.y ) * step( mf.y, 0.6 ) * step( 9.0, fr ) * step( fr, 36.0 );
        s.emit += glowCol * mark * ( 0.12 + 0.3 * smoothstep( 0.6, 1.0, sin( float( ring ) * 1.7 - time * 1.2 ) ) );
    }
    s.emit += glowCol * wline( e - 0.2, 0.35 ) * step( k, glowAmount * 0.5 ) * 0.7;
    if ( ring == 0 ) s.emit += glowCol * ( 1.0 - smoothstep( 6.0, 30.0, r ) ) * ( 0.5 + 0.2 * sin( time * 1.5 ) );
    s.alb = c;
    s.spec = 0.35;
    s.gloss = 36.0;
    s.ao = 1.0 - 0.3 * ( 1.0 - smoothstep( 0.0, 5.0, e ) );
}
#endif

#if STYLE == S_WEAVE
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Streets that never meet at a corner: arcs woven through each other, the houses in bands along them.
    ivec2 c0 = ivec2( floor( gp / 220.0 ) );
    vec2 f = gp - vec2( c0 ) * 220.0;
    if ( ihs( c0, 27u ) < 0.5 ) f.x = 220.0 - f.x;
    float d1 = length( f ) - 110.0, d2 = length( 220.0 - f ) - 110.0;
    float d = min( abs( d1 ), abs( d2 ) );
    vec2 o = abs( d1 ) < abs( d2 ) ? f : 220.0 - f;
    float ar = atan( o.y, o.x );
    vec3 c;
    if ( d < 24.0 )
    {
        // The way: pale, finely ribbed across, a thread of light in its middle.
        c = band2 * ( 0.72 + 0.1 * vn( gp / 6.0 ) );
        c *= 1.0 - 0.22 * wline( ( abs( fract( ar * 22.0 ) - 0.5 ) - 0.5 ) * 5.0, 0.4 );
        c = mix( c, band3, wline( d - 21.0, 1.1 ) * 0.7 );
        float run = smoothstep( 0.8, 1.0, sin( ar * 4.0 - time * 1.1 + float( c0.x * 3 + c0.y * 5 ) ) );
        s.emit += glowCol * wline( d, 0.6 ) * ( 0.3 + 0.8 * run );
        s.ao = 0.85;
    }
    else
    {
        // Houses: bands at a distance from the way, cut by rays, roofs in many tones, courts in the middle.
        float bd = ( d - 24.0 ) / 14.0, bi = floor( bd ), bf = fract( bd );
        float n = 14.0 + bi * 2.0;
        float sg = ar / 1.5707963 * n, si = floor( sg );
        float ea = min( fract( sg ), 1.0 - fract( sg ) ) / n * 1.5707963 * length( o );
        float e = min( min( bf, 1.0 - bf ) * 14.0, ea );
        float k = h12( vec2( bi * 31.0 + si, float( c0.x * 7 + c0.y * 13 ) + ( abs( d1 ) < abs( d2 ) ? 0.0 : 3.0 ) ) );
        c = mix( band0, band3, 0.18 + 0.6 * k );
        c *= 0.84 + 0.25 * vn( gp / 4.0 );
        c *= 1.0 - 0.7 * wline( e, 1.0 );
        c = mix( c, band3 * 1.1, ( 1.0 - smoothstep( 1.4, 2.6, e ) ) * 0.25 );
        if ( k < 0.12 ) c = band0 * 0.5;   // a court
        float lit = step( 0.72, k ) * ( 1.0 - smoothstep( 0.7, 1.5, length( vec2( bf - 0.5, 0.0 ) ) * 14.0 ) ) * step( 0.35, fract( sg * 3.0 ) );
        s.emit += mix( glowCol, vec3( 1.0, 0.85, 0.6 ), 0.4 ) * lit * 0.4;
        s.ao = 1.0 - 0.25 * ( 1.0 - smoothstep( 0.0, 3.0, e ) );
    }
    s.alb = c;
    s.spec = 0.12;
    s.gloss = 24.0;
}
#endif

#if STYLE == S_SLIPS
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Dry docks side by side: walls with rails and numbers, blocks on the floor, hulls in every state.
    int ix = int( floor( gp.x / 214.0 ) );
    float sx = gp.x - ( float( ix ) + 0.5 ) * 214.0, fx = abs( sx ), o = ih( ivec2( ix, 5 ) ) * 560.0;
    int iz = int( floor( ( gp.y + o ) / 560.0 ) );
    float fz = gp.y + o - float( iz ) * 560.0;
    bool bay = fx < 68.0 && fz > 46.0;
    vec3 c;
    vec2 id;
    if ( !bay )
    {
        float pe = tiles( gp, vec2( 39.0, 39.0 ), id );
        c = mix( band1, band2, 0.3 + 0.6 * h12( id + 1.0 ) ) * ( 1.0 - 0.4 * wline( pe, 0.4 ) );
        c *= 0.78 + 0.34 * fbm3( gp / 25.0 );
        // Crane rails, and the edge painted against a fall.
        float rail = max( wline( fx - 80.0, 1.0 ), wline( fx - 88.0, 1.0 ) );
        c = mix( c, band3 * 1.15, rail );
        c *= 1.0 - 0.35 * step( abs( fx - 84.0 ), 5.0 ) * step( 0.6, fract( gp.y / 6.0 ) );
        float edge = fz < 46.0 ? 46.0 - fz : fx - 68.0;
        c = mix( c, mix( vec3( 0.5, 0.36, 0.05 ), vec3( 0.04 ), step( 0.5, fract( ( gp.x + gp.y ) / 9.0 ) ) ), wline( edge - 3.0, 1.8 ) * step( fx, 74.0 ) * 0.8 );
        s.emit += glowCol * ( 1.0 - smoothstep( 0.8, 1.7, length( vec2( fx - 74.0, ( abs( fract( gp.y / 47.0 ) - 0.5 ) ) * 47.0 ) ) ) ) * 0.9;
        s.ao = 1.0;
    }
    else
    {
        float pe = tiles( gp, vec2( 30.0, 60.0 ), id );
        c = band0 * ( 0.55 + 0.25 * h12( id ) ) * ( 1.0 - 0.35 * wline( pe, 0.4 ) );
        c = mix( c, band0 * 0.35, smoothstep( 0.55, 0.75, fbm3( gp / 19.0 + 3.0 ) ) * 0.7 );   // oil
        float blocks = step( abs( sx ), 9.0 ) * step( abs( mod( fz, 26.0 ) - 13.0 ), 5.0 );
        c = mix( c, band2 * 0.7, blocks );
        float k = ihs( ivec2( ix, iz ), 30u );
        if ( k < 0.62 )
        {
            float u = ( fz - 303.0 ) / 205.0, w = 40.0 * sqrt( max( 0.0, 1.0 - u * u * u * u ) );
            if ( fx < w )
            {
                float v = sx / w, built = 0.25 + 1.2 * k;   // how far along the yard has come
                float done = step( u * 0.5 + 0.5 + 0.12 * ( vn( gp / 18.0 ) - 0.5 ), built );
                float he = tiles( vec2( fz, v * 40.0 ), vec2( 30.0, 13.0 ), id );
                vec3 skin = mix( band2, band3 * 1.1, h12( id + float( iz ) ) ) * ( 1.0 - 0.45 * wline( he, 0.4 ) );
                skin = mix( skin, glowCol * 0.45, step( abs( v ), 0.14 ) * step( k, 0.3 ) );
                float ribs = max( 1.0 - smoothstep( 1.2, 1.9, abs( mod( fz, 14.0 ) - 7.0 ) ), 1.0 - smoothstep( 0.05, 0.08, abs( v ) ) );
                ribs = max( ribs, 1.0 - smoothstep( 0.03, 0.06, 1.0 - abs( v ) ) );
                c = mix( mix( c * 0.5, band3 * 0.9, ribs ), skin, done );
                float seam = abs( u * 0.5 + 0.5 - built );
                float weld = ( 1.0 - smoothstep( 0.0, 0.02, seam ) ) * step( 0.7, h12( vec2( floor( sx / 9.0 ), floor( time * 9.0 ) ) ) );
                s.emit += vec3( 0.7, 0.85, 1.0 ) * weld * 1.6;
                s.spec = 0.3;
            }
        }
        s.ao = 0.55 + 0.45 * smoothstep( 0.0, 26.0, 68.0 - fx ) * smoothstep( 0.0, 26.0, fz - 46.0 );
    }
    s.alb = c;
    s.spec = max( s.spec, 0.16 );
    s.gloss = 26.0;
}
#endif

#if STYLE == S_SCRAP
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Heaps of scrap with lanes between them: thousands of bits, rust, paint of other ships, glints.
    float f1 = 1e9, f2 = 1e9, tone = 0.0;
    ivec2 c0 = ivec2( floor( gp / 150.0 ) );
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            ivec2 i = c0 + ivec2( dx, dz );
            float d = length( gp - ( vec2( i ) + 0.15 + 0.7 * vec2( ihs( i, 33u ), ihs( i, 34u ) ) ) * 150.0 );
            if ( d < f1 ) { f2 = f1; f1 = d; tone = ihs( i, 36u ); } else f2 = min( f2, d );
        }
    float heap = smoothstep( 9.0, 22.0, f2 - f1 );
    vec3 way = band0 * ( 0.8 + 0.4 * fbm3( gp / 9.0 ) );
    way *= 1.0 - 0.25 * smoothstep( 0.45, 0.7, vn( vec2( gp.x / 3.0, gp.y / 30.0 ) ) );
    cells( gp / 12.0, 0.95 );
    float big = h12( cId + 4.0 );
    vec2 ax = normalize( h22( cId + 9.0 ) - 0.5 );
    vec2 bn = h22( cId + 21.0 ) - 0.5;
    float ed = cEdge;
    vec3 rust = mix( vec3( 0.23, 0.09, 0.035 ), vec3( 0.36, 0.17, 0.07 ), big );
    vec3 steel = mix( band1, band3, big );
    vec3 coat = big < 0.33 ? glowCol * 0.45 : big < 0.66 ? vec3( 0.1, 0.2, 0.28 ) : vec3( 0.42, 0.33, 0.1 );
    float kind = h12( cId + 33.0 );
    vec3 bit = kind < 0.5 ? rust : kind < 0.93 ? steel : coat;
    bit *= 0.75 + 0.35 * step( 0.5, fract( dot( gp, ax ) / 2.4 ) );
    bit = mix( bit, bit * 0.25, 1.0 - smoothstep( 0.03, 0.12, ed ) );
    bit = mix( bit, vec3( dot( bit, vec3( 0.33 ) ) ) * vec3( 1.1, 0.95, 0.85 ), 0.35 ) * ( 0.75 + 0.45 * tone );
    s.n = normalize( s.n + vec3( bn.x, 0.0, bn.y ) * 1.5 * heap );
    s.alb = mix( way, bit, heap );
    s.spec = heap * ( kind > 0.45 ? 0.55 : 0.08 );
    s.gloss = 30.0;
    // Something still under current, deep in the heap.
    float sp = step( 0.992, h12( cId + 55.0 ) ) * step( 0.8, h12( vec2( floor( time * 8.0 ), cId.x ) ) );
    s.emit += glowCol * sp * heap * 0.9;
    s.ao = mix( 0.72, 1.0, smoothstep( -relief * 0.4, relief * 0.5, h ) );
}
#endif

#if STYLE == S_CRUCIBLE
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Round furnaces in staggered rows, their stone rings glowing at the inner lip, plates laid round them.
    float best = 1e9;
    vec2 q = vec2( 0.0 );
    int iz0 = int( floor( gp.y / 218.0 ) );
    for ( int d = -1; d <= 1; ++d )
        for ( int k = -1; k <= 1; ++k )
        {
            int iz = iz0 + d;
            float ox = ( iz & 1 ) == 1 ? 126.0 : 0.0;
            vec2 p = gp - vec2( ( floor( ( gp.x + ox ) / 252.0 ) + float( k ) + 0.5 ) * 252.0 - ox, ( float( iz ) + 0.5 ) * 218.0 );
            if ( length( p ) < best ) { best = length( p ); q = p; }
        }
    float r = best, a = atan( q.y, q.x );
    vec3 c;
    if ( r < 68.0 )
    {
        float st = fract( a / 6.2831853 * 26.0 );
        c = mix( band2, band3, 0.5 * h12( vec2( floor( a / 6.2831853 * 26.0 ), floor( r / 9.0 ) ) ) );
        c *= 1.0 - 0.55 * wline( min( st, 1.0 - st ) * r * 0.2417, 0.5 );
        c *= 1.0 - 0.5 * wline( r - 59.0, 0.6 );
        s.emit += waterCol * ( 1.0 - smoothstep( 50.0, 58.0, r ) ) * ( 0.9 + 0.15 * sin( time * 2.0 + a * 3.0 ) );
    }
    else
    {
        float rg = floor( ( r - 68.0 ) / 21.0 ), n = 18.0 + rg * 6.0;
        float sg = ( a / 6.2831853 + 0.5 ) * n;
        float e = min( mod( r - 68.0, 21.0 ), 21.0 - mod( r - 68.0, 21.0 ) );
        e = min( e, min( fract( sg ), 1.0 - fract( sg ) ) / n * 6.2831853 * r );
        c = mix( band0, band2, 0.2 + 0.6 * h12( vec2( floor( sg ), rg * 3.0 ) ) );
        c *= 1.0 - 0.5 * wline( e, 0.5 );
        c *= 0.75 + 0.35 * fbm3( gp / 21.0 );
        c = mix( c, c * vec3( 1.5, 0.75, 0.5 ), ( 1.0 - smoothstep( 68.0, 105.0, r ) ) * 0.5 );   // heat has coloured them
        float pipe = wline( abs( mod( a / 6.2831853 * 3.0 + 0.1, 1.0 ) - 0.5 ) * r * 2.094, 2.6 ) * step( r, 108.0 );
        c = mix( c, band3 * 0.7, pipe );
    }
    s.alb = c;
    s.spec = 0.14;
    s.gloss = 22.0;
    s.ao = 1.0 - 0.35 * ( 1.0 - smoothstep( 68.0, 78.0, r ) ) * step( 68.0, r );
}
#endif
)";

}   // namespace zenith
