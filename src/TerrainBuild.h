/**
 * @file TerrainBuild.h
 * @brief What the files of the ground share: its noises (the same numbers as the shaders') and the Builder that fills
 *        a chunk's geometry with boxes, cylinders, pipes, domes and rocks.
 * @author Rene Weller
 */
#pragma once

#include "Terrain.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <vector>

namespace zenith::ground
{

/** @brief What a vertex is made of (the ground shader's fragMat.x). */
enum MatE : int
{
    M_GROUND = 0, M_BUILDING = 1, M_METAL = 2, M_LAMP = 3, M_ROCK = 4, M_PLANT = 5, M_HALL = 6, M_HOT = 7, M_THING = 8, M_SHADE = 9   ///< M_THING: the surface's own stuff (its shader's thing()), M_SHADE: a shadow on the ground
};

inline uint32_t hash2( int x, int y, uint32_t seed )
{
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + seed * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    return h ^ ( h >> 16 );
}

inline float hashf( int x, int y, uint32_t seed ) { return ( hash2( x, y, seed ) & 0xffffff ) / 16777215.0f; }

/** @brief Smooth value noise in [-1, 1]. */
inline float vnoise( float x, float y, uint32_t seed )
{
    int   ix = (int)std::floor( x ), iy = (int)std::floor( y );
    float fx = x - ix, fy = y - iy;
    float ux = fx * fx * ( 3 - 2 * fx ), uy = fy * fy * ( 3 - 2 * fy );
    float a = hashf( ix, iy, seed ), b = hashf( ix + 1, iy, seed ), c = hashf( ix, iy + 1, seed ),
          d = hashf( ix + 1, iy + 1, seed );
    return ( lerpf( lerpf( a, b, ux ), lerpf( c, d, ux ), uy ) ) * 2.0f - 1.0f;
}

inline float fbm( float x, float y, uint32_t seed, int oct )
{
    float s = 0, amp = 0.5f, f = 1;
    for ( int i = 0; i < oct; ++i )
    {
        s += vnoise( x * f, y * f, seed + i * 101 ) * amp;
        f *= 2.03f;
        amp *= 0.5f;
    }
    return s;
}

inline float smooth( float a, float b, float x )
{
    float t = clampf( ( x - a ) / ( b - a ), 0.0f, 1.0f );
    return t * t * ( 3 - 2 * t );
}

/** @brief The shader's h22: two numbers 0..1 of a cell. */
inline Vector2 pcg2( int cx, int cy )
{
    uint32_t x = (uint32_t)( cx + 65536 ), y = (uint32_t)( cy + 65536 );
    x = x * 1664525u + 1013904223u;
    y = y * 1664525u + 1013904223u;
    x += y * 1664525u;
    y += x * 1664525u;
    x ^= x >> 16;
    y ^= y >> 16;
    x += y * 1664525u;
    y += x * 1664525u;
    x ^= x >> 16;
    y ^= y >> 16;
    return { (float)( x * ( 1.0 / 4294967296.0 ) ), (float)( y * ( 1.0 / 4294967296.0 ) ) };
}

inline Color numColor( const Line &l, size_t i, Color def ) { return parseColor( l.arg( i ), def ); }

inline Color withAlpha( Color c, int a ) { return { c.r, c.g, c.b, (unsigned char)std::clamp( a, 0, 255 ) }; }

/** @brief Fills chunk geometry: vertices with their material, indexed triangles, a new part when one is full. */
class Builder
{
public:
    explicit Builder( Terrain::Geometry &geo ) : m_geo( geo )
    {
        if ( m_geo.m_parts.empty() ) m_geo.m_parts.emplace_back();
    }

    /** @return true when n more vertices fit (a new part is started when this one is full) */
    bool room( int n )
    {
        if ( count() + n <= 65535 ) return true;
        if ( (int)m_geo.m_parts.size() >= Terrain::MaxParts ) return false;
        m_geo.m_parts.emplace_back();
        return true;
    }

    int count() const { return (int)( m_geo.m_parts.back().m_pos.size() / 3 ); }

    int vert( Vector3 p, Vector3 n, Color c, float u, float v, float mat, float rnd, Vector4 t = { 0, 0, 0, 0 } )
    {
        Terrain::Geometry::Part &q = m_geo.m_parts.back();
        q.m_pos.insert( q.m_pos.end(), { p.x, p.y, p.z } );
        q.m_nrm.insert( q.m_nrm.end(), { n.x, n.y, n.z } );
        q.m_col.insert( q.m_col.end(), { c.r, c.g, c.b, c.a } );
        q.m_uv.insert( q.m_uv.end(), { u, v } );
        q.m_uv2.insert( q.m_uv2.end(), { mat, rnd } );
        q.m_tan.insert( q.m_tan.end(), { t.x, t.y, t.z, t.w } );
        return count() - 1;
    }

    void tri( int a, int b, int c )
    {
        Terrain::Geometry::Part &q = m_geo.m_parts.back();
        q.m_idx.insert( q.m_idx.end(), { (unsigned short)a, (unsigned short)b, (unsigned short)c } );
    }

    void quad( int a, int b, int c, int d )
    {
        tri( a, b, c );
        tri( a, c, d );
    }

    /**
     * @brief A box standing on its base (no bottom): flat faces, each with its own surface coordinates (walls: along
     *        the wall and up; the roof: from its middle) and the half size in the tangent (roof edges, windows).
     */
    void box( Vector3 c, Vector3 h, Color top, Color side, float mat, float rnd, float taper = 0.0f )
    {
        if ( !stands( c.x, c.z ) || !room( 20 ) ) return;
        float   tx = h.x * ( 1 - taper ), tz = h.z * ( 1 - taper );
        Vector4 tan = { tx, tz, h.y * 2, 0 };
        float   y0 = c.y - h.y, y1 = c.y + h.y;
        auto    P = [&]( float dx, float y, float dz ) { return Vector3{ c.x + dx * m_cs + dz * m_sn, y, c.z - dx * m_sn + dz * m_cs }; };
        if ( m_ground > -1e8f && (int)mat != M_LAMP )
        {
            Vector2 f[4];
            for ( int i = 0; i < 4; ++i )
            {
                Vector3 q = P( i & 1 ? h.x : -h.x, 0, i & 2 ? h.z : -h.z );
                f[i] = { q.x, q.z };
            }
            shadow( f, 4, y0, y1, 1.0f - taper );
        }
        int     a = vert( P( -tx, y1, -tz ), { 0, 1, 0 }, top, -tx, tz, mat, rnd, tan );
        int     b = vert( P( tx, y1, -tz ), { 0, 1, 0 }, top, tx, tz, mat, rnd, tan );
        int     cc = vert( P( tx, y1, tz ), { 0, 1, 0 }, top, tx, -tz, mat, rnd, tan );
        int     d = vert( P( -tx, y1, tz ), { 0, 1, 0 }, top, -tx, -tz, mat, rnd, tan );
        quad( a, b, cc, d );
        // The walls, counter-clockwise seen from above: bottom corners p0 p1, top corners q0 q1.
        const Vector3 p[4] = { P( -h.x, y0, h.z ), P( h.x, y0, h.z ), P( h.x, y0, -h.z ), P( -h.x, y0, -h.z ) };
        const Vector3 q[4] = { P( -tx, y1, tz ), P( tx, y1, tz ), P( tx, y1, -tz ), P( -tx, y1, -tz ) };
        for ( int i = 0; i < 4; ++i )
        {
            int     j = ( i + 1 ) & 3;
            Vector3 n = Vector3Normalize( Vector3CrossProduct( Vector3Subtract( p[j], p[i] ),
                                                               Vector3Subtract( q[i], p[i] ) ) );
            Vector3 mid = Vector3Scale( Vector3Add( p[i], p[j] ), 0.5f );
            if ( Vector3DotProduct( n, Vector3Subtract( mid, { c.x, mid.y, c.z } ) ) < 0 ) n = Vector3Negate( n );
            float len = Vector3Distance( p[i], p[j] );
            int   v0 = vert( p[i], n, side, 0, 0, mat, rnd, tan ), v1 = vert( p[j], n, side, len, 0, mat, rnd, tan );
            int   v2 = vert( q[j], n, side, len, h.y * 2, mat, rnd, tan ), v3 = vert( q[i], n, side, 0, h.y * 2, mat, rnd, tan );
            quad( v0, v1, v2, v3 );
        }
    }

    /**
     * @brief A house with a pitched roof along its x (turned with turn()): walls to c.y + h.y, the ridge higher by rise.
     * @param[in] c     the middle of its walls
     * @param[in] h     half its length, height and depth
     * @param[in] rise  how much higher the ridge lies
     */
    void gable( Vector3 c, Vector3 h, float rise, Color roof, Color side, float mat, float roofMat, float rnd )
    {
        if ( !stands( c.x, c.z ) || !room( 32 ) ) return;
        box( c, h, roof, side, mat, rnd );
        float y1 = c.y + h.y, o = 1.2f;   // the eaves reach over the walls
        auto  P = [&]( float dx, float y, float dz ) { return Vector3{ c.x + dx * m_cs + dz * m_sn, y, c.z - dx * m_sn + dz * m_cs }; };
        auto  N = [&]( float dx, float y, float dz ) { return Vector3Normalize( { dx * m_cs + dz * m_sn, y, -dx * m_sn + dz * m_cs } ); };
        float slant = exact::hypot( h.z + o, rise ), hx = h.x + o, hz = h.z + o;
        for ( int k = -1; k <= 1; k += 2 )
        {
            Vector3 n = N( 0, hz, rise * k );
            Vector4 t = { hx, slant, 0, 0 };
            int     v = vert( P( -hx, y1, hz * k ), n, roof, -hx, 0, roofMat, rnd, t );
            vert( P( hx, y1, hz * k ), n, roof, hx, 0, roofMat, rnd, t );
            vert( P( hx, y1 + rise, 0 ), n, roof, hx, slant, roofMat, rnd, t );
            vert( P( -hx, y1 + rise, 0 ), n, roof, -hx, slant, roofMat, rnd, t );
            quad( v, v + 1, v + 2, v + 3 );
            Vector3 e = N( (float)k, 0, 0 );
            int     w = vert( P( h.x * k, y1, -h.z ), e, side, 0, 0, M_METAL, rnd );
            vert( P( h.x * k, y1, h.z ), e, side, h.z * 2, 0, M_METAL, rnd );
            vert( P( h.x * k, y1 + rise * 0.95f, 0 ), e, side, h.z, rise, M_METAL, rnd );
            tri( w, w + 1, w + 2 );
        }
    }

    /** @brief Boxes and houses from now on stand turned (radians, seen from above against the clock). */
    void turn( float a )
    {
        m_cs = exact::cos( a );
        m_sn = exact::sin( a );
    }

    /**
     * @brief Boxes and cylinders from now on throw a shadow onto a level ground.
     * @param[in] ground  its height (nothing throws one while it is below -1e8)
     * @param[in] dir     where a shadow's tip lies for a unit of height (x, z)
     */
    void cast( float ground, Vector2 dir )
    {
        m_ground = ground;
        m_shade = dir;
    }
    void cast( float ground ) { m_ground = ground; }

    /** @brief The shadow of an upright thing: its outline (convex) at the foot and at the top. */
    void shadow( const Vector2 *foot, int n, float y0, float y1, float top = 1.0f )
    {
        if ( m_ground < -1e8f || y1 - m_ground < 3.0f || n > 16 ) return;
        // The hull of the outline thrown from its lower and from its upper end.
        Vector2 p[32];
        Vector2 c = { 0, 0 };
        for ( int i = 0; i < n; ++i ) c = { c.x + foot[i].x / n, c.y + foot[i].y / n };
        float a = std::max( 0.0f, y0 - m_ground ), b = y1 - m_ground;
        for ( int i = 0; i < n; ++i )
        {
            p[i] = { foot[i].x + m_shade.x * a, foot[i].y + m_shade.y * a };
            p[n + i] = { c.x + ( foot[i].x - c.x ) * top + m_shade.x * b, c.y + ( foot[i].y - c.y ) * top + m_shade.y * b };
        }
        std::sort( p, p + 2 * n, []( Vector2 u, Vector2 v ) { return u.x < v.x || ( u.x == v.x && u.y < v.y ); } );
        Vector2 h[64];
        int     k = 0;
        auto    turnOf = []( Vector2 o, Vector2 u, Vector2 v ) { return ( u.x - o.x ) * ( v.y - o.y ) - ( u.y - o.y ) * ( v.x - o.x ); };
        for ( int i = 0; i < 2 * n; ++i )
        {
            while ( k >= 2 && turnOf( h[k - 2], h[k - 1], p[i] ) <= 0 ) --k;
            h[k++] = p[i];
        }
        for ( int i = 2 * n - 2, t = k + 1; i >= 0; --i )
        {
            while ( k >= t && turnOf( h[k - 2], h[k - 1], p[i] ) <= 0 ) --k;
            h[k++] = p[i];
        }
        --k;
        if ( k < 3 || !room( k ) ) return;
        // Each a little lower than the last: where two meet, the second fails the depth test and nothing darkens twice.
        float y = m_ground + 1.6f - 0.04f * (float)( m_shadows++ % 40 );
        int   v0 = count();
        for ( int i = 0; i < k; ++i ) vert( { h[i].x, y, h[i].y }, { 0, 1, 0 }, BLACK, 0, 0, M_SHADE, 0 );
        for ( int i = 1; i + 1 < k; ++i ) tri( v0, v0 + i + 1, v0 + i );
    }

    /** @brief Only what keep( x, z ) says true to is built from now on (nothing: all of it). */
    void only( std::function<bool( float, float )> keep ) { m_keep = std::move( keep ); }

    /** @return the place is not left out (only()) */
    bool stands( float x, float z ) const { return !m_keep || m_keep( x, z ); }

    /** @brief Sets the surface coordinates of the last n vertices (a lamp's blink: rate a second, phase). */
    void setUvLast( int n, float u, float v )
    {
        std::vector<float> &uv = m_geo.m_parts.back().m_uv;
        for ( size_t i = uv.size() - (size_t)std::min( n, count() ) * 2; i < uv.size(); i += 2 )
        {
            uv[i] = u;
            uv[i + 1] = v;
        }
    }

    /**
     * @brief The last cylinder's top gets its place from its middle as surface coordinates and its radius in the tangent
     *        (for a surface's own stuff that paints a lid).
     * @param[in] n     its vertices: the middle and the rim
     * @param[in] r     its radius
     * @param[in] step  the angle from one to the next
     */
    void discUv( int n, float r, float step )
    {
        Terrain::Geometry::Part &q = m_geo.m_parts.back();
        int                      first = count() - n;
        for ( int i = 0; i < n; ++i )
        {
            float  a = ( i - 1 ) * step;
            size_t v = (size_t)( first + i );
            q.m_uv[v * 2] = i ? exact::cos( a ) * r : 0.0f;
            q.m_uv[v * 2 + 1] = i ? -exact::sin( a ) * r : 0.0f;
            q.m_tan[v * 4] = r;
        }
    }

    /** @brief A small light: steady (rate 0), blinking (rate > 0 a second) or pulsing (rate < 0). */
    void lamp( Vector3 c, float s, Color col, float rate, float phase )
    {
        if ( !stands( c.x, c.z ) || !room( 20 ) ) return;
        box( c, { s, s * 0.7f, s }, col, col, M_LAMP, 0 );
        setUvLast( 20, rate, phase );
    }

    /**
     * @brief An upright (tapering) cylinder with smooth sides and a flat top of its own material; a lamp top gets
     *        topRate as its blink (see lamp).
     */
    void cylinder( Vector3 base, float r0, float r1, float hgt, int sides, Color side, Color top, float mat, float topMat,
                   float rnd, float angle = 0.0f, float topRate = 0.0f )
    {
        if ( !stands( base.x, base.z ) || !room( sides * 3 + 3 ) ) return;
        if ( m_ground > -1e8f && (int)mat != M_LAMP )
        {
            Vector2 f[12];
            for ( int i = 0; i < 12; ++i ) f[i] = { base.x + r0 * exact::cos( i * Pi / 6 ), base.z + r0 * exact::sin( i * Pi / 6 ) };
            shadow( f, 12, base.y, base.y + hgt, r1 / std::max( 0.01f, r0 ) );
        }
        int   first = count();
        float slope = ( r0 - r1 ) / std::max( 0.01f, hgt );
        for ( int i = 0; i <= sides; ++i )
        {
            float   a = angle + i / (float)sides * 2 * Pi, cs = exact::cos( a ), sn = exact::sin( a );
            Vector3 n = Vector3Normalize( { cs, slope, sn } );
            // A lamp's surface coordinates are its blink, not a place.
            bool  lampSide = (int)mat == M_LAMP;
            float u = lampSide ? topRate : i / (float)sides * 2 * Pi * r0;
            vert( { base.x + cs * r0, base.y, base.z + sn * r0 }, n, side, u, lampSide ? rnd : 0, mat, rnd );
            vert( { base.x + cs * r1, base.y + hgt, base.z + sn * r1 }, n, side, u, lampSide ? rnd : hgt, mat, rnd );
        }
        for ( int i = 0; i < sides; ++i ) quad( first + i * 2, first + i * 2 + 2, first + i * 2 + 3,
                                                first + i * 2 + 1 );
        if ( r1 <= 0.01f ) return;
        int centre = vert( { base.x, base.y + hgt, base.z }, { 0, 1, 0 }, top, topRate, rnd, topMat, rnd );
        for ( int i = 0; i <= sides; ++i )
        {
            float a = angle + i / (float)sides * 2 * Pi;
            vert( { base.x + exact::cos( a ) * r1, base.y + hgt, base.z + exact::sin( a ) * r1 }, { 0, 1, 0 }, top, topRate,
                  rnd, topMat, rnd );
        }
        for ( int i = 0; i < sides; ++i ) tri( centre, centre + 1 + i, centre + 2 + i );
    }

    /** @brief A lying pipe from a to b (horizontal), smooth all round. */
    void pipe( Vector3 a, Vector3 b, float r, int sides, Color col, float rnd )
    {
        if ( !stands( ( a.x + b.x ) * 0.5f, ( a.z + b.z ) * 0.5f ) || !room( ( sides + 1 ) * 2 ) ) return;
        Vector3 ax = Vector3Normalize( Vector3Subtract( b, a ) );
        Vector3 up = { 0, 1, 0 }, side = Vector3Normalize( Vector3CrossProduct( ax, up ) );
        float   len = Vector3Distance( a, b );
        int     first = count();
        for ( int i = 0; i <= sides; ++i )
        {
            float   t = i / (float)sides * Pi;   // the upper half is all the camera sees
            Vector3 n = Vector3Add( Vector3Scale( side, exact::cos( t ) ), Vector3Scale( up, exact::sin( t ) ) );
            vert( Vector3Add( a, Vector3Scale( n, r ) ), n, col, 0, t * r, M_METAL, rnd );
            vert( Vector3Add( b, Vector3Scale( n, r ) ), n, col, len, t * r, M_METAL, rnd );
        }
        for ( int i = 0; i < sides; ++i ) quad( first + i * 2, first + i * 2 + 1, first + i * 2 + 3,
                                                first + i * 2 + 2 );
    }

    /** @brief A dome (half a squashed sphere). */
    void dome( Vector3 c, float r, float hgt, Color col, float mat, float rnd, int seg = 10, int rings = 4 )
    {
        if ( !stands( c.x, c.z ) || !room( seg * rings + 1 ) ) return;
        int first = count();
        for ( int j = 0; j < rings; ++j )
        {
            float t = j / (float)rings * Pi * 0.5f, cr = exact::cos( t ), sr = exact::sin( t );
            for ( int i = 0; i < seg; ++i )
            {
                float   a = i / (float)seg * 2 * Pi;
                Vector3 n = Vector3Normalize( { exact::cos( a ) * cr / r, sr / std::max( 0.1f, hgt ), exact::sin( a ) * cr / r } );
                vert( { c.x + exact::cos( a ) * cr * r, c.y + sr * hgt, c.z + exact::sin( a ) * cr * r }, n, col, a * r,
                      sr * hgt, mat, rnd );
            }
        }
        int top = vert( { c.x, c.y + hgt, c.z }, { 0, 1, 0 }, col, 0, hgt, mat, rnd );
        for ( int j = 0; j + 1 < rings; ++j )
            for ( int i = 0; i < seg; ++i )
            {
                int i1 = ( i + 1 ) % seg;
                quad( first + j * seg + i, first + j * seg + i1, first + ( j + 1 ) * seg + i1,
                      first + ( j + 1 ) * seg + i );
            }
        for ( int i = 0; i < seg; ++i ) tri( first + ( rings - 1 ) * seg + i,
                                             first + ( rings - 1 ) * seg + ( i + 1 ) % seg, top );
    }

    /** @brief A rock: a lumpy sphere (subdivided icosahedron) that tumbles about its middle (in the tangent). */
    void rock( Vector3 c, float r, Color col, float spin, uint32_t seed, Rng &rng )
    {
        struct Ico
        {
            std::vector<Vector3> m_v;
            std::vector<int>     m_t;
        };
        static const Ico ico = []() {
            Ico   s;
            float t = ( 1.0f + std::sqrt( 5.0f ) ) * 0.5f;
            s.m_v = { { -1, t, 0 }, { 1, t, 0 }, { -1, -t, 0 }, { 1, -t, 0 }, { 0, -1, t }, { 0, 1, t },
                      { 0, -1, -t }, { 0, 1, -t }, { t, 0, -1 }, { t, 0, 1 }, { -t, 0, -1 }, { -t, 0, 1 } };
            for ( Vector3 &v : s.m_v ) v = Vector3Normalize( v );
            std::vector<int> f = { 0, 11, 5, 0, 5, 1, 0, 1, 7, 0, 7, 10, 0, 10, 11, 1, 5, 9, 5, 11, 4, 11, 10, 2, 10, 7, 6,
                                   7, 1, 8, 3, 9, 4, 3, 4, 2, 3, 2, 6, 3, 6, 8, 3, 8, 9, 4, 9, 5, 2, 4, 11, 6, 2, 10,
                                   8, 6, 7, 9, 8, 1 };
            // One subdivision: every edge's middle once.
            std::map<std::pair<int, int>, int> mids;
            auto mid = [&]( int a, int b ) {
                auto key = std::make_pair( std::min( a, b ), std::max( a, b ) );
                auto it = mids.find( key );
                if ( it != mids.end() ) return it->second;
                s.m_v.push_back( Vector3Normalize( Vector3Add( s.m_v[(size_t)a], s.m_v[(size_t)b] ) ) );
                return mids[key] = (int)s.m_v.size() - 1;
            };
            for ( size_t i = 0; i < f.size(); i += 3 )
            {
                int a = f[i], b = f[i + 1], cc = f[i + 2], ab = mid( a, b ), bc = mid( b, cc ), ca = mid( cc, a );
                s.m_t.insert( s.m_t.end(), { a, ab, ca, b, bc, ab, cc, ca, bc, ab, bc, ca } );
            }
            return s;
        }();
        int nv = (int)ico.m_v.size();
        if ( !stands( c.x, c.z ) || !room( nv ) ) return;
        Vector3 stretch = { rng.range( 0.8f, 1.3f ), rng.range( 0.6f, 0.9f ), rng.range( 0.8f, 1.3f ) };
        float   o = rng.range( 0, 100 );
        std::vector<Vector3> p( (size_t)nv ), n( (size_t)nv, { 0, 0, 0 } );
        for ( int i = 0; i < nv; ++i )
        {
            const Vector3 &v = ico.m_v[(size_t)i];
            float          k = 0.78f + 0.42f * fbm( v.x * 1.6f + o, v.y * 1.6f + v.z * 1.1f, seed, 3 ) +
                      0.12f * fbm( v.z * 4.0f + o, v.x * 4.0f - v.y * 2.0f, seed + 7, 2 );
            p[(size_t)i] = { v.x * k * stretch.x * r, v.y * k * stretch.y * r, v.z * k * stretch.z * r };
        }
        for ( size_t t = 0; t < ico.m_t.size(); t += 3 )
        {
            int     a = ico.m_t[t], b = ico.m_t[t + 1], cc = ico.m_t[t + 2];
            Vector3 fn = Vector3CrossProduct( Vector3Subtract( p[(size_t)b], p[(size_t)a] ),
                                              Vector3Subtract( p[(size_t)cc], p[(size_t)a] ) );
            for ( int q : { a, b, cc } ) n[(size_t)q] = Vector3Add( n[(size_t)q], fn );
        }
        int     first = count();
        Vector4 tan = { c.x, c.y, c.z, spin };
        for ( int i = 0; i < nv; ++i )
        {
            Vector3 nn = Vector3Normalize( n[(size_t)i] );
            if ( Vector3DotProduct( nn, p[(size_t)i] ) < 0 ) nn = Vector3Negate( nn );
            Color k = scaleColor( col, rng.range( 0.75f, 1.15f ) );
            vert( Vector3Add( c, p[(size_t)i] ), nn, withAlpha( k, 0 ), 0, 0, M_ROCK, rng.unit(), tan );
        }
        for ( size_t t = 0; t < ico.m_t.size(); t += 3 ) tri( first + ico.m_t[t], first + ico.m_t[t + 1],
                                                              first + ico.m_t[t + 2] );
    }

private:
    Terrain::Geometry                   &m_geo;
    std::function<bool( float, float )>  m_keep;
    float                                m_cs = 1.0f, m_sn = 0.0f;   ///< how boxes stand
    float                                m_ground = -1e9f;           ///< shadows fall onto this height
    Vector2                              m_shade = { 0, 0 };
    int                                  m_shadows = 0;
};

}   // namespace zenith::ground
