/**
 * @file Sights.cpp
 * @brief What the landmarks do.
 * @author Rene Weller
 */
#include "Sights.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

/** @brief Where a landmark stands in the world, and how it is turned. */
struct Stand
{
    Vector3 m_at = { 0, 0, 0 };
    Matrix  m_pose = {};
};

Stand standOf( const World &w, const Terrain &land, const Enemy &e )
{
    Stand s;
    float x = FieldW * 0.5f + ( e.m_pos.x - FieldW * 0.5f ) / GroundFactor, z = FieldH * 0.5f + ( e.m_pos.y - FieldH * 0.5f ) / GroundFactor;
    s.m_at = { x, land.heightAt( x, z, w.m_scrollPos ), z };
    float k = e.m_def->m_scale;
    s.m_pose = MatrixMultiply( MatrixScale( k, k, k ), MatrixMultiply( MatrixRotateY( ( 180.0f - e.m_face ) * Deg ), MatrixTranslate( s.m_at.x, s.m_at.y, s.m_at.z ) ) );
    return s;
}

/** @brief The place an act names in the model. */
Vector3 spot( const Line &l, const char *x = "x", const char *y = "y", const char *z = "z" ) { return { l.num( x ), l.num( y ), l.num( z ) }; }

Color dim( Color c, float a ) { return { c.r, c.g, c.b, (unsigned char)clampf( a, 0.0f, 255.0f ) }; }

/** @brief A rocket's flight: seconds since it was lit (below 0: it stands). */
float launched( const World &w, const Enemy &e, const Line &l )
{
    float v = std::max( 20.0f, w.m_scroll * GroundFactor );
    return ( e.m_pos.y - l.num( "at", 0.3f ) * FieldH ) / v;
}

/** @brief Where the rocket is over its pad, and how it leans (degrees; 90: upright), after t seconds. */
void flight( float t, float &up, float &ahead, float &lean )
{
    float u = std::max( 0.0f, t - 0.7f );
    // Slowly off the pad, then over and away ahead of the pilots; it stays below the field.
    up = std::min( 7.0f * u * u, 118.0f - 52.0f * std::exp( -u * 0.4f ) );
    ahead = u < 1.6f ? 0.0f : 34.0f * ( u - 1.6f ) * ( u - 1.6f );
    lean = 90.0f - 80.0f * clampf( ( u - 1.3f ) / 3.2f, 0.0f, 1.0f );
}

}   // namespace

void Sights::update( const World &w, const Terrain &land, DeepFx &fx )
{
    float now = w.m_clock, dt = now - m_last;
    m_last = now;
    if ( dt <= 0.0f || dt > 1.0f || land.look().m_space ) return;
    Rng &r = fx.m_rng;
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || !e.m_ground || e.m_def->m_acts.empty() || e.m_pos.y < -260.0f ) continue;
        Stand s = standOf( w, land, e );
        int   k = 0;
        for ( const Line &l : e.m_def->m_acts )
        {
            std::string what = l.arg( 0 );
            float       size = l.num( "size", 12.0f ), gap = l.num( "every", 0.25f ), shift = 0.37f * (float)k++;
            bool        due = std::floor( ( now + shift ) / gap ) > std::floor( ( now - dt + shift ) / gap );
            if ( what == "steam" && due )
            {
                // In bursts when the line says so.
                float puls = l.num( "pulse", 0.0f );
                if ( puls > 0.0f && std::fmod( now + shift * 3.0f, puls ) > puls * 0.45f ) continue;
                Vector3 at = Vector3Transform( spot( l ), s.m_pose );
                float   rise = l.num( "rise", 12.0f );
                fx.steam( { at.x + r.range( -0.2f, 0.2f ) * size, at.y, at.z + r.range( -0.2f, 0.2f ) * size }, { r.range( -5, 5 ) + 4.0f, rise, r.range( -6, 3 ) }, size * r.range( 0.7f, 1.1f ),
                          size * r.range( 2.6f, 4.0f ), r.range( 2.0f, 3.4f ), dim( l.color( "color", { 190, 194, 200, 255 } ), l.num( "alpha", 0.45f ) * 255.0f ) );
            }
            else if ( what == "fire" && due )
            {
                Vector3 at = Vector3Transform( spot( l ), s.m_pose );
                fx.fire( { at.x + r.range( -0.25f, 0.25f ) * size, at.y, at.z + r.range( -0.25f, 0.25f ) * size }, { r.range( -4, 4 ), 9.0f, r.range( -4, 4 ) }, size * r.range( 0.6f, 0.9f ),
                         size * r.range( 2.0f, 3.2f ), r.range( 0.9f, 1.6f ), 0.0f, l.num( "hue", 0.0f ), l.num( "alpha", 0.7f ) );
            }
            else if ( what == "launch" )
            {
                float t = launched( w, e, l );
                if ( t < -2.4f || t > 9.0f || std::floor( now / 0.06f ) <= std::floor( ( now - dt ) / 0.06f ) ) continue;
                Vector3 pad = Vector3Transform( spot( l ), s.m_pose );
                float   up, ahead, lean;
                flight( t, up, ahead, lean );
                if ( t < 0.0f || up < 60.0f )
                    // The cloud that rolls out from the pad.
                    for ( int i = 0; i < ( t < 0.0f ? 1 : 3 ); ++i )
                    {
                        float a = r.range( 0, 6.28f ), v = t < 0.0f ? r.range( 6, 16 ) : r.range( 26, 74 );
                        fx.steam( { pad.x, pad.y + 5.0f, pad.z }, { std::cos( a ) * v, 5.0f, std::sin( a ) * v }, t < 0.0f ? 9.0f : 22.0f, t < 0.0f ? 30.0f : r.range( 70, 120 ), r.range( 1.8f, 3.2f ),
                                  { 170, 166, 160, 130 } );
                    }
                if ( t > 0.0f )
                {
                    Vector3 tail = { pad.x, pad.y + up, pad.z - ahead + 14.0f * std::cos( lean * Deg ) * 2.0f };
                    fx.fire( tail, { r.range( -6, 6 ), -10.0f, r.range( 8, 22 ) }, 12.0f, 30.0f, 0.55f, 0.0f, 0.0f, 0.8f );
                    fx.steam( tail, { r.range( -5, 5 ), -4.0f, r.range( 4, 12 ) }, 14.0f, r.range( 44, 64 ), r.range( 1.6f, 2.6f ), { 176, 172, 168, 110 } );
                }
            }
        }
    }
}

void Sights::draw( const World &w, const Terrain &land, Forge &forge, float time, const DrawFn &show, DeepFx &fx )
{
    if ( land.look().m_space ) return;
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || !e.m_ground || e.m_def->m_acts.empty() || e.m_pos.y < -320.0f ) continue;
        Stand s = standOf( w, land, e );
        int   k = 0;
        for ( const Line &l : e.m_def->m_acts )
        {
            std::string what = l.arg( 0 );
            float       size = l.num( "size", 12.0f ), rate = l.num( "rate", 0.5f ), shift = l.num( "phase", 0.31f * (float)k );
            Color       c = l.color( "color", { 255, 200, 120, 255 } );
            float       a = l.num( "alpha", 0.5f ) * 255.0f;
            ++k;
            Vector3 at = Vector3Transform( spot( l ), s.m_pose );
            float   beat = time * rate + shift;
            beat -= std::floor( beat );
            if ( what == "beacon" )
            {
                // A lamp that flashes, or breathes with a rate below 0.
                float on = rate < 0.0f ? 0.55f + 0.45f * std::sin( time * -rate * 2.0f * Pi + shift * 6.28f ) : beat < 0.14f ? 1.0f : 0.22f;
                fx.glow( { at.x, at.y + 3.0f, at.z }, size * ( 0.8f + 0.5f * on ), dim( c, a * on ) );
            }
            else if ( what == "beam" )
            {
                // A beam that goes round (one or several arms).
                int   arms = std::max( 1, l.integer( "arms", 1 ) );
                float reach = l.num( "len", 160.0f );
                for ( int i = 0; i < arms; ++i )
                {
                    float   q = ( time * rate + shift + (float)i / (float)arms ) * 2.0f * Pi;
                    Vector3 dir = { std::cos( q ), 0.0f, std::sin( q ) };
                    for ( int j = 0; j < 3; ++j )
                        fx.line( at, Vector3Add( at, Vector3Scale( dir, reach * ( 1.0f - 0.22f * (float)j ) ) ), size * ( 2.4f - 0.8f * (float)j ), dim( c, a * 0.4f ) );
                }
                fx.glow( { at.x, at.y + 3.0f, at.z }, size * 1.6f, dim( c, a ) );
            }
            else if ( what == "ring" )
            {
                // Rings running outwards (or inwards with a rate below 0).
                float u = beat, r0 = l.num( "from", 6.0f ), r1 = l.num( "len", 120.0f );
                fx.ring( { at.x, at.y + 2.0f, at.z }, lerpf( r0, r1, u ), dim( c, a * std::min( 1.0f, u * 6.0f ) * ( 1.0f - u ) ) );
            }
            else if ( what == "spark" )
            {
                // Welding: a hard flicker for a while, then nothing.
                float n = std::sin( time * 61.0f + shift * 90.0f ) * std::sin( time * 37.0f + shift * 40.0f );
                if ( std::sin( time * rate * 6.28f + shift * 20.0f ) > 0.1f && n > -0.2f ) fx.glow( { at.x, at.y + 3.0f, at.z }, size * ( 0.7f + 0.6f * n ), dim( c, a ) );
            }
            else if ( what == "arc" )
            {
                // A discharge between two points, a new way every moment.
                if ( beat > l.num( "share", 0.45f ) ) continue;
                Vector3 b = Vector3Transform( spot( l, "x2", "y2", "z2" ), s.m_pose ), from = at;
                Rng     r;
                r.seed( (uint32_t)( (int)( time * 18.0f ) * 977 + k * 131 ) );
                float wild = Vector3Distance( at, b ) * 0.09f;
                for ( int i = 1; i <= 7; ++i )
                {
                    Vector3 to = Vector3Lerp( at, b, (float)i / 7.0f );
                    if ( i < 7 ) to = Vector3Add( to, { r.range( -wild, wild ), 0.0f, r.range( -wild, wild ) } );
                    fx.line( from, to, size * 0.5f, dim( c, a ) );
                    from = to;
                }
                fx.glow( { b.x, b.y + 2.0f, b.z }, size * 1.8f, dim( c, a * 0.7f ) );
            }
            else if ( what == "run" )
            {
                // Lights that chase along a line or round a circle (len: the radius).
                int     n = std::max( 1, l.integer( "n", 6 ) );
                Vector3 b = spot( l, "x2", "y2", "z2" ), from = spot( l );
                for ( int i = 0; i < n; ++i )
                {
                    float u = (float)i / (float)n + beat / (float)( l.has( "len" ) ? 1 : n );
                    u -= std::floor( u );
                    Vector3 q = l.has( "len" ) ? Vector3{ from.x + std::cos( u * 2.0f * Pi ) * l.num( "len" ), from.y, from.z + std::sin( u * 2.0f * Pi ) * l.num( "len" ) } : Vector3Lerp( from, b, u );
                    q = Vector3Transform( q, s.m_pose );
                    fx.glow( { q.x, q.y + 3.0f, q.z }, size, dim( c, a ) );
                }
            }
            else if ( what == "launch" )
            {
                // The rocket: on its pad, then up and away ahead of the pilots.
                float t = launched( w, e, l ), up, ahead, lean;
                if ( t > 14.0f ) continue;
                flight( t, up, ahead, lean );
                float  q = l.num( "scale", 1.0f ), high = l.num( "high", 34.0f );   // half its length: it stands on its tail
                Matrix m = MatrixMultiply( MatrixScale( q, q, q ), MatrixMultiply( MatrixRotateX( lean * Deg ), MatrixTranslate( at.x, at.y + up + high * q * std::sin( lean * Deg ), at.z - ahead ) ) );
                show( forge.get( *w.m_cat, l.str( "model" ) ), m, s.m_at.y );
                if ( t > 0.0f )
                {
                    float flick = 0.85f + 0.15f * std::sin( time * 53.0f );
                    fx.glow( { at.x, at.y + up + 3.0f, at.z - ahead + high * q * std::cos( lean * Deg ) }, 70.0f * flick * std::min( 1.0f, t * 1.5f ), { 255, 170, 90, 120 } );
                }
            }
        }
    }
}

}   // namespace zenith
