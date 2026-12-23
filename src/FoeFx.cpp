/**
 * @file FoeFx.cpp
 * @brief The picture of the enemies' traits: every one of them announces itself before it bites.
 * @author Rene Weller
 */
#include "FoeFx.h"

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

/** @return a colour with another opacity */
Color fade( Color c, float a ) { return { c.r, c.g, c.b, (unsigned char)clampf( a * 255.0f, 0.0f, 255.0f ) }; }

/** @return a beat between 0 and 1 */
float beat( float time, float speed, float phase = 0.0f ) { return 0.5f + 0.5f * std::sin( time * speed + phase ); }

/** @brief The brush with what every drawing below wants of it. */
struct Pen
{
    const FoeBrush &m_b;

    void boost( float v ) const { m_b.m_boost( v ); }
    void dot( int tex, Vector2 at, float size, Color c, float rot = 0.0f ) const { m_b.m_sprite( tex, at, size, c, rot, 0.0f, { 0, 1 } ); }
    void streak( Vector2 at, float size, Color c, float stretch, Vector2 dir ) const { m_b.m_sprite( m_b.m_streak, at, size, c, 0.0f, stretch, dir ); }
    void line( Vector2 a, Vector2 b, float width, Color c ) const { m_b.m_beam( a, b, width, c ); }

    /** @brief A ring of this radius (the sprite's ring lies at four fifths of its size). */
    void ring( Vector2 at, float r, Color c, float rot = 0.0f ) const { dot( m_b.m_ring, at, r * 2.5f, c, rot ); }

    /** @brief A wide circle as a line of one width (the ring sprite's would grow with it). */
    void circle( Vector2 at, float r, float width, Color c ) const
    {
        int   n = std::clamp( (int)( r * 0.3f ), 16, 44 );
        float over = 180.0f / n * 0.12f;   // the pieces overlap a little: no gaps
        for ( int k = 0; k < n; ++k )
        {
            float a = 360.0f * k / n - over, z = 360.0f * ( k + 1 ) / n + over;
            line( add( at, mul( dirOf( a ), r ) ), add( at, mul( dirOf( z ), r ) ), width, c );
        }
    }

    /** @brief A piece of a circle, drawn as short lines. */
    void arc( Vector2 at, float r, float from, float to, float width, Color c, int n ) const
    {
        for ( int k = 0; k < n; ++k )
        {
            float a = lerpf( from, to, k / (float)n ), z = lerpf( from, to, ( k + 1 ) / (float)n );
            line( add( at, mul( dirOf( a ), r ) ), add( at, mul( dirOf( z ), r ) ), width, c );
        }
    }

    /** @brief A line of marching dots. */
    void dots( Vector2 a, Vector2 b, float size, Color c, float time ) const
    {
        Vector2 d = sub( b, a );
        float   l = len( d );
        if ( l < 4.0f ) return;
        for ( float t = std::fmod( time * 160.0f, 26.0f ); t < l; t += 26.0f ) dot( m_b.m_soft, add( a, mul( d, t / l ) ), size, c );
    }
};

/** @return a point of an enemy's frame on the field (its nose +z) */
Vector2 onFoe( const Enemy &e, float z )
{
    return add( e.m_pos, mul( dirOf( e.m_face ), z * e.m_def->m_scale * ( e.m_ground ? GroundFactor : 1.0f ) ) );
}

/** @return an enemy's radius on the field */
float reach( const Enemy &e ) { return e.m_def->m_radius * e.m_def->m_scale * ( e.m_ground ? GroundFactor : 1.0f ); }

}   // namespace

FoeDress foeDress( const Enemy &e )
{
    FoeDress        o;
    const FoeState &s = e.m_fs;
    o.m_def = e.m_def;
    o.m_scale = e.m_def->m_scale;
    if ( s.m_asleep )
    {
        // Another's walls, or no model at all: the pickup it plays lies among the pickups.
        o.m_hide = s.m_guise == nullptr;
        if ( s.m_guise )
        {
            o.m_def = s.m_guise;
            o.m_scale = s.m_guise->m_scale;
        }
    }
    else if ( !e.m_def->m_foe.m_mimic.empty() && s.m_stage == 1 )
        o.m_scale *= 0.55f + 0.45f * clampf( 1.0f - s.m_timer / 0.45f, 0.0f, 1.0f );   // it unfolds
    o.m_down = s.m_sunk;
    if ( e.m_ground && s.m_sunk > 0.92f ) o.m_hide = true;
    return o;
}

void foeFxUnder( const World &w, float time, const FoeBrush &brush )
{
    Pen p{ brush };
    p.boost( 1.0f );
    const Color Dark = { 0, 0, 0, 255 };
    for ( const Strike &k : w.m_strikes )
    {
        if ( k.m_ground )
        {
            // The bomb's shadow on the ground, sharper as it comes down.
            float u = clampf( k.m_t / k.m_warn, 0.0f, 1.0f );
            p.dot( brush.m_soft, k.m_pos, k.m_r * lerpf( 4.0f, 1.8f, u ), fade( Dark, 0.25f + 0.5f * u ) );
            continue;
        }
        p.dot( brush.m_soft, k.m_pos, k.m_r * 3.4f, fade( Dark, 0.55f ) );
    }
    for ( const Sight &o : w.m_sights ) p.line( o.m_from, add( o.m_from, mul( dirOf( o.m_dir ), 1300.0f ) ), 12.0f, fade( Dark, 0.4f ) );
    for ( const Bond &b : w.m_bonds )
        if ( b.m_age >= 0.0f || b.m_cable ) p.line( b.m_a, b.m_b, b.m_cable ? 9.0f : 22.0f * ( 1.0f - b.m_age * 0.6f ), fade( Dark, 0.5f ) );
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || e.m_rise > 0 ) continue;
        const FoeTraits &f = e.m_def->m_foe;
        const FoeState  &s = e.m_fs;
        if ( f.m_jam > 0 ) p.dot( brush.m_soft, e.m_pos, f.m_jam * 3.0f, { 10, 8, 20, 130 } );
        if ( f.m_dome > 0 ) p.dot( brush.m_soft, e.m_pos, f.m_dome * 2.8f, { 4, 10, 18, 110 } );
        if ( f.m_lens > 0 ) p.dot( brush.m_soft, e.m_pos, f.m_lens * 1.5f, fade( Dark, 0.45f ) );
        if ( f.m_diveUp > 0 && s.m_sunk > 0.02f && e.m_ground )
        {
            // Under the ground or the water: a heap of dust or a swell of foam goes where it goes.
            bool  wet = w.m_land && w.m_land->depthAt( e.m_pos, w.m_scrollPos ) > 0.5f;
            Color c = wet ? Color{ 210, 235, 245, 150 } : Color{ 96, 80, 66, 170 };
            float r = reach( e );
            for ( int k = 0; k < 4; ++k )
            {
                float   u = std::fmod( time * 1.3f + k * 0.25f + e.m_id * 0.13f, 1.0f );
                Vector2 at = { e.m_pos.x + std::sin( k * 2.4f + e.m_id ) * r * 0.5f, e.m_pos.y + std::cos( k * 2.4f ) * r * 0.4f - u * 5.0f };
                p.dot( brush.m_smoke, at, r * ( 0.7f + 1.3f * u ), fade( c, ( wet ? 0.5f : 0.65f ) * ( 1.0f - u ) * std::min( 1.0f, s.m_sunk * 2.0f ) ), k * 90.0f + time * 20.0f );
            }
        }
        if ( f.m_burns )
            for ( int k = 0; k < 3; ++k )
            {
                float u = std::fmod( time * 0.8f + k / 3.0f, 1.0f );
                p.dot( brush.m_smoke, { e.m_pos.x + std::sin( k * 2.0f + time ) * 5.0f, e.m_pos.y - 26.0f * u }, 16.0f + 34.0f * u, { 26, 22, 22, (unsigned char)( 150 * ( 1.0f - u ) ) }, k * 120.0f + time * 30.0f );
            }
    }
}

void foeFx( const World &w, float time, const FoeBrush &brush )
{
    Pen p{ brush };
    // Marked places: a ring that stays, one that closes in, and when they meet it strikes.
    for ( const Strike &k : w.m_strikes )
    {
        float u = clampf( k.m_t / k.m_warn, 0.0f, 1.0f ), late = u > 0.72f ? beat( time, 45.0f ) : 0.4f;
        if ( k.m_ground )
        {
            p.boost( 1.6f );
            p.ring( k.m_pos, k.m_r * lerpf( 1.9f, 0.9f, u ), fade( k.m_color, 0.45f ), time * 90.0f );
            p.boost( 2.2f );
            p.dot( brush.m_soft, k.m_pos, lerpf( 24.0f, 9.0f, u ), k.m_color );
            p.dot( brush.m_core, k.m_pos, lerpf( 13.0f, 5.0f, u ), WHITE );
            continue;
        }
        p.boost( 1.5f );
        p.circle( k.m_pos, k.m_r, 5.0f, fade( k.m_color, 0.5f + 0.5f * late ) );
        p.circle( k.m_pos, k.m_r * lerpf( 2.3f, 1.0f, u ), 3.5f, fade( k.m_color, 0.3f + 0.6f * u ) );
        p.dot( brush.m_soft, k.m_pos, k.m_r * 2.0f, fade( k.m_color, 0.12f + 0.3f * u * late ) );
        for ( int q = 0; q < 4; ++q )
        {
            Vector2 d = dirOf( 90.0f * q + time * 40.0f );
            p.line( add( k.m_pos, mul( d, k.m_r * 0.45f ) ), add( k.m_pos, mul( d, k.m_r * 0.85f ) ), 3.0f, fade( k.m_color, 0.8f ) );
        }
        if ( k.m_owner > 0 )
            p.dots( k.m_from, k.m_pos, 9.0f, fade( k.m_color, 0.8f ), time );
        else
        {
            // The shell climbs towards the camera and comes down again.
            Vector2 at = add( k.m_from, mul( sub( k.m_pos, k.m_from ), u ) );
            float   up = std::sin( Pi * u );
            p.boost( 2.2f );
            p.dot( brush.m_soft, at, 16.0f + 20.0f * up, k.m_color );
            p.dot( brush.m_core, at, 8.0f + 10.0f * up, WHITE );
        }
    }
    // Sights: thin while they search, hot when they hold.
    for ( const Sight &o : w.m_sights )
    {
        float   k = o.m_lock;
        Vector2 d = dirOf( o.m_dir ), end = add( o.m_from, mul( d, 1300.0f ) );
        p.boost( 1.2f + 1.6f * k );
        p.line( o.m_from, end, 3.0f + 5.0f * k, fade( o.m_color, 0.55f + 0.45f * k ) );
        if ( k > 0.75f ) p.line( o.m_from, end, 3.0f, fade( WHITE, beat( time, 60.0f ) ) );
        p.dot( brush.m_soft, o.m_from, 18.0f + 26.0f * k, o.m_color );
        int pl = -1;
        for ( int i = 0; i < 2; ++i )
            if ( w.m_players[i].m_active && w.m_players[i].m_alive && ( pl < 0 || dist2( w.m_players[i].m_pos, o.m_from ) < dist2( w.m_players[pl].m_pos, o.m_from ) ) ) pl = i;
        if ( pl >= 0 && k > 0.05f )
        {
            p.boost( 1.8f );
            p.dot( brush.m_bracket, w.m_players[pl].m_pos, lerpf( 120.0f, 46.0f, k ), fade( o.m_color, 0.4f + 0.6f * k ), time * 60.0f );
        }
    }
    // Burning wakes cool from white to nothing; cables carry a lamp.
    for ( const Bond &b : w.m_bonds )
    {
        if ( b.m_age >= 0.0f )
        {
            float k = 1.0f - clampf( b.m_age, 0.0f, 1.0f );
            p.boost( 1.4f + 1.4f * k );
            p.line( b.m_a, b.m_b, 5.0f + 9.0f * k, fade( b.m_color, 0.25f + 0.75f * k ) );
            if ( k > 0.45f ) p.line( b.m_a, b.m_b, 3.0f * k, fade( WHITE, k ) );
        }
        else if ( b.m_cable )
        {
            Vector2 foot = add( b.m_a, mul( sub( b.m_b, b.m_a ), 1.0f / 0.72f ) );
            p.boost( 1.0f );
            p.line( b.m_b, foot, 2.0f, fade( b.m_color, 0.35f ) );
            p.boost( 1.7f );
            p.line( b.m_a, b.m_b, 3.5f, fade( b.m_color, 0.9f ) );
            for ( int k = 1; k < 4; ++k )
                p.dot( brush.m_soft, add( b.m_a, mul( sub( b.m_b, b.m_a ), k / 4.0f ) ), 12.0f, fade( { 255, 60, 50, 255 }, beat( time, 8.0f, k * 1.6f ) ) );
        }
    }
    for ( size_t i = 0; i < w.m_enemies.size(); ++i )
    {
        const Enemy &e = w.m_enemies[i];
        if ( e.m_dead || e.m_gone || e.m_rise > 0 || e.m_pos.y < -60.0f ) continue;
        const FoeTraits &f = e.m_def->m_foe;
        const FoeState  &s = e.m_fs;
        float            r = reach( e );
        Color            c = foeColor( *e.m_def );
        if ( s.m_fuseT > 0.0f )
        {
            // About to go off: how far it will reach, and faster and faster blinking.
            p.boost( 2.0f );
            float k = beat( time, 60.0f );
            p.dot( brush.m_soft, e.m_pos, r * 3.4f, fade( c, 0.4f + 0.6f * k ) );
            if ( f.m_blast > 0 ) p.circle( e.m_pos, f.m_blast, 4.0f, fade( c, 0.4f + 0.5f * k ) );
        }
        else if ( f.m_blast > 0 && !s.m_asleep && e.m_path.m_speed < 120.0f )
        {
            float k = std::fmod( time * 1.1f + e.m_id * 0.17f, 1.0f );
            p.boost( 1.6f );
            if ( k < 0.18f ) p.dot( brush.m_soft, e.m_pos, r * 1.8f, fade( c, 0.8f ) );
        }
        if ( f.m_fuse > 0 )
            // The chain it belongs to: a thin thread to the next one.
            for ( size_t j = i + 1; j < w.m_enemies.size(); ++j )
            {
                const Enemy &o = w.m_enemies[j];
                if ( o.m_dead || o.m_gone || o.m_def->m_foe.m_fuse <= 0 || dist2( o.m_pos, e.m_pos ) > f.m_fuseRange * f.m_fuseRange ) continue;
                p.boost( 1.2f );
                p.line( e.m_pos, o.m_pos, 2.5f, fade( c, o.m_fs.m_fuseT > 0.0f || s.m_fuseT > 0.0f ? 0.9f : 0.35f ) );
                break;
            }
        if ( s.m_family > 0 && s.m_lead > 0 && e.m_def->m_foe.m_moor.empty() )
        {
            // A worm's coupling, and its tail glowing: there it can be hurt.
            int li = w.byId( s.m_lead );
            p.boost( 1.2f );
            if ( li >= 0 ) p.line( e.m_pos, w.m_enemies[(size_t)li].m_pos, 5.0f, fade( c, 0.4f ) );
            int hi = w.byId( s.m_family );
            if ( s.m_tail && hi >= 0 && !w.m_enemies[(size_t)hi].m_def->m_foe.m_wormCut )
            {
                float k = beat( time, 9.0f );
                p.boost( 1.7f );
                p.dot( brush.m_soft, e.m_pos, r * ( 2.6f + 0.8f * k ), fade( c, 0.55f + 0.35f * k ) );
                p.ring( e.m_pos, r * 1.35f, fade( WHITE, 0.4f + 0.4f * k ) );
            }
        }
        if ( !f.m_bay.empty() && s.m_stage > 0 )
        {
            Vector2 at = onFoe( e, f.m_bayZ );
            if ( s.m_stage == 1 )
            {
                // The lamps round the gate.
                p.boost( 2.0f );
                for ( int k = 0; k < 6; ++k )
                    p.dot( brush.m_soft, add( at, mul( dirOf( 60.0f * k ), r * 0.6f ) ), 12.0f, fade( { 255, 190, 60, 255 }, beat( time, 24.0f, k * 1.05f ) ) );
            }
            else if ( s.m_stage == 2 )
            {
                p.boost( 1.8f );
                p.dot( brush.m_soft, at, r * 1.7f, fade( c, 0.75f + 0.2f * beat( time, 20.0f ) ) );
                p.dot( brush.m_core, at, r * 0.55f, fade( WHITE, 0.9f ) );
                p.ring( at, r * 0.75f, fade( WHITE, 0.55f ) );
            }
            else
            {
                p.boost( 1.8f );
                p.dot( brush.m_smoke, at, r * 0.9f, fade( { 255, 110, 30, 255 }, 0.35f + 0.35f * beat( time, 33.0f ) ), time * 200.0f );
                p.dot( brush.m_spark, at, r * 0.8f * beat( time, 17.0f ), { 255, 210, 140, 255 }, time * 500.0f );
            }
        }
        if ( f.m_mirror > 0 )
        {
            // The plate: a hard bright edge where shots come back.
            p.boost( 1.7f );
            p.arc( e.m_pos, r * 1.22f, e.m_face - f.m_mirror * 0.5f, e.m_face + f.m_mirror * 0.5f, 7.0f, c, 7 );
            p.boost( 2.4f );
            p.arc( e.m_pos, r * 1.22f, e.m_face - f.m_mirror * 0.46f, e.m_face + f.m_mirror * 0.46f, 2.6f, WHITE, 7 );
            float g = e.m_face - f.m_mirror * 0.4f + f.m_mirror * 0.8f * std::fmod( time * 0.7f + e.m_id * 0.3f, 1.0f );
            p.dot( brush.m_spark, add( e.m_pos, mul( dirOf( g ), r * 1.22f ) ), 26.0f, WHITE );
        }
        if ( f.m_dome > 0 )
        {
            p.boost( 1.4f );
            p.circle( e.m_pos, f.m_dome, 6.0f, fade( c, 0.8f ) );
            p.circle( e.m_pos, f.m_dome * 0.93f, 3.0f, fade( c, 0.3f ) );
            p.boost( 1.0f );
            p.dot( brush.m_soft, e.m_pos, f.m_dome * 2.3f, fade( c, 0.12f + 0.04f * beat( time, 3.0f ) ) );
            for ( int k = 0; k < 6; ++k )
                p.line( add( e.m_pos, mul( dirOf( 60.0f * k + time * 10.0f ), f.m_dome * 0.45f ) ), add( e.m_pos, mul( dirOf( 60.0f * k + time * 10.0f ), f.m_dome ) ), 3.0f, fade( c, 0.3f ) );
        }
        if ( f.m_lens > 0 )
        {
            // Light runs round it, the wrong way about.
            p.boost( 1.2f );
            for ( int k = 0; k < 3; ++k )
            {
                float u = std::fmod( time * 0.45f + k / 3.0f, 1.0f );
                p.circle( e.m_pos, f.m_lens * ( 0.25f + 0.6f * u ), 4.0f, fade( c, 0.6f * ( 1.0f - u ) ) );
            }
            for ( int k = 0; k < 6; ++k )
            {
                float   a = time * -120.0f + k * 60.0f;
                Vector2 at = add( e.m_pos, mul( dirOf( a ), f.m_lens * 0.55f ) );
                p.streak( at, 14.0f, fade( c, 0.8f ), 1.6f, dirOf( a + 90.0f ) );
            }
        }
        if ( f.m_jam > 0 )
        {
            // Static: an edge that will not hold still.
            p.boost( 1.2f );
            p.circle( e.m_pos, f.m_jam + 2.5f * std::sin( time * 47.0f ), 5.0f, fade( c, 0.75f ) );
            p.circle( e.m_pos, f.m_jam * ( 0.3f + 0.7f * std::fmod( time * 1.1f, 1.0f ) ), 3.0f, fade( c, 0.35f ) );
            for ( int k = 0; k < 10; ++k )
            {
                float h = std::fmod( std::fabs( std::sin( std::floor( time * 14.0f ) * 12.99f + k * 78.23f + e.m_id ) ) * 437.585f, 1.0f );
                float q = std::fmod( h * 57.3f, 1.0f );
                p.streak( add( e.m_pos, mul( dirOf( 360.0f * h ), f.m_jam * std::sqrt( q ) ) ), 9.0f, fade( c, 0.8f ), 2.0f, { 1, 0 } );
            }
        }
        if ( f.m_searchArc > 0 && !w.out( e ) )
        {
            // The light: pale while it looks, red when it has found somebody.
            float   k = s.m_cool > 0.0f ? 0.0f : s.m_spot;
            Color   l = mixColor( { 255, 236, 170, 255 }, { 255, 50, 40, 255 }, k );
            float   half = std::tan( f.m_searchArc * 0.5f * Deg );
            Vector2 d = dirOf( s.m_dir );
            p.boost( s.m_cool > 0.0f ? 0.25f : 0.8f + 0.7f * k );
            // Round lights, each as wide as the cone is there: together a soft one.
            for ( float t = f.m_searchRange * 0.1f; t < f.m_searchRange; t *= 1.22f ) p.dot( brush.m_soft, add( e.m_pos, mul( d, t ) ), t * half * 5.2f, fade( l, 0.085f ) );
            p.boost( 1.3f );
            for ( float side : { -0.5f, 0.5f } )
                p.line( e.m_pos, add( e.m_pos, mul( dirOf( s.m_dir + side * f.m_searchArc ), f.m_searchRange ) ), 2.5f, fade( l, 0.5f ) );
            p.dot( brush.m_soft, e.m_pos, 26.0f + 14.0f * k, l );
        }
        if ( f.m_diveUp > 0 && s.m_sunk > 0.02f )
        {
            // A ring where it comes up.
            float up = 1.0f - s.m_sunk;
            p.boost( 1.4f );
            if ( up > 0.02f && s.m_stage == 0 ) p.ring( e.m_pos, r * ( 1.0f + 1.4f * s.m_sunk ), fade( c, 0.8f * up + 0.2f ) );
            p.dot( brush.m_soft, e.m_pos, r * 1.3f, fade( c, 0.22f + 0.2f * beat( time, 9.0f, (float)e.m_id ) ) );
        }
        if ( f.m_latch > 0 )
        {
            p.boost( 2.0f );
            if ( s.m_host >= 0 )
            {
                float k = clampf( s.m_timer / f.m_latch, 0.0f, 1.0f );
                p.circle( e.m_pos, 14.0f + 44.0f * k, 4.0f, fade( c, 0.8f ) );
                p.dot( brush.m_soft, e.m_pos, 24.0f, fade( c, beat( time, 14.0f + 40.0f * ( 1.0f - k ) ) ) );
            }
            else if ( s.m_stage == 0 )
                p.dot( brush.m_soft, e.m_pos, 12.0f, fade( c, beat( time, 9.0f, (float)e.m_id ) ) );
        }
        if ( !s.m_loot.empty() )
        {
            // What it carries hangs under it and shines.
            p.boost( 1.0f );
            for ( size_t k = 0; k < s.m_loot.size(); ++k )
                p.dot( brush.m_coin, add( onFoe( e, r * 0.9f ), { ( k - ( s.m_loot.size() - 1 ) * 0.5f ) * 14.0f, 0.0f } ), 22.0f, { 255, 200, 70, 255 } );
            p.boost( 1.8f );
            p.dot( brush.m_spark, onFoe( e, r * 0.9f ), 30.0f * beat( time, 6.0f ), { 255, 240, 190, 255 } );
        }
        if ( f.m_gatherN > 0 && s.m_stage == 1 )
        {
            // One ship: the joints between its parts and a skin of light about them.
            p.boost( 1.5f );
            for ( const Enemy &o : w.m_enemies )
                if ( o.m_leader == e.m_id && !o.m_dead && !o.m_gone ) p.line( e.m_pos, o.m_pos, 7.0f, fade( c, 0.7f ) );
            p.dot( brush.m_hex, e.m_pos, f.m_gatherR * 3.4f, fade( c, 0.3f ), time * 30.0f );
        }
        if ( f.m_rally > 0 )
        {
            p.boost( 1.3f );
            p.ring( e.m_pos, r * ( 1.2f + 1.6f * std::fmod( time * 0.9f, 1.0f ) ), fade( { 255, 170, 60, 255 }, 0.6f * ( 1.0f - std::fmod( time * 0.9f, 1.0f ) ) ) );
        }
        if ( f.m_echo > 0 )
        {
            // It listens; every shot it has heard and still owes hangs about it.
            p.boost( 1.4f );
            p.ring( e.m_pos, r * 1.4f, fade( c, s.m_echo.empty() ? 0.3f : 0.9f ) );
            for ( size_t k = 0; k < s.m_echo.size() && k < 8; ++k )
                p.dot( brush.m_soft, add( e.m_pos, mul( dirOf( 45.0f * k + time * 90.0f ), r * 1.4f ) ), 11.0f, c );
        }
        if ( f.m_pass && e.m_leader > 0 )
        {
            int li = w.byId( e.m_leader );
            p.boost( 1.2f );
            if ( li >= 0 ) p.line( e.m_pos, w.m_enemies[(size_t)li].m_pos, 2.5f, fade( c, 0.4f ) );
        }
        if ( !f.m_mimic.empty() && s.m_stage == 1 )
        {
            float k = clampf( s.m_timer / 0.45f, 0.0f, 1.0f );
            p.boost( 2.0f );
            p.ring( e.m_pos, r * ( 1.0f + 1.8f * k ), fade( c, 0.9f ) );
        }
        else if ( s.m_asleep )
        {
            // The tell: now and then an eye opens a slit.
            float k = std::fmod( time * 0.55f + e.m_id * 0.37f, 1.0f );
            p.boost( 1.8f );
            if ( k < 0.2f ) p.streak( e.m_pos, 11.0f, fade( { 255, 40, 40, 255 }, std::sin( k / 0.2f * Pi ) ), 1.6f, { 1, 0 } );
        }
        if ( f.m_burns )
        {
            p.boost( 1.9f );
            for ( int k = 0; k < 5; ++k )
            {
                float   u = std::fmod( time * 1.5f + k * 0.2f + e.m_id * 0.1f, 1.0f );
                Vector2 at = { e.m_pos.x + std::sin( k * 2.7f + time * 2.0f ) * r * 0.55f, e.m_pos.y + std::cos( k * 2.7f ) * r * 0.35f - u * 16.0f };
                p.dot( brush.m_smoke, at, r * ( 1.0f - 0.6f * u ), fade( mixColor( { 255, 230, 150, 255 }, c, u ), 0.8f * ( 1.0f - u ) ), k * 70.0f + time * 160.0f );
            }
            p.dot( brush.m_soft, e.m_pos, r * 2.6f, fade( c, 0.35f + 0.1f * beat( time, 13.0f ) ) );
        }
        if ( f.m_panic > 0 && s.m_pace > 1.01f )
        {
            p.boost( 1.8f );
            p.dot( brush.m_soft, onFoe( e, -r * 0.8f ), 16.0f, fade( { 255, 120, 40, 255 }, beat( time, 22.0f ) ) );
        }
    }
    // Pilots in a jammer's field: their silenced guns spit sparks.
    for ( const Player &pl : w.m_players )
    {
        if ( !pl.m_active || !pl.m_alive || pl.m_jam == 0 ) continue;
        p.boost( 2.0f );
        if ( pl.m_jam & JAM_SIDE )
            for ( const Sidekick &k : pl.m_side )
                if ( k.m_def ) p.dot( brush.m_spark, k.m_pos, 26.0f * beat( time, 31.0f, k.m_side * 1.4f ), { 190, 150, 255, 255 }, time * 700.0f );
        if ( pl.m_jam & JAM_REAR ) p.dot( brush.m_spark, { pl.m_pos.x, pl.m_pos.y + 16.0f }, 26.0f * beat( time, 27.0f ), { 190, 150, 255, 255 }, time * 700.0f );
        if ( pl.m_jam & JAM_SHIELD ) p.dot( brush.m_hex, pl.m_pos, 64.0f, fade( { 190, 150, 255, 255 }, 0.5f * beat( time, 25.0f ) ), time * 90.0f );
    }
}

}   // namespace zenith
