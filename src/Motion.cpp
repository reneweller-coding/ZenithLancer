/**
 * @file Motion.cpp
 * @brief The field between two steps.
 * @author Rene Weller
 */
#include "Motion.h"

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

/** Farther than this in one step (field units) nothing flies: it was put there. The quickest shots make 25. */
constexpr float Leap = 60.0f;

/** @return an angle's way from a to b the short way round, at t */
float turned( float a, float b, float t ) { return b + wrapDeg( a - b ) * ( 1.0f - t ); }

/** @return a point on the way from a to b (exactly b at 1) */
Vector2 between( Vector2 a, Vector2 b, float t ) { return { b.x + ( a.x - b.x ) * ( 1.0f - t ), b.y + ( a.y - b.y ) * ( 1.0f - t ) }; }

/**
 * @brief Numbers the things of a list: new ones get the next number. The lists keep their order and only grow at the
 *        end, so the numbers rise along them; a piece of a burst shot, which copied its parent's, gets its own.
 */
template <typename T>
void number( std::vector<T> &list, uint32_t &last )
{
    uint32_t before = 0;
    for ( T &x : list )
    {
        if ( x.m_tag <= before ) x.m_tag = ++last;
        before = x.m_tag;
    }
}

/** @return the pose with the number, going on from place j of a list whose numbers rise (nullptr: it is not there) */
template <typename P, typename K>
const P *follow( const std::vector<P> &was, size_t &j, K key, K P::*number )
{
    while ( j < was.size() && was[j].*number < key ) ++j;
    return j < was.size() && was[j].*number == key ? &was[j] : nullptr;
}

}   // namespace

void Motion::reset()
{
    m_kept = false;
    m_stale = true;
}

void Motion::keep( World &w )
{
    number( w.m_bullets, m_tags );
    number( w.m_lasers, m_tags );
    number( w.m_pickups, m_tags );
    m_wasEnemy.clear();
    for ( const Enemy &e : w.m_enemies )
        m_wasEnemy.push_back( { e.m_id, e.m_path.m_hop, e.m_pos, e.m_face, e.m_head, e.m_bank, e.m_lift, e.m_rise } );
    m_wasShot.clear();
    for ( const Bullet &b : w.m_bullets ) m_wasShot.push_back( { b.m_tag, b.m_pos, b.m_age, 0.0f } );
    m_wasLaser.clear();
    for ( const Laser &l : w.m_lasers ) m_wasLaser.push_back( { l.m_tag, l.m_from, l.m_t, l.m_dir } );
    m_wasPickup.clear();
    for ( const Pickup &p : w.m_pickups ) m_wasPickup.push_back( { p.m_tag, p.m_pos, p.m_t, 0.0f } );
    for ( int i = 0; i < 2; ++i )
    {
        const Player &p = w.m_players[i];
        m_wasPilot[i] = { p.m_active && p.m_alive, p.m_pos, p.m_vel, p.m_bank, { p.m_side[0].m_def, p.m_side[1].m_def },
                          { p.m_side[0].m_pos, p.m_side[1].m_pos } };
    }
    m_wasScroll = w.m_scrollPos;
    m_wasBoss = w.m_bossShown;
    m_clock = w.m_clock;
    m_kept = m_stale = true;
}

void Motion::pair( const World &w )
{
    // One step ago, or the World was put elsewhere since (a checkpoint, a mission flown ahead) or stands still.
    const bool follows = m_kept && w.m_clock > m_clock && w.m_clock - m_clock < Dt * 1.5f;
    m_ride = follows ? w.m_scroll * GroundFactor * Dt : 0.0f;
    m_enemies.clear();
    size_t j = 0;
    for ( const Enemy &e : w.m_enemies )
    {
        EnemyWay way;
        way.m_a = way.m_b = { e.m_id, e.m_path.m_hop, e.m_pos, e.m_face, e.m_head, e.m_bank, e.m_lift, e.m_rise };
        if ( const EnemyPose *was = follows ? follow( m_wasEnemy, j, e.m_id, &EnemyPose::m_id ) : nullptr )
        {
            // A blinker's jump sets the place its path is measured from; its parts jump with it.
            way.m_jump = dist2( was->m_pos, e.m_pos ) > Leap * Leap ||
                         ( was->m_hop != e.m_path.m_hop && e.m_base.x == e.m_pos.x && e.m_base.y == e.m_pos.y ) ||
                         ( e.m_parent >= 0 && jumped( (size_t)e.m_parent ) );
            if ( !way.m_jump ) way.m_a = *was;
        }
        else if ( e.m_ground )
            way.m_a.m_pos.y -= m_ride;   // a ruin lies where its house stood, and the ground has come on since
        m_enemies.push_back( way );
    }
    m_shots.clear();
    j = 0;
    for ( const Bullet &b : w.m_bullets )
    {
        ThingWay way;
        way.m_a = way.m_b = { b.m_tag, b.m_pos, b.m_age, 0.0f };
        // The pieces of a burst shot still wear its number; they have not flown yet.
        const ThingPose *was = follows && b.m_tag && b.m_age > 0.0f ? follow( m_wasShot, j, b.m_tag, &ThingPose::m_tag ) : nullptr;
        if ( was && dist2( was->m_pos, b.m_pos ) < Leap * Leap )
            way.m_a = *was;
        else if ( !was && follows && b.m_spin == 0 && b.m_age > 0.0f && b.m_age <= Dt * 1.01f )
        {
            // Fired in this step, which has moved it already: it comes out of the muzzle.
            way.m_a.m_pos = sub( b.m_pos, mul( b.m_vel, b.m_age ) );
            way.m_a.m_t = 0.0f;
        }
        m_shots.push_back( way );
    }
    m_lasers.clear();
    j = 0;
    for ( const Laser &l : w.m_lasers )
    {
        ThingWay way;
        way.m_a = way.m_b = { l.m_tag, l.m_from, l.m_t, l.m_dir };
        const ThingPose *was = follows && l.m_tag ? follow( m_wasLaser, j, l.m_tag, &ThingPose::m_tag ) : nullptr;
        if ( was && dist2( was->m_pos, l.m_from ) < Leap * Leap ) way.m_a = *was;
        m_lasers.push_back( way );
    }
    m_pickups.clear();
    j = 0;
    for ( const Pickup &p : w.m_pickups )
    {
        ThingWay way;
        way.m_a = way.m_b = { p.m_tag, p.m_pos, p.m_t, 0.0f };
        const ThingPose *was = follows && p.m_tag ? follow( m_wasPickup, j, p.m_tag, &ThingPose::m_tag ) : nullptr;
        if ( was && dist2( was->m_pos, p.m_pos ) < Leap * Leap ) way.m_a = *was;
        m_pickups.push_back( way );
    }
    // A bond runs from enemy to enemy: its ends go with them.
    m_bonds.clear();
    for ( const Bond &b : w.m_bonds )
    {
        int a = -1, o = -1;
        for ( size_t i = 0; i < w.m_enemies.size(); ++i )
        {
            const Vector2 &p = w.m_enemies[i].m_pos;
            if ( p.x == b.m_a.x && p.y == b.m_a.y ) a = (int)i;
            if ( p.x == b.m_b.x && p.y == b.m_b.y ) o = (int)i;
        }
        m_bonds.push_back( { a, o } );
    }
    for ( int i = 0; i < 2; ++i )
    {
        const Player &p = w.m_players[i];
        m_pilotB[i] = { p.m_active && p.m_alive, p.m_pos, p.m_vel, p.m_bank, { p.m_side[0].m_def, p.m_side[1].m_def },
                        { p.m_side[0].m_pos, p.m_side[1].m_pos } };
        m_pilotA[i] = m_pilotB[i];
        if ( follows && m_wasPilot[i].m_flies && m_pilotB[i].m_flies && dist2( m_wasPilot[i].m_pos, p.m_pos ) < Leap * Leap )
        {
            m_pilotA[i] = m_wasPilot[i];
            for ( int s = 0; s < 2; ++s )
                if ( m_wasPilot[i].m_def[s] != m_pilotB[i].m_def[s] || dist2( m_wasPilot[i].m_side[s], m_pilotB[i].m_side[s] ) > Leap * Leap )
                    m_pilotA[i].m_side[s] = m_pilotB[i].m_side[s];
        }
        // A beam goes with what fires it: the ship or the sidekick whose middle is nearest to its muzzle.
        m_beams[i].clear();
        for ( const BeamShot &b : p.m_beams )
        {
            int   by = 0;
            float best = dist2( b.m_from, p.m_pos );
            for ( int s = 0; s < 2; ++s )
                if ( p.m_side[s].m_def && dist2( b.m_from, p.m_side[s].m_pos ) < best )
                {
                    best = dist2( b.m_from, p.m_side[s].m_pos );
                    by = s + 1;
                }
            m_beams[i].push_back( { by, b.m_from } );
        }
    }
    m_plans.clear();
    for ( const GroundPlan &p : w.m_plans ) m_plans.push_back( p.m_at.y );
    m_scrollA = m_scrollB = w.m_scrollPos;
    m_bossA = m_bossB = w.m_bossShown;
    if ( follows )
    {
        m_scrollA = m_wasScroll;
        m_bossA = m_wasBoss;
    }
}

const World &Motion::at( const World &w, float part )
{
    if ( m_stale || m_drawn.m_clock != w.m_clock )
    {
        m_drawn = w;
        pair( w );
        m_stale = false;
    }
    const float t = clampf( part, 0.0f, 1.0f );
    for ( size_t i = 0; i < m_enemies.size(); ++i )
    {
        const EnemyPose &a = m_enemies[i].m_a, &b = m_enemies[i].m_b;
        Enemy           &e = m_drawn.m_enemies[i];
        e.m_pos = between( a.m_pos, b.m_pos, t );
        e.m_face = turned( a.m_face, b.m_face, t );
        e.m_head = turned( a.m_head, b.m_head, t );
        e.m_bank = b.m_bank + ( a.m_bank - b.m_bank ) * ( 1.0f - t );
        e.m_lift = b.m_lift + ( a.m_lift - b.m_lift ) * ( 1.0f - t );
        e.m_rise = b.m_rise + ( a.m_rise - b.m_rise ) * ( 1.0f - t );
    }
    for ( size_t i = 0; i < m_shots.size(); ++i )
    {
        m_drawn.m_bullets[i].m_pos = between( m_shots[i].m_a.m_pos, m_shots[i].m_b.m_pos, t );
        m_drawn.m_bullets[i].m_age = lerpf( m_shots[i].m_a.m_t, m_shots[i].m_b.m_t, t );
    }
    for ( size_t i = 0; i < m_lasers.size(); ++i )
    {
        m_drawn.m_lasers[i].m_from = between( m_lasers[i].m_a.m_pos, m_lasers[i].m_b.m_pos, t );
        m_drawn.m_lasers[i].m_dir = turned( m_lasers[i].m_a.m_dir, m_lasers[i].m_b.m_dir, t );
        m_drawn.m_lasers[i].m_t = lerpf( m_lasers[i].m_a.m_t, m_lasers[i].m_b.m_t, t );
    }
    for ( size_t i = 0; i < m_pickups.size(); ++i )
    {
        m_drawn.m_pickups[i].m_pos = between( m_pickups[i].m_a.m_pos, m_pickups[i].m_b.m_pos, t );
        m_drawn.m_pickups[i].m_t = lerpf( m_pickups[i].m_a.m_t, m_pickups[i].m_b.m_t, t );
    }
    for ( size_t i = 0; i < m_bonds.size(); ++i )
    {
        if ( m_bonds[i].first >= 0 ) m_drawn.m_bonds[i].m_a = m_drawn.m_enemies[(size_t)m_bonds[i].first].m_pos;
        if ( m_bonds[i].second >= 0 ) m_drawn.m_bonds[i].m_b = m_drawn.m_enemies[(size_t)m_bonds[i].second].m_pos;
    }
    for ( int i = 0; i < 2; ++i )
    {
        const PilotPose &a = m_pilotA[i], &b = m_pilotB[i];
        Player          &p = m_drawn.m_players[i];
        p.m_pos = between( a.m_pos, b.m_pos, t );
        p.m_vel = between( a.m_vel, b.m_vel, t );
        p.m_bank = lerpf( a.m_bank, b.m_bank, t );
        for ( int s = 0; s < 2; ++s ) p.m_side[s].m_pos = between( a.m_side[s], b.m_side[s], t );
        for ( size_t n = 0; n < m_beams[i].size(); ++n )
        {
            int     by = m_beams[i][n].first;
            Vector2 now = by == 0 ? b.m_pos : b.m_side[by - 1], shown = by == 0 ? p.m_pos : p.m_side[by - 1].m_pos;
            p.m_beams[n].m_from = add( m_beams[i][n].second, sub( shown, now ) );
        }
    }
    m_drawn.m_scrollPos = m_scrollB + ( m_scrollA - m_scrollB ) * ( 1.0 - t );
    for ( size_t i = 0; i < m_plans.size(); ++i ) m_drawn.m_plans[i].m_at.y = m_plans[i] - m_ride * ( 1.0f - t );
    m_drawn.m_bossShown = m_bossB + ( m_bossA - m_bossB ) * ( 1.0f - t );
    return m_drawn;
}

}   // namespace zenith
