/**
 * @file Foes.cpp
 * @brief What sets the enemies apart (World's part, after Sim.cpp): their traits' rules, the paths that watch the pilot
 *        or the ground, bombs and shells on their way, and what the autopilot must know of all of it.
 * @author Rene Weller
 */
#include "Foes.h"

#include "Sim.h"

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

/** @brief The paths of this file (PathState::m_kind, beside Sim.cpp's). */
enum FoePathE : int
{
    P_ROAD = 100,   ///< along the road through the towns
    P_PLUNGE,       ///< stops, marks a place, comes down on it
    P_SHY,          ///< keeps out from under the pilot's guns
    P_FLOW,         ///< a swarm that parts before the shots
    P_STEAL,        ///< after the pickups, then away
    P_LATCH,        ///< after the pilot, to cling to the hull
    P_FOLLOW,       ///< a worm's segment, behind the one before it
    P_MOORED,       ///< a balloon on its cable
    P_JOIN          ///< a ship of a gathering
};

constexpr float TrailStep = 4.0f;   ///< units between two points a worm remembers of its way
constexpr float WakeTime = 0.45f;   ///< seconds a mimic takes to unfold
constexpr float StunTime = 1.1f;    ///< ... and lies stunned when a shot woke it

/** @return the pickup a mimic's word names (CREDITS for any other) */
PickE pickOf( const std::string &n )
{
    return n == "power"   ? PickE::POWER
         : n == "shield"  ? PickE::SHIELD
         : n == "armor"   ? PickE::ARMOR
         : n == "weapon"  ? PickE::WEAPON
         : n == "special" ? PickE::SPECIAL
         : n == "life"    ? PickE::LIFE
         : n == "cube"    ? PickE::CUBE
                          : PickE::CREDITS;
}

/** @return whether a mimic's word names a pickup (else a structure) */
bool isPick( const std::string &n )
{
    return n == "credits" || n == "power" || n == "shield" || n == "armor" || n == "weapon" || n == "special" || n == "life" || n == "cube";
}

/** @return the point a way back along a remembered path (the newest last), from where it is now */
Vector2 behind( const Enemy &e, float way )
{
    Vector2 at = e.m_pos;
    for ( size_t i = e.m_fs.m_path.size(); i-- > 0; )
    {
        Vector2 q = e.m_fs.m_path[i];
        float   d = std::sqrt( dist2( at, q ) );
        if ( d >= way ) return add( at, mul( sub( q, at ), way / std::max( 1e-3f, d ) ) );
        way -= d;
        at = q;
    }
    // It has not come so far yet: straight on, back the way it came (at first: up, above the field).
    Vector2 d = sub( at, e.m_pos );
    return add( at, mul( len( d ) > 1.0f ? norm( d ) : Vector2{ 0.0f, -1.0f }, way ) );
}

/** @return a target speed approached smoothly */
Vector2 steer( Vector2 v, Vector2 want, float rate, float dt ) { return add( v, mul( sub( want, v ), std::min( 1.0f, rate * dt ) ) ); }

}   // namespace

bool FoeTraits::read( const Line &l )
{
    const std::string &k = l.m_key;
    if ( k == "bay" )
    {
        m_bay = l.arg( 0 );
        m_bayN = (int)l.argNum( 1, 6 );
        m_bayGap = l.num( "gap", m_bayGap );
        m_bayEvery = l.num( "every", m_bayEvery );
        m_bayShell = l.num( "shell", m_bayShell );
        m_bayHold = l.num( "hold", m_bayHold );
        m_bayZ = l.num( "z", 0.0f );
    }
    else if ( k == "blast" )
    {
        m_blast = l.argNum( 0, 60.0f );
        m_blastDamage = l.argNum( 1, 15.0f );
        m_blastNear = l.num( "near", 0.0f );
        m_blastWarn = l.num( "warn", m_blastWarn );
    }
    else if ( k == "fuse" )
    {
        m_fuse = l.argNum( 0, 0.12f );
        m_fuseRange = l.argNum( 1, 90.0f );
    }
    else if ( k == "worm" )
    {
        m_worm = l.arg( 0 );
        m_wormN = (int)l.argNum( 1, 6 );
        m_wormGap = l.num( "gap", m_wormGap );
        m_wormCut = l.integer( "cut", 0 ) != 0;
    }
    else if ( k == "lay" )
    {
        m_lay = l.arg( 0 );
        m_layN = (int)l.argNum( 1, 8 );
        m_layStep = std::max( 8.0f, l.num( "step", m_layStep ) );
        m_laySkip = l.integer( "skip", 0 );
    }
    else if ( k == "moor" )
    {
        m_moor = l.arg( 0 );
        m_moorLen = l.argNum( 1, m_moorLen );
        m_moorDamage = l.num( "damage", m_moorDamage );
    }
    else if ( k == "gather" )
    {
        m_gather = l.arg( 0 );
        m_gatherN = (int)l.argNum( 1, 6 );
        m_gatherR = l.num( "r", m_gatherR );
        m_gatherHold = l.num( "hold", m_gatherHold );
        m_gatherLoose = l.num( "loose", m_gatherLoose );
    }
    else if ( k == "search" )
    {
        m_search = l.arg( 0 );
        m_searchN = (int)l.argNum( 1, 4 );
        m_searchArc = l.num( "arc", 34.0f );
        m_searchRange = l.num( "range", 420.0f );
        m_searchSpot = std::max( 0.1f, l.num( "spot", m_searchSpot ) );
        m_searchSweep = l.num( "sweep", m_searchSweep );
    }
    else if ( k == "mimic" )
    {
        m_mimic = l.arg( 0, "credits" );
        m_mimicNear = l.argNum( 1, 130.0f );
    }
    else if ( k == "mirror" )
    {
        m_mirror = l.argNum( 0, 90.0f );
        m_mirrorSpeed = l.num( "speed", m_mirrorSpeed );
    }
    else if ( k == "dome" ) m_dome = l.argNum( 0, 110.0f );
    else if ( k == "lens" )
    {
        m_lens = l.argNum( 0, 150.0f );
        m_lensTurn = l.argNum( 1, m_lensTurn );
    }
    else if ( k == "jam" )
    {
        m_jam = l.argNum( 0, 160.0f );
        m_jamWhat = 0;
        for ( size_t i = 1; i < l.m_args.size(); ++i )
            m_jamWhat |= l.m_args[i] == "rear" ? JAM_REAR : l.m_args[i] == "shield" ? JAM_SHIELD : JAM_SIDE;
        if ( m_jamWhat == 0 ) m_jamWhat = JAM_SIDE;
    }
    else if ( k == "rally" )
    {
        m_rally = l.argNum( 0, 1.6f );
        m_rallyRange = l.argNum( 1, 180.0f );
    }
    else if ( k == "echo" ) m_echo = l.argNum( 0, 0.9f );
    else if ( k == "trail" )
    {
        m_trail = l.argNum( 0, 1.5f );
        m_trailDamage = l.argNum( 1, 12.0f );
    }
    else if ( k == "dive" )
    {
        m_diveUp = l.argNum( 0, 2.6f );
        m_diveDown = std::max( 1.4f, l.argNum( 1, 2.2f ) );
        m_diveReach = l.num( "reach", m_diveReach );
    }
    else if ( k == "latch" )
    {
        m_latch = l.argNum( 0, 4.0f );
        m_latchSlow = l.num( "slow", m_latchSlow );
        m_latchShake = l.integer( "shake", m_latchShake );
    }
    else if ( k == "steal" ) m_steal = (int)l.argNum( 0, 2 );
    else if ( k == "panic" ) m_panic = l.argNum( 0, 1.8f );
    else if ( k == "pass" ) m_pass = l.argNum( 0, 1 ) != 0;
    else if ( k == "burns" ) m_burns = l.argNum( 0, 1 ) != 0;
    else if ( k == "tint" ) m_tint = parseColor( l.arg( 0 ), m_tint );
    else return false;
    return true;
}

std::vector<std::string> FoeTraits::names() const
{
    std::vector<std::string> out;
    for ( const std::string *n : { &m_bay, &m_worm, &m_lay, &m_moor, &m_gather, &m_search } )
        if ( !n->empty() ) out.push_back( *n );
    if ( !m_mimic.empty() && !isPick( m_mimic ) && m_mimic != "house" ) out.push_back( m_mimic );
    return out;
}

Color foeColor( const EnemyDef &d )
{
    if ( d.m_foe.m_tint.a > 0 ) return d.m_foe.m_tint;
    return d.m_fire.empty() ? Color{ 255, 160, 80, 255 } : d.m_fire[0].m_color;
}

int foePathKind( const std::string &name )
{
    static const char *names[] = { "road", "plunge", "shy", "flow", "steal", "latch" };
    for ( int i = 0; i < (int)( sizeof( names ) / sizeof( names[0] ) ); ++i )
        if ( name == names[i] ) return P_ROAD + i;
    return 0;
}

// ---------------------------------------------------------------------------------------------------- what they are

bool World::out( const Enemy &e ) const { return e.m_fs.m_sunk > 0.5f || e.m_fs.m_host >= 0 || phased( e ); }

bool World::quiet( const Enemy &e ) const
{
    const FoeState &s = e.m_fs;
    if ( out( e ) || s.m_asleep ) return true;
    if ( !e.m_def->m_foe.m_mimic.empty() && s.m_stage == 1 ) return true;       // unfolding
    if ( e.m_path.m_kind == P_PLUNGE && s.m_stage > 0 ) return true;           // it has something else in mind
    if ( e.m_path.m_kind == P_JOIN )
    {
        int li = byId( e.m_leader );
        if ( li >= 0 && m_enemies[(size_t)li].m_fs.m_stage == 1 ) return true;   // one ship now: the leader's guns speak
    }
    return false;
}

void World::makeExtra( Enemy &e )
{
    if ( e.m_extra ) return;
    e.m_extra = true;
    if ( e.m_def->m_swarm || e.m_def->m_scenery || ( e.m_def->m_kind == EnemyKindE::OBSTACLE && e.m_def->m_invulnerable ) ) return;
    --m_stats.m_spawned;
    ++m_stats.m_swarm;
}

int World::bring( const EnemyDef *d, Vector2 at, bool extra )
{
    int i = spawn( d, at, nullptr );
    if ( i < 0 ) return -1;
    Enemy &e = m_enemies[(size_t)i];
    if ( extra ) makeExtra( e );
    return i;
}

void World::launch( const EnemyDef *d, Vector2 at, float wait )
{
    Pending pd;
    pd.m_t = m_clock + wait;
    pd.m_def = d;
    pd.m_pos = at;
    pd.m_path = d->m_path;
    pd.m_path.m_kv["path"] = d->m_path.m_key;
    pd.m_extra = true;
    m_pending.push_back( pd );
}

void World::foeBullet( const EnemyDef *src, Vector2 at, float dir, float speed, float damage, int sprite, Color c )
{
    Bullet b;
    b.m_pos = b.m_origin = at;
    b.m_vel = mul( dirOf( dir ), speed * m_diff.m_speed );
    b.m_src = src;
    b.m_sprite = sprite;
    b.m_radius = sprite == 6 ? 5.0f : 6.0f;
    b.m_damage = damage;
    b.m_life = 6.0f;
    b.m_color = c;
    m_born.push_back( b );
}

void World::foeSpawned( int idx )
{
    // What an enemy brings along. (The list may move in memory with every spawn: only indices are kept.)
    const EnemyDef  *def = m_enemies[(size_t)idx].m_def;
    const FoeTraits &f = def->m_foe;
    int              id = m_enemies[(size_t)idx].m_id;
    Vector2          pos = m_enemies[(size_t)idx].m_pos;
    m_enemies[(size_t)idx].m_fs.m_timer = !f.m_bay.empty() ? f.m_bayEvery * 0.4f : f.m_gatherN > 0 ? 2.6f : 0.0f;
    if ( f.m_wormN > 0 )
        if ( const EnemyDef *sd = m_cat->enemy( f.m_worm ) )
        {
            int before = id, last = -1;
            for ( int k = 0; k < f.m_wormN; ++k )
            {
                int i = bring( sd, { pos.x, pos.y - f.m_wormGap * ( k + 1 ) }, false );
                if ( i < 0 ) break;
                Enemy &s = m_enemies[(size_t)i];
                s.m_path.m_kind = P_FOLLOW;
                s.m_fs.m_lead = before;
                s.m_fs.m_family = id;
                before = s.m_id;
                last = i;
            }
            if ( last >= 0 ) m_enemies[(size_t)last].m_fs.m_tail = true;
        }
    if ( !f.m_moor.empty() )
        if ( const EnemyDef *wd = m_cat->enemy( f.m_moor ) )
        {
            int i = bring( wd, { pos.x, std::min( pos.y, -30.0f ) }, false );
            if ( i >= 0 )
            {
                m_enemies[(size_t)i].m_fs.m_family = id;
                Enemy &e = m_enemies[(size_t)idx];
                e.m_path.m_kind = P_MOORED;
                e.m_fs.m_lead = m_enemies[(size_t)i].m_id;
                e.m_pos.y -= f.m_moorLen;
            }
        }
    if ( f.m_gatherN > 0 )
        if ( const EnemyDef *gd = m_cat->enemy( f.m_gather ) )
            for ( int k = 0; k < f.m_gatherN; ++k )
            {
                float a = 360.0f * k / f.m_gatherN;
                int   i = bring( gd, { pos.x + exact::cos( a * Deg ) * f.m_gatherR * 3.0f, pos.y + exact::sin( a * Deg ) * f.m_gatherR * 1.6f }, false );
                if ( i < 0 ) break;
                Enemy &s = m_enemies[(size_t)i];
                s.m_path.m_kind = P_JOIN;
                s.m_leader = s.m_fs.m_family = id;
                s.m_slot = a;
            }
    if ( !f.m_mimic.empty() )
    {
        FoeState &s = m_enemies[(size_t)idx].m_fs;
        if ( isPick( f.m_mimic ) )
        {
            // It lies among the pickups as one of them.
            s.m_asleep = true;
            Pickup pk;
            pk.m_kind = pickOf( f.m_mimic );
            pk.m_pos = pos;
            pk.m_value = 200;
            pk.m_fake = id;
            m_pickups.push_back( pk );
        }
        else if ( f.m_mimic == "house" )
        {
            // One of the houses that stand here, the one nearest to its size.
            float want = def->m_radius * def->m_scale, best = 1e9f;
            for ( const StructureSet &set : m_structSets )
                if ( !set.m_armed )
                    for ( const EnemyDef *h : set.m_defs )
                    {
                        float d = std::fabs( h->m_radius * h->m_scale - want ) + (float)m_rng.below( 6 );
                        if ( h->m_afloat || d >= best ) continue;
                        best = d;
                        s.m_guise = h;
                    }
            s.m_asleep = s.m_guise != nullptr;
        }
        else if ( const EnemyDef *h = m_cat->enemy( f.m_mimic ) )
        {
            s.m_guise = h;
            s.m_asleep = true;
        }
    }
}

// ---------------------------------------------------------------------------------------------------- how they move

bool World::foeStill( Enemy &e )
{
    // A mimic asleep (and while it unfolds) goes with the ground, or drifts down like the pickup it plays.
    FoeState &s = e.m_fs;
    bool      waking = !e.m_def->m_foe.m_mimic.empty() && s.m_stage == 1;
    if ( !s.m_asleep && !waking ) return false;
    e.m_pos.y += e.m_ground ? m_scroll * GroundFactor * Dt : 70.0f * Dt * m_slow;
    e.m_base = e.m_pos;
    e.m_vel = { 0.0f, 70.0f };
    return true;
}

void World::foePath( Enemy &e, float dt )
{
    PathState &ps = e.m_path;
    FoeState  &s = e.m_fs;
    int        pl = nearestPlayer( e.m_pos );
    Vector2    pilot = pl >= 0 ? m_players[pl].m_pos : Vector2{ FieldW * 0.5f, FieldH * 0.8f };
    switch ( ps.m_kind )
    {
    case P_ROAD:
    {
        // Along the road at its height; where the road goes over to another line it drives across first. (The ground
        // carries it along: moveEnemy.)
        float goal = e.m_pos.x, near = 1e9f;
        for ( const GroundPlan &p : m_plans )
        {
            if ( p.m_kind != PlanE::ROAD || std::fabs( p.m_turn - 90.0f ) > 1.0f || std::fabs( p.m_at.y - e.m_pos.y ) > p.m_half.x + 4.0f ) continue;
            float d = std::fabs( p.m_at.x - e.m_pos.x );
            // Two stretches overlap where the road turns: the one further along its way counts.
            float ahead = ps.m_dir == 0.0f ? p.m_at.y : -p.m_at.y;
            if ( near < 1e8f && ahead < near ) continue;
            near = ahead;
            goal = d < 420.0f ? p.m_at.x : e.m_pos.x;
        }
        float v = ps.m_speed * GroundFactor * dt, dx = goal - e.m_pos.x;
        float want = ps.m_dir;
        if ( e.m_pos.y < -20.0f && std::fabs( dx ) > 6.0f )
            e.m_pos.x = goal;   // still out of sight: onto the road at once
        else if ( std::fabs( dx ) > 3.0f )
        {
            e.m_pos.x += clampf( dx, -v * 1.6f, v * 1.6f );
            want = dx > 0 ? -90.0f : 90.0f;
        }
        else
            e.m_pos = add( e.m_pos, mul( dirOf( ps.m_dir ), v ) );
        e.m_face += clampf( wrapDeg( want - e.m_face ), -160.0f * dt, 160.0f * dt );
        break;
    }
    case P_PLUNGE:
    {
        if ( s.m_stage == 0 )
        {
            e.m_pos.y += std::max( 50.0f, std::min( 240.0f, ( ps.m_stop - e.m_pos.y ) * 3.0f ) ) * dt;
            if ( e.m_pos.y < ps.m_stop - 3.0f ) break;
            // It picks its place: there it will strike, wherever the pilot is by then.
            s.m_stage = 1;
            s.m_timer = ps.m_wait;
            s.m_mark = { clampf( pilot.x, 30.0f, FieldW - 30.0f ), clampf( pilot.y, ps.m_stop + 80.0f, FieldH - 30.0f ) };
            Strike k;
            k.m_pos = s.m_mark;
            k.m_from = e.m_pos;
            k.m_warn = ps.m_wait + std::sqrt( dist2( s.m_mark, e.m_pos ) ) / std::max( 50.0f, ps.m_speed );
            k.m_r = std::max( 20.0f, e.m_def->m_foe.m_blast );
            k.m_color = foeColor( *e.m_def );
            k.m_owner = e.m_id;
            k.m_src = e.m_def;
            m_strikes.push_back( k );
            emit( EvE::LASER, e.m_pos, 0, 0, "", k.m_color );
            break;
        }
        Vector2 d = sub( s.m_mark, e.m_pos );
        float   l = len( d );
        if ( s.m_stage == 1 )
        {
            // Trembling, its nose on the place.
            s.m_timer -= dt;
            e.m_pos.x += exact::sin( e.m_t * 70.0f ) * 0.5f;
            e.m_vel = mul( d, 25.0f / std::max( 1.0f, l ) );
            e.m_face += clampf( wrapDeg( angleOf( d ) - e.m_face ), -300.0f * dt, 300.0f * dt );
            if ( s.m_timer <= 0.0f ) s.m_stage = 2;
            break;
        }
        float v = ps.m_speed * dt;
        if ( l > v + 2.0f )
            e.m_pos = add( e.m_pos, mul( d, v / l ) );
        else
        {
            e.m_pos = s.m_mark;
            s.m_fuseT = 1e-4f;   // it goes off this step (moveFoes)
        }
        break;
    }
    case P_SHY:
    {
        // At its height it slips out from under the pilot's guns; in a corner it dashes to the other side.
        if ( e.m_t > ps.m_wait )
        {
            e.m_pos.y -= ps.m_speed * std::min( 1.0f, e.m_t - ps.m_wait ) * dt;
            break;
        }
        if ( e.m_pos.y < ps.m_stop ) e.m_pos.y += std::max( 40.0f, std::min( ps.m_speed, ( ps.m_stop - e.m_pos.y ) * 3.0f ) ) * dt;
        float dx = e.m_pos.x - pilot.x, want = 0.0f;
        if ( s.m_cool > 0.0f ) want = s.m_dir;
        else if ( std::fabs( dx ) < 170.0f )
        {
            want = dx >= 0 ? 1.0f : -1.0f;
            if ( ( want > 0 && e.m_pos.x > FieldW - 80.0f ) || ( want < 0 && e.m_pos.x < 80.0f ) )
            {
                s.m_dir = want = -want;
                s.m_cool = 420.0f / std::max( 60.0f, ps.m_speed * 1.5f );
            }
        }
        s.m_cool -= dt;
        s.m_run += ( want * ps.m_speed * ( s.m_cool > 0.0f ? 1.5f : 1.0f ) - s.m_run ) * std::min( 1.0f, 4.0f * dt );
        e.m_pos.x = clampf( e.m_pos.x + s.m_run * dt, 40.0f, FieldW - 40.0f );
        e.m_pos.y += exact::sin( e.m_t * 2.0f ) * 14.0f * dt;
        break;
    }
    case P_FLOW:
    {
        // Down the field together, apart where a shot comes up, together again behind it.
        if ( e.m_t < 0.02f + dt ) e.m_vel = { 0.0f, ps.m_speed };
        Vector2 want = { clampf( pilot.x - e.m_pos.x, -60.0f, 60.0f ) * 0.5f, ps.m_speed * 0.75f };
        Vector2 mid = { 0, 0 };
        int     n = 0;
        for ( const Enemy &o : m_enemies )
        {
            if ( o.m_def != e.m_def || o.m_id == e.m_id || o.m_dead || o.m_gone ) continue;
            float d2 = dist2( o.m_pos, e.m_pos );
            if ( d2 > 150.0f * 150.0f ) continue;
            mid = add( mid, o.m_pos );
            ++n;
            if ( d2 < 26.0f * 26.0f ) want = add( want, mul( sub( e.m_pos, o.m_pos ), 5.0f ) );
        }
        if ( n > 0 ) want = add( want, mul( sub( mul( mid, 1.0f / n ), e.m_pos ), 0.9f ) );
        for ( const Bullet &b : m_bullets )
        {
            if ( !b.m_player || b.m_dead ) continue;
            Vector2 rel = sub( e.m_pos, b.m_pos );
            float   sp = len( b.m_vel );
            if ( sp < 60.0f || rel.x * rel.x + rel.y * rel.y > 230.0f * 230.0f ) continue;
            Vector2 dir = mul( b.m_vel, 1.0f / sp );
            float   along = rel.x * dir.x + rel.y * dir.y, across = rel.x * -dir.y + rel.y * dir.x;
            if ( along < 0.0f || std::fabs( across ) > 38.0f ) continue;
            float push = ( across >= 0 ? 1.0f : -1.0f ) * ps.m_speed * 2.4f * ( 1.0f - std::fabs( across ) / 38.0f );
            want = add( want, mul( Vector2{ -dir.y, dir.x }, push ) );
        }
        if ( e.m_pos.x < 50.0f ) want.x += 120.0f;
        if ( e.m_pos.x > FieldW - 50.0f ) want.x -= 120.0f;
        float l = len( want ), top = ps.m_speed * 1.7f;
        if ( l > top ) want = mul( want, top / l );
        e.m_vel = steer( e.m_vel, want, 7.0f, dt );
        e.m_pos = add( e.m_pos, mul( e.m_vel, dt ) );
        break;
    }
    case P_STEAL:
    {
        Vector2 want = { 0, 0 };
        bool    full = (int)s.m_loot.size() >= std::max( 1, e.m_def->m_foe.m_steal );
        int     best = -1;
        float   bd = 1e12f;
        if ( !full )
            for ( size_t i = 0; i < m_pickups.size(); ++i )
            {
                // Never what the story or the workshop hangs on.
                const Pickup &p = m_pickups[i];
                if ( p.m_dead || p.m_fake > 0 || !p.m_item.empty() || p.m_kind == PickE::CUBE || p.m_kind == PickE::KEY || p.m_kind == PickE::PLAN ) continue;
                float d = dist2( p.m_pos, e.m_pos );
                if ( d >= bd || p.m_pos.y > FieldH - 40.0f || p.m_pos.y < 10.0f ) continue;
                bd = d;
                best = (int)i;
            }
        if ( best >= 0 )
        {
            Pickup &p = m_pickups[(size_t)best];
            want = mul( norm( sub( p.m_pos, e.m_pos ) ), ps.m_speed );
            if ( bd < 24.0f * 24.0f )
            {
                p.m_dead = true;
                s.m_loot.push_back( { (int)p.m_kind, p.m_value } );
                emit( EvE::SPARK, e.m_pos );
            }
        }
        else if ( !s.m_loot.empty() || e.m_t > ps.m_dur * 2.0f )
        {
            // Off with it: up and away from the pilot.
            want = mul( norm( Vector2{ e.m_pos.x < pilot.x ? -0.5f : 0.5f, -1.0f } ), ps.m_speed * ( s.m_loot.empty() ? 1.0f : 0.72f ) );
            if ( e.m_pos.x < 40.0f || e.m_pos.x > FieldW - 40.0f ) want.x = e.m_pos.x < 40.0f ? 30.0f : -30.0f;
        }
        else
            want = { exact::sin( e.m_t * 1.3f + e.m_id ) * ps.m_speed * 0.6f, ( 170.0f - e.m_pos.y ) * 2.0f };
        e.m_vel = steer( e.m_vel, want, 5.0f, dt );
        e.m_pos = add( e.m_pos, mul( e.m_vel, dt ) );
        break;
    }
    case P_LATCH:
    {
        if ( s.m_host >= 0 )
        {
            const Player &p = m_players[s.m_host];
            e.m_pos = add( p.m_pos, s.m_mark );
            e.m_face = angleOf( mul( s.m_mark, -1.0f ) );
            break;
        }
        if ( e.m_vel.x == 0 && e.m_vel.y == 0 ) e.m_vel = { 0.0f, ps.m_speed };
        if ( s.m_stage == 0 && pl >= 0 && e.m_t < ps.m_dur * 2.0f )
        {
            float have = angleOf( e.m_vel ), d = clampf( wrapDeg( angleOf( sub( pilot, e.m_pos ) ) - have ), -ps.m_turn * dt, ps.m_turn * dt );
            e.m_vel = mul( dirOf( have + d ), ps.m_speed );
            if ( dist2( pilot, e.m_pos ) < 30.0f * 30.0f && m_players[pl].m_invuln <= 0.0f && m_players[pl].m_barrier <= 0.0f )
            {
                s.m_host = pl;
                s.m_stage = 1;
                s.m_timer = e.m_def->m_foe.m_latch;
                s.m_count = 0;
                s.m_lastVx = 0.0f;
                s.m_mark = mul( norm( sub( e.m_pos, pilot ) ), 15.0f );
                emit( EvE::LASER, e.m_pos, 0, 0, "", foeColor( *e.m_def ) );
                break;
            }
        }
        e.m_pos = add( e.m_pos, mul( e.m_vel, dt ) );
        break;
    }
    case P_FOLLOW:
    {
        int li = byId( s.m_lead );
        if ( li >= 0 && m_enemies[(size_t)li].m_gone )
        {
            // The one ahead has left the field: on, the way it went.
            ps.m_kind = pathOf( "straight" );
            ps.m_dir = angleOf( e.m_vel );
            ps.m_speed = std::max( 60.0f, len( e.m_vel ) );
            s.m_lead = 0;
            break;
        }
        if ( li < 0 || m_enemies[(size_t)li].m_dead )
        {
            // Cut off: it is a head of its own now and goes for the pilot, what hangs on it follows.
            ps.m_kind = pathOf( "chase" );
            ps.m_turn = 65.0f;
            ps.m_dur = 1.8f;
            ps.m_speed = std::max( 130.0f, ps.m_speed );
            e.m_vel = mul( norm( e.m_vel ), ps.m_speed );
            e.m_t = 0.0f;
            s.m_lead = 0;
            break;
        }
        int hi = byId( s.m_family );
        e.m_pos = behind( m_enemies[(size_t)li], hi >= 0 ? m_enemies[(size_t)hi].m_def->m_foe.m_wormGap : 26.0f );
        if ( e.m_ground )
        {
            // A train on the ground: its track moves with the ground already (moveEnemy would add that once more).
            e.m_pos.y -= m_scroll * GroundFactor * Dt;
            Vector2 d = sub( m_enemies[(size_t)li].m_pos, e.m_pos );
            if ( len( d ) > 1.0f ) e.m_face += clampf( wrapDeg( angleOf( d ) - e.m_face ), -240.0f * dt, 240.0f * dt );
        }
        break;
    }
    case P_MOORED:
    {
        int wi = byId( s.m_lead );
        if ( wi < 0 || m_enemies[(size_t)wi].m_dead || m_enemies[(size_t)wi].m_gone )
        {
            // Its winch is gone: up and away with the wind.
            ps.m_kind = pathOf( "straight" );
            ps.m_dir = 180.0f + ( e.m_id % 2 ? 14.0f : -14.0f );
            ps.m_speed = 60.0f;
            ps.m_accel = 60.0f;
            s.m_lead = 0;
            break;
        }
        const Enemy &W = m_enemies[(size_t)wi];
        float        a = 180.0f + ps.m_amp * 0.4f * exact::sin( 2 * Pi * ps.m_freq * 0.4f * e.m_t + ps.m_phase + e.m_id );
        Vector2      goal = add( W.m_pos, mul( dirOf( a ), e.m_def->m_foe.m_moorLen ) );
        e.m_pos = add( e.m_pos, mul( sub( goal, e.m_pos ), std::min( 1.0f, dt * 6.0f ) ) );
        break;
    }
    case P_JOIN:
    {
        int li = byId( e.m_leader );
        if ( li < 0 || m_enemies[(size_t)li].m_dead || m_enemies[(size_t)li].m_gone )
        {
            ps.m_kind = pathOf( "chase" );
            ps.m_turn = 85.0f;
            ps.m_dur = 1.6f;
            ps.m_speed = std::max( ps.m_speed, 180.0f );
            e.m_vel = { 0.0f, ps.m_speed };
            e.m_t = 0.0f;
            e.m_leader = 0;
            break;
        }
        const Enemy &L = m_enemies[(size_t)li];
        bool         one = L.m_fs.m_stage == 1;
        float        R = L.m_def->m_foe.m_gatherR, r = one ? R : R * ( 2.6f + 0.8f * exact::sin( e.m_t * 1.9f + e.m_slot ) );
        s.m_dir += ( one ? 30.0f : 95.0f ) * dt;
        float   a = ( e.m_slot + s.m_dir ) * Deg;
        Vector2 goal = { L.m_pos.x + exact::cos( a ) * r, L.m_pos.y + exact::sin( a ) * r * ( one ? 1.0f : 0.7f ) };
        e.m_pos = add( e.m_pos, mul( sub( goal, e.m_pos ), std::min( 1.0f, dt * ( one ? 7.0f : 3.5f ) ) ) );
        if ( one ) e.m_face += clampf( wrapDeg( angleOf( sub( e.m_pos, L.m_pos ) ) - e.m_face ), -400.0f * dt, 400.0f * dt );
        break;
    }
    default: break;
    }
}

bool World::foePass( Enemy &e )
{
    // Its ship is down: the nearest other ship that has fewer than three guards gets it.
    int   best = -1;
    float bd = 620.0f * 620.0f;
    for ( size_t i = 0; i < m_enemies.size(); ++i )
    {
        const Enemy &o = m_enemies[i];
        if ( o.m_dead || o.m_gone || o.m_ground || o.m_parent >= 0 || !o.m_entered || o.m_id == e.m_id || o.m_def->m_foe.m_pass || o.m_leader > 0 ||
             o.m_def->m_swarm || o.m_def->m_kind == EnemyKindE::OBSTACLE || o.m_def->m_radius * o.m_def->m_scale < 13.0f || o.m_pos.y > FieldH * 0.65f )
            continue;
        int have = 0;
        for ( const Enemy &g : m_enemies ) have += !g.m_dead && !g.m_gone && g.m_leader == o.m_id ? 1 : 0;
        float d = dist2( o.m_pos, e.m_pos );
        if ( have >= 3 || d >= bd ) continue;
        bd = d;
        best = (int)i;
    }
    if ( best < 0 ) return false;
    e.m_leader = m_enemies[(size_t)best].m_id;
    emit( EvE::SPARK, e.m_pos );
    return true;
}

// ---------------------------------------------------------------------------------------------------- hits

bool World::foeHit( int idx, float &dmg, int owner, Vector2 at )
{
    Enemy           &e = m_enemies[(size_t)idx];
    const FoeTraits &f = e.m_def->m_foe;
    FoeState        &s = e.m_fs;
    // A mirror takes nothing from its front (what flew there was thrown back: foeReflect; a beam just splashes).
    if ( f.m_mirror > 0 )
    {
        Vector2 rel = sub( at, e.m_pos );
        if ( len( rel ) > 1.0f && std::fabs( wrapDeg( angleOf( rel ) - e.m_face ) ) < f.m_mirror * 0.5f ) return false;
    }
    // Under a dome only what was fired inside it counts.
    if ( m_domes > 0 && owner >= 0 && owner < 2 )
        for ( const Enemy &d : m_enemies )
        {
            float r = d.m_def->m_foe.m_dome;
            if ( r > 0 && !d.m_dead && !d.m_gone && dist2( d.m_pos, e.m_pos ) < r * r && dist2( d.m_pos, m_players[owner].m_pos ) > r * r ) return false;
        }
    if ( s.m_asleep )
    {
        // Caught asleep: it takes the hit twice and lies stunned for a moment.
        s.m_asleep = false;
        s.m_stage = 1;
        s.m_timer = StunTime;
        dmg *= 2.0f;
        emit( EvE::SPARK, e.m_pos );
    }
    if ( !f.m_bay.empty() )
    {
        if ( s.m_stage < 2 ) dmg *= f.m_bayShell;
        else if ( s.m_stage == 2 )
        {
            s.m_dealt += dmg;
            if ( s.m_dealt >= f.m_bayHold * e.m_hpMax )
            {
                // The bay goes up with what was in it.
                s.m_stage = 3;
                dmg += e.m_hpMax * 0.12f;
                emit( EvE::EXPLODE, worldPos( e, { 0.0f, f.m_bayZ } ), 1, 0, "", foeColor( *e.m_def ) );
            }
        }
    }
    // A worm: only the glowing tail can be hurt, unless it is one that comes apart anywhere.
    if ( f.m_wormN > 0 && !f.m_wormCut )
    {
        for ( const Enemy &o : m_enemies )
            if ( o.m_fs.m_family == e.m_id && !o.m_dead && !o.m_gone ) return false;
    }
    if ( e.m_path.m_kind == P_FOLLOW && !s.m_tail )
    {
        int hi = byId( s.m_family );
        if ( hi >= 0 && !m_enemies[(size_t)hi].m_def->m_foe.m_wormCut ) return false;
    }
    // Ships joined to one share what comes.
    if ( e.m_path.m_kind == P_JOIN || f.m_gatherN > 0 )
    {
        int li = f.m_gatherN > 0 ? idx : byId( e.m_leader );
        if ( li >= 0 && m_enemies[(size_t)li].m_fs.m_stage == 1 )
        {
            m_enemies[(size_t)li].m_fs.m_dealt += dmg;
            dmg *= 0.35f;
        }
    }
    if ( f.m_panic > 0 )
        for ( Enemy &o : m_enemies )
            if ( &o == &e || ( e.m_wave >= 0 && o.m_wave == e.m_wave ) )
                if ( o.m_def->m_foe.m_panic > 0 )
                {
                    o.m_fs.m_pace = o.m_def->m_foe.m_panic;
                    o.m_fs.m_timer = 5.0f;
                }
    return true;
}

bool World::foeReflect( Enemy &e, const Bullet &b, Vector2 at )
{
    const FoeTraits &f = e.m_def->m_foe;
    Vector2          rel = sub( at, e.m_pos );
    if ( len( rel ) < 1.0f || std::fabs( wrapDeg( angleOf( rel ) - e.m_face ) ) >= f.m_mirror * 0.5f ) return false;
    if ( e.m_fs.m_cool > 0.0f )
    {
        if ( m_rng.chance( 0.3f ) ) emit( EvE::SPARK, at );
        return true;
    }
    // Back as light comes off a plate that looks where the mirror looks.
    Vector2 n = dirOf( e.m_face ), v = b.m_vel;
    float   k = 2.0f * ( v.x * n.x + v.y * n.y );
    v = sub( v, mul( n, k ) );
    e.m_fs.m_cool = 0.16f / std::max( 0.5f, m_diff.m_fire );
    foeBullet( e.m_def, at, angleOf( v ), f.m_mirrorSpeed, 5.0f, 6, foeColor( *e.m_def ) );
    emit( EvE::SPARK, at );
    return true;
}

void World::foeKilled( int idx, int owner )
{
    const Enemy     &e = m_enemies[(size_t)idx];
    const FoeTraits &f = e.m_def->m_foe;
    const FoeState  &s = e.m_fs;
    if ( f.m_blast > 0 ) m_blasts.push_back( { e.m_pos, f.m_blast, f.m_blastDamage, owner, e.m_def } );
    if ( f.m_fuse > 0 )
        for ( Enemy &o : m_enemies )
            if ( !o.m_dead && !o.m_gone && o.m_def->m_foe.m_fuse > 0 && o.m_fs.m_fuseT <= 0.0f && dist2( o.m_pos, e.m_pos ) < f.m_fuseRange * f.m_fuseRange )
            {
                o.m_fs.m_fuseT = o.m_def->m_foe.m_fuse;
                o.m_fs.m_fuseBy = owner;
            }
    // What the thief took, and something on top for the trouble.
    for ( const auto &[kind, value] : s.m_loot ) dropAt( (PickE)kind, e.m_pos, value + value / 4, "" );
    if ( s.m_tail )
    {
        int li = byId( s.m_lead ), hi = byId( s.m_family );
        if ( li >= 0 && li != hi ) m_enemies[(size_t)li].m_fs.m_tail = true;
        if ( hi >= 0 )
        {
            // The shorter, the faster.
            Enemy &h = m_enemies[(size_t)hi];
            ++h.m_fs.m_count;
            h.m_fs.m_pace = 1.0f + 0.7f * h.m_fs.m_count / std::max( 1, h.m_def->m_foe.m_wormN );
        }
    }
}

// ---------------------------------------------------------------------------------------------------- their guns

float World::foePace( const FireDef &fd ) const
{
    // What a bomb leaves behind already fires faster on the harder difficulties: more of them as well would count twice.
    float pace = std::max( 0.1f, m_diff.m_fire );
    return fd.m_pattern == "bomb" ? std::min( 1.0f, pace ) : pace;
}

bool World::foeFire( int idx, const FireDef &fd, Vector2 at, int pilot )
{
    const Enemy &e = m_enemies[(size_t)idx];
    const Player &p = m_players[pilot];
    if ( fd.m_pattern == "mortar" )
    {
        // Shells onto the place where the pilot is now, and about it.
        for ( int j = 0; j < std::max( 1, fd.m_n ); ++j )
        {
            Strike k;
            k.m_pos = p.m_pos;
            if ( j > 0 ) k.m_pos = add( k.m_pos, { m_rng.range( -fd.m_spread, fd.m_spread ), m_rng.range( -fd.m_spread, fd.m_spread ) * 0.6f } );
            k.m_pos = { clampf( k.m_pos.x, 20.0f, FieldW - 20.0f ), clampf( k.m_pos.y, 60.0f, FieldH - 20.0f ) };
            k.m_from = at;
            k.m_warn = fd.m_warn + 0.14f * j;
            k.m_r = fd.m_size > 0 ? fd.m_size : 46.0f;
            k.m_damage = fd.m_damage > 0 ? fd.m_damage : 12.0f;
            k.m_n = fd.m_line.integer( "splinters", 0 );
            k.m_speed = fd.m_speed;
            k.m_color = fd.m_color;
            k.m_src = e.m_def;
            m_strikes.push_back( k );
        }
        return true;
    }
    if ( fd.m_pattern == "bomb" )
    {
        // Down onto the ground beneath it.
        const EnemyDef *d = m_cat->enemy( fd.m_spawn );
        if ( !d || e.m_ground ) return true;
        Strike k;
        k.m_pos = k.m_from = at;
        k.m_warn = fd.m_warn;
        k.m_ground = true;
        k.m_spawn = d;
        k.m_r = d->m_radius * d->m_scale;
        k.m_color = fd.m_color;
        k.m_src = e.m_def;
        m_strikes.push_back( k );
        return true;
    }
    if ( fd.m_pattern == "snipe" )
    {
        for ( const Sight &o : m_sights )
            if ( o.m_owner == e.m_id && !o.m_dead ) return true;
        Sight o;
        o.m_owner = e.m_id;
        o.m_from = at;
        o.m_dir = angleOf( sub( p.m_pos, at ) ) + ( p.m_pos.x > FieldW * 0.5f ? 24.0f : -24.0f );
        o.m_warn = std::max( 0.3f, fd.m_warn );
        o.m_turn = fd.m_turn > 0 ? fd.m_turn : 32.0f;
        o.m_width = fd.m_width;
        o.m_damage = fd.m_damage > 0 ? fd.m_damage : 40.0f;
        o.m_color = fd.m_color;
        m_sights.push_back( o );
        emit( EvE::LASER, at, 0, 0, "", fd.m_color );
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------------------------------- every step

void World::foeBurst( int idx )
{
    // It goes off by itself: nobody's kill, but the blast is the same.
    Enemy          &e = m_enemies[(size_t)idx];
    const EnemyDef &d = *e.m_def;
    e.m_gone = true;
    m_blasts.push_back( { e.m_pos, d.m_foe.m_blast, d.m_foe.m_blastDamage, -1, &d } );
    SimEvent ev;
    ev.m_type = EvE::EXPLODE;
    ev.m_pos = e.m_pos;
    ev.m_a = 1.0f;
    ev.m_ground = e.m_ground;
    ev.m_name = d.m_model;
    m_events.push_back( ev );
    if ( d.m_foe.m_fuse > 0 )
        for ( Enemy &o : m_enemies )
            if ( !o.m_dead && !o.m_gone && o.m_def->m_foe.m_fuse > 0 && o.m_fs.m_fuseT <= 0.0f && dist2( o.m_pos, e.m_pos ) < d.m_foe.m_fuseRange * d.m_foe.m_fuseRange )
                o.m_fs.m_fuseT = o.m_def->m_foe.m_fuse;
}

void World::foeStep( int idx )
{
    Enemy           &e = m_enemies[(size_t)idx];
    const EnemyDef  &d = *e.m_def;
    const FoeTraits &f = d.m_foe;
    FoeState        &s = e.m_fs;
    float            dt = Dt * m_slow;
    int              pl = nearestPlayer( e.m_pos );
    bool             onField = e.m_entered && e.m_pos.y > -10.0f && e.m_pos.y < FieldH - 60.0f;
    if ( s.m_cool > 0.0f && e.m_path.m_kind != P_SHY ) s.m_cool -= dt;
    // Where a worm has been (the next segment goes there).
    if ( f.m_wormN > 0 || s.m_family > 0 )
        if ( e.m_path.m_kind == P_FOLLOW || f.m_wormN > 0 || s.m_lead > 0 || !s.m_path.empty() )
        {
            if ( e.m_ground )
                for ( Vector2 &q : s.m_path ) q.y += m_scroll * GroundFactor * Dt;
            if ( s.m_path.empty() || dist2( s.m_path.back(), e.m_pos ) > TrailStep * TrailStep ) s.m_path.push_back( e.m_pos );
            if ( s.m_path.size() > 40 ) s.m_path.erase( s.m_path.begin() );
        }
    if ( f.m_panic > 0 && s.m_timer > 0.0f && ( s.m_timer -= dt ) <= 0.0f ) s.m_pace = 1.0f;
    if ( !f.m_mimic.empty() )
    {
        if ( s.m_asleep && pl >= 0 && onField && dist2( m_players[pl].m_pos, e.m_pos ) < f.m_mimicNear * f.m_mimicNear )
        {
            s.m_asleep = false;
            s.m_stage = 1;
            s.m_timer = WakeTime;
            emit( EvE::LASER, e.m_pos, 0, 0, "", foeColor( d ) );
        }
        else if ( s.m_stage == 1 && ( s.m_timer -= dt ) <= 0.0f )
        {
            // Awake: its own way from here.
            s.m_stage = 2;
            e.m_t = 0.0f;
            e.m_base = e.m_pos;
            e.m_vel = { 0.0f, 0.0f };
        }
    }
    if ( f.m_diveUp > 0 && !s.m_asleep )
    {
        float cyc = f.m_diveUp + f.m_diveDown, u = std::fmod( e.m_t + ( e.m_id % 5 ) * 0.25f, cyc );
        bool  down = u >= f.m_diveUp && u < cyc - 0.35f;
        if ( down && s.m_stage == 0 )
        {
            // Under: it makes for the pilot, as far as it gets.
            s.m_stage = 1;
            s.m_from = e.m_pos.x;
            float goal = pl >= 0 ? m_players[pl].m_pos.x : e.m_pos.x;
            s.m_to = clampf( s.m_from + clampf( goal - s.m_from, -f.m_diveReach, f.m_diveReach ), 40.0f, FieldW - 40.0f );
            s.m_count = 0;
        }
        else if ( !down )
            s.m_stage = 0;
        s.m_sunk = clampf( s.m_sunk + ( down ? 2.4f : -2.6f ) * dt, 0.0f, 1.0f );
        if ( down )
        {
            float way = std::max( 0.3f, f.m_diveDown - 1.3f ), v = ( s.m_to - s.m_from ) / way * dt;
            if ( u - f.m_diveUp > 0.3f && u - f.m_diveUp < 0.3f + way )
            {
                e.m_pos.x += v;
                e.m_base.x += v;
            }
        }
    }
    if ( f.m_blastNear > 0 && s.m_fuseT <= 0.0f && onField && pl >= 0 && !out( e ) && !s.m_asleep &&
         dist2( m_players[pl].m_pos, e.m_pos ) < f.m_blastNear * f.m_blastNear )
    {
        s.m_fuseT = f.m_blastWarn;
        emit( EvE::LASER, e.m_pos, 0, 0, "", foeColor( d ) );
    }
    if ( f.m_latch > 0 && s.m_host >= 0 )
    {
        Player &p = m_players[s.m_host];
        s.m_timer -= dt;
        if ( !p.m_active || !p.m_alive )
        {
            s.m_host = -1;
            s.m_stage = 2;
            e.m_vel = { 0.0f, 120.0f };
        }
        else
        {
            p.m_drag = std::min( p.m_drag, f.m_latchSlow );
            float vx = p.m_vel.x;
            if ( std::fabs( vx ) > 70.0f )
            {
                if ( s.m_lastVx * vx < 0.0f )
                {
                    ++s.m_count;
                    emit( EvE::SPARK, e.m_pos );
                }
                s.m_lastVx = vx;
            }
            if ( s.m_count >= f.m_latchShake )
            {
                // Shaken off: it tumbles away, spent.
                s.m_host = -1;
                s.m_stage = 2;
                e.m_hp = std::min( e.m_hp, 1.0f );
                e.m_vel = mul( norm( Vector2{ s.m_lastVx > 0 ? -1.0f : 1.0f, 0.4f } ), 260.0f );
            }
            else if ( s.m_timer <= 0.0f )
            {
                s.m_host = -1;
                s.m_fuseT = 1e-4f;
            }
        }
    }
    if ( f.m_searchArc > 0 && onField && !out( e ) && !s.m_asleep )
    {
        s.m_dir = f.m_searchSweep * exact::sin( e.m_t * 0.9f + e.m_id );
        bool seen = false;
        for ( const Player &p : m_players )
        {
            if ( !p.m_active || !p.m_alive || p.m_invuln > 0 ) continue;
            Vector2 rel = sub( p.m_pos, e.m_pos );
            seen = seen || ( len( rel ) < f.m_searchRange && std::fabs( wrapDeg( angleOf( rel ) - s.m_dir ) ) < f.m_searchArc * 0.5f );
        }
        if ( s.m_cool > 0.0f ) seen = false;
        s.m_spot = clampf( s.m_spot + ( seen ? 1.0f : -0.8f ) * dt / f.m_searchSpot, 0.0f, 1.0f );
        if ( s.m_spot >= 1.0f )
        {
            s.m_spot = 0.0f;
            s.m_cool = 7.0f;
            emit( EvE::LASER, e.m_pos, 0, 0, "", foeColor( d ) );
            if ( const EnemyDef *c = m_cat->enemy( f.m_search ) )
            {
                float x = m_rng.range( 120.0f, FieldW - 120.0f );
                for ( int k = 0; k < f.m_searchN; ++k ) launch( c, { x, -40.0f }, 0.5f + 0.28f * k );
            }
        }
    }
    if ( !f.m_bay.empty() && onField && s.m_stage < 3 )
    {
        // Harder difficulties make what comes out fire faster, not come out faster as well: that would count twice.
        s.m_timer -= dt * ( s.m_stage == 0 ? clampf( m_diff.m_fire, 0.5f, 1.0f ) : 1.0f );
        if ( s.m_stage == 2 )
        {
            const EnemyDef *b = m_cat->enemy( f.m_bay );
            float           since = f.m_bayN * f.m_bayGap + 0.9f - s.m_timer;
            while ( b && s.m_count < f.m_bayN && since >= f.m_bayGap * s.m_count )
            {
                launch( b, worldPos( e, { 0.0f, f.m_bayZ } ), 0.0f );
                ++s.m_count;
            }
        }
        if ( s.m_timer <= 0.0f )
        {
            // Shut, a warning with all lamps on, open while the stream comes out, shut again.
            s.m_stage = ( s.m_stage + 1 ) % 3;
            s.m_timer = s.m_stage == 0 ? f.m_bayEvery : s.m_stage == 1 ? 0.9f : f.m_bayN * f.m_bayGap + 0.9f;
            if ( s.m_stage == 1 ) emit( EvE::LASER, e.m_pos, 0, 0, "", foeColor( d ) );
            if ( s.m_stage == 2 )
            {
                s.m_count = 0;
                s.m_dealt = 0.0f;
            }
        }
    }
    if ( f.m_gatherN > 0 )
    {
        int left = 0;
        for ( const Enemy &o : m_enemies ) left += !o.m_dead && !o.m_gone && o.m_leader == e.m_id ? 1 : 0;
        if ( s.m_stage == 1 )
        {
            if ( left < 2 || s.m_dealt >= f.m_gatherHold * std::max( 0.4f, left / (float)f.m_gatherN ) )
            {
                s.m_stage = 0;
                s.m_timer = f.m_gatherLoose;
                emit( EvE::EXPLODE, e.m_pos, 1, 0, "", foeColor( d ) );
                emit( EvE::SHAKE, e.m_pos, 0.3f );
            }
        }
        else if ( left >= 2 && onField && ( s.m_timer -= dt ) <= 0.0f )
        {
            s.m_stage = 1;
            s.m_dealt = 0.0f;
            emit( EvE::LASER, e.m_pos, 0, 0, "", foeColor( d ) );
        }
    }
    if ( f.m_echo > 0 )
    {
        if ( onField && !out( e ) && s.m_cool <= 0.0f && s.m_echo.size() < 30 )
            for ( const Bullet &b : m_bullets )
                if ( b.m_player && b.m_age == 0.0f && b.m_spin == 0.0f && b.m_home <= 0.0f )
                {
                    s.m_echo.push_back( { m_clock + f.m_echo, angleOf( b.m_vel ) + 180.0f } );
                    s.m_cool = 0.22f / std::max( 0.5f, m_diff.m_fire );
                    break;
                }
        while ( !s.m_echo.empty() && s.m_echo.front().first <= m_clock )
        {
            if ( onField ) foeBullet( &d, worldPos( e, { 0.0f, d.m_radius * 0.6f } ), s.m_echo.front().second, 270.0f, 5.0f, 1, foeColor( d ) );
            s.m_echo.erase( s.m_echo.begin() );
        }
    }
    if ( f.m_trail > 0 )
    {
        // Its burning wake, piece by piece until it cools.
        if ( e.m_entered && ( s.m_path.empty() || dist2( s.m_path.back(), e.m_pos ) > 14.0f * 14.0f ) )
        {
            s.m_path.push_back( e.m_pos );
            s.m_when.push_back( e.m_t );
        }
        while ( !s.m_when.empty() && s.m_when.front() < e.m_t - f.m_trail )
        {
            s.m_when.erase( s.m_when.begin() );
            s.m_path.erase( s.m_path.begin() );
        }
        for ( size_t k = 1; k < s.m_path.size(); ++k )
        {
            Bond b;
            b.m_a = s.m_path[k - 1];
            b.m_b = s.m_path[k];
            b.m_damage = f.m_trailDamage;
            b.m_color = foeColor( d );
            b.m_src = &d;
            b.m_id = e.m_id;
            b.m_age = ( e.m_t - s.m_when[k - 1] ) / f.m_trail;
            m_bonds.push_back( b );
        }
    }
    if ( !f.m_moor.empty() && s.m_lead > 0 )
    {
        int wi = byId( s.m_lead );
        if ( wi >= 0 && e.m_entered && !m_enemies[(size_t)wi].m_dead )
        {
            // The cable: up here it cuts, further down it is out of the pilots' way.
            const Enemy &W = m_enemies[(size_t)wi];
            Bond         b;
            b.m_a = e.m_pos;
            b.m_b = add( e.m_pos, mul( sub( W.m_pos, e.m_pos ), 0.72f ) );
            b.m_va = e.m_vel;
            b.m_vb = W.m_vel;
            b.m_damage = f.m_moorDamage;
            b.m_color = foeColor( d );
            b.m_src = &d;
            b.m_id = e.m_id;
            b.m_cable = true;
            m_bonds.push_back( b );
        }
    }
    if ( f.m_jam > 0 && e.m_entered && !out( e ) )
        for ( Player &p : m_players )
            if ( p.m_active && dist2( p.m_pos, e.m_pos ) < f.m_jam * f.m_jam )
            {
                p.m_jam |= f.m_jamWhat;
                if ( f.m_jamWhat & JAM_SHIELD ) p.m_shieldWait = std::max( p.m_shieldWait, 0.25f );
            }
    if ( f.m_rally > 0 && e.m_entered && !out( e ) )
        for ( Enemy &o : m_enemies )
        {
            if ( &o == &e || o.m_dead || o.m_gone || o.m_def->m_fire.empty() || o.m_def->m_scenery || o.m_def->m_kind == EnemyKindE::BOSS ) continue;
            if ( dist2( o.m_pos, e.m_pos ) > f.m_rallyRange * f.m_rallyRange ) continue;
            o.m_fs.m_haste = std::max( o.m_fs.m_haste, f.m_rally );
            Bond b;
            b.m_tether = false;
            b.m_a = e.m_pos;
            b.m_b = o.m_pos;
            b.m_color = { 255, 170, 60, 255 };
            m_bonds.push_back( b );
        }
    if ( ( f.m_lens > 0 || f.m_dome > 0 ) && e.m_entered && !out( e ) )
        for ( Bullet &b : m_bullets )
        {
            if ( !b.m_player || b.m_dead || b.m_spin != 0.0f ) continue;
            float d2 = dist2( b.m_pos, e.m_pos );
            if ( f.m_dome > 0 && d2 < f.m_dome * f.m_dome && dist2( b.m_origin, e.m_pos ) > f.m_dome * f.m_dome )
            {
                // Fired from outside: it ends at the dome.
                b.m_dead = true;
                if ( m_rng.chance( 0.4f ) ) emit( EvE::SPARK, b.m_pos );
            }
            else if ( f.m_lens > 0 && d2 < f.m_lens * f.m_lens && b.m_home <= 0.0f )
            {
                // Round it, the more the nearer it comes; one fired dead at its middle goes past on its right.
                Vector2 rel = sub( e.m_pos, b.m_pos );
                float   side = b.m_vel.x * rel.y - b.m_vel.y * rel.x, k = 1.0f - std::sqrt( d2 ) / f.m_lens;
                if ( b.m_vel.x * rel.x + b.m_vel.y * rel.y <= 0.0f ) continue;
                b.m_vel = mul( dirOf( angleOf( b.m_vel ) + ( side > 0 ? -1.0f : 1.0f ) * f.m_lensTurn * k * dt ), len( b.m_vel ) );
            }
        }
    if ( !f.m_lay.empty() && onField && s.m_count < f.m_layN * ( f.m_laySkip > 0 ? 2 : 1 ) )
    {
        s.m_run += len( e.m_vel ) * dt;
        if ( s.m_run >= f.m_layStep )
        {
            s.m_run -= f.m_layStep;
            ++s.m_count;
            const EnemyDef *ld = m_cat->enemy( f.m_lay );
            if ( f.m_laySkip > 0 && s.m_count % f.m_laySkip == 0 )
                s.m_link = 0;   // a gap to slip through
            else if ( ld )
            {
                int     link = ld->m_tether > 0 ? s.m_link : 0;
                Vector2 at = add( e.m_pos, mul( dirOf( e.m_face + 180.0f ), d.m_radius * 0.8f ) );
                int     i = bring( ld, at, true );   // (the list may have moved: e, s and d are not used after this)
                if ( i >= 0 )
                {
                    m_enemies[(size_t)i].m_entered = true;
                    m_enemies[(size_t)i].m_tether = link;
                    m_enemies[(size_t)idx].m_fs.m_link = m_enemies[(size_t)i].m_id;
                }
                return;
            }
        }
    }
    if ( s.m_fuseT > 0.0f && ( s.m_fuseT -= dt ) <= 0.0f )
    {
        if ( s.m_fuseBy >= 0 ) killEnemy( idx, s.m_fuseBy );
        else foeBurst( idx );
    }
}

void World::moveFoes()
{
    float dt = Dt * m_slow;
    for ( Player &p : m_players )
    {
        p.m_jam = 0;
        p.m_drag = 1.0f;
    }
    m_domes = 0;
    for ( Enemy &e : m_enemies )
    {
        e.m_fs.m_haste = 1.0f;
        m_domes += e.m_def->m_foe.m_dome > 0 ? 1 : 0;
    }
    // What went off in the last step reaches out.
    std::vector<Blast> blasts;
    blasts.swap( m_blasts );
    for ( const Blast &b : blasts )
    {
        for ( int i = 0; i < 2; ++i )
            if ( m_players[i].m_active && dist2( m_players[i].m_pos, b.m_pos ) < ( b.m_r + 6.0f ) * ( b.m_r + 6.0f ) )
                hurtPlayer( i, b.m_damage, m_players[i].m_pos, b.m_src, "blast" );
        for ( size_t k = 0; k < m_enemies.size(); ++k )
        {
            const Enemy &o = m_enemies[k];
            if ( o.m_dead || o.m_gone || o.m_def->m_invulnerable || out( o ) || dist2( o.m_pos, b.m_pos ) > b.m_r * b.m_r ) continue;
            hitEnemy( (int)k, b.m_damage * 4.0f, b.m_by, o.m_pos );
        }
    }
    size_t n = m_enemies.size();   // what joins now has its first step at the next
    for ( size_t i = 0; i < n; ++i )
        if ( !m_enemies[i].m_dead && !m_enemies[i].m_gone && m_enemies[i].m_rise <= 0.0f ) foeStep( (int)i );
    // Shells, bombs, marked places.
    for ( Strike &k : m_strikes )
    {
        k.m_t += dt;
        if ( k.m_ground ) k.m_pos.y += m_scroll * GroundFactor * Dt;
        if ( k.m_owner > 0 )
        {
            int oi = byId( k.m_owner );
            if ( oi < 0 || m_enemies[(size_t)oi].m_dead || m_enemies[(size_t)oi].m_gone || k.m_t > k.m_warn + 1.0f ) k.m_dead = true;
            else k.m_from = m_enemies[(size_t)oi].m_pos;
            continue;
        }
        if ( k.m_t < k.m_warn ) continue;
        k.m_dead = true;
        SimEvent ev;
        ev.m_type = EvE::EXPLODE;
        ev.m_pos = k.m_pos;
        ev.m_a = 1.0f;
        ev.m_color = k.m_color;
        ev.m_ground = k.m_ground;
        m_events.push_back( ev );
        if ( k.m_ground )
        {
            int i = k.m_spawn ? bring( k.m_spawn, k.m_pos, true ) : -1;
            if ( i >= 0 ) m_enemies[(size_t)i].m_entered = true;
            continue;
        }
        for ( int i = 0; i < 2; ++i )
            if ( m_players[i].m_active && dist2( m_players[i].m_pos, k.m_pos ) < ( k.m_r + 4.0f ) * ( k.m_r + 4.0f ) )
                hurtPlayer( i, k.m_damage, m_players[i].m_pos, k.m_src, "shell" );
        for ( int j = 0; j < k.m_n; ++j ) foeBullet( k.m_src, k.m_pos, 360.0f * j / k.m_n + 15.0f, k.m_speed, 5.0f, 6, k.m_color );
    }
    m_strikes.erase( std::remove_if( m_strikes.begin(), m_strikes.end(), []( const Strike &k ) { return k.m_dead; } ), m_strikes.end() );
    // The snipers' sights.
    for ( Sight &o : m_sights )
    {
        int oi = byId( o.m_owner );
        o.m_t += dt;
        if ( oi < 0 || m_enemies[(size_t)oi].m_dead || m_enemies[(size_t)oi].m_gone || out( m_enemies[(size_t)oi] ) || o.m_t > o.m_warn * 3.5f )
        {
            o.m_dead = true;
            continue;
        }
        const Enemy &e = m_enemies[(size_t)oi];
        float        nose = 0.0f;
        for ( const FireDef &fd : e.m_def->m_fire )
            if ( fd.m_pattern == "snipe" ) nose = fd.m_z;
        o.m_from = worldPos( e, { 0.0f, nose } );
        int pl = nearestPlayer( o.m_from );
        if ( pl < 0 ) continue;
        // It holds the pilot only while the line can keep up: whoever crosses it fast enough breaks it.
        Vector2 rel = sub( m_players[pl].m_pos, o.m_from );
        float   off = wrapDeg( angleOf( rel ) - o.m_dir );
        o.m_dir += clampf( off, -o.m_turn * dt, o.m_turn * dt );
        bool on = std::fabs( wrapDeg( angleOf( rel ) - o.m_dir ) ) * Deg * len( rel ) < 15.0f;
        o.m_lock = clampf( o.m_lock + ( on ? 1.0f : -1.6f ) * dt / o.m_warn, 0.0f, 1.0f );
        if ( o.m_lock < 1.0f ) continue;
        Laser l;
        l.m_owner = oi;
        l.m_off = { 0.0f, nose };
        l.m_dir = o.m_dir;
        l.m_warn = 0.12f;
        l.m_dur = 0.22f;
        l.m_width = o.m_width;
        l.m_damage = o.m_damage;
        l.m_color = o.m_color;
        l.m_from = o.m_from;
        m_lasers.push_back( l );
        o.m_dead = true;
    }
    m_sights.erase( std::remove_if( m_sights.begin(), m_sights.end(), []( const Sight &o ) { return o.m_dead; } ), m_sights.end() );
    // The false pickups go where their mimics are, breathing a little: the tell.
    for ( Pickup &p : m_pickups )
        if ( p.m_fake > 0 )
        {
            int i = byId( p.m_fake );
            if ( i < 0 || !m_enemies[(size_t)i].m_fs.m_asleep || m_enemies[(size_t)i].m_dead || m_enemies[(size_t)i].m_gone )
            {
                p.m_dead = true;
                continue;
            }
            p.m_pos = m_enemies[(size_t)i].m_pos;
            p.m_vel = { 0, 0 };
            p.m_t = 0.12f + 0.045f * exact::sin( m_enemies[(size_t)i].m_t * 9.0f + m_clock * 9.0f );
        }
}

// ---------------------------------------------------------------------------------------------------- the autopilot's part

float foeWorth( const World &w, const Enemy &e )
{
    const FoeTraits &f = e.m_def->m_foe;
    const FoeState  &s = e.m_fs;
    constexpr float  Never = 1e9f;
    if ( w.out( e ) ) return Never;
    // A worm is its tail; the head and what lies between shed every hit.
    if ( s.m_family > 0 && s.m_lead > 0 && !s.m_tail )
    {
        int hi = w.byId( s.m_family );
        if ( hi >= 0 && !w.m_enemies[(size_t)hi].m_def->m_foe.m_wormCut ) return Never;
    }
    if ( f.m_wormN > 0 && !f.m_wormCut )
        for ( const Enemy &o : w.m_enemies )
            if ( o.m_fs.m_family == e.m_id && !o.m_dead && !o.m_gone ) return Never;
    float v = 0.0f;
    if ( !s.m_loot.empty() ) v -= 220.0f;
    if ( !f.m_bay.empty() ) v += s.m_stage == 2 ? -160.0f : s.m_stage == 3 ? 0.0f : 60.0f;
    if ( f.m_rally > 0 || f.m_jam > 0 || e.m_def->m_mend > 0 ) v -= 110.0f;
    if ( f.m_searchArc > 0 || f.m_dome > 0 ) v -= 60.0f;
    if ( f.m_mirror > 0 || f.m_echo > 0 ) v += 70.0f;
    if ( f.m_blast > 0 && dist2( e.m_pos, w.m_players[0].m_pos ) < f.m_blast * f.m_blast * 2.0f ) v += 200.0f;
    for ( const Sight &o : w.m_sights )
        if ( o.m_owner == e.m_id ) v -= 140.0f;
    return v;
}

void foeGoal( const World &w, const Enemy &e, const Player &p, Vector2 &goal )
{
    const FoeTraits &f = e.m_def->m_foe;
    float            r = e.m_def->m_radius * e.m_def->m_scale;
    if ( f.m_mirror > 0 || f.m_echo > 0 )
    {
        // Past the plate, or from beside where the echo comes down.
        float side = p.m_pos.x < e.m_pos.x ? -1.0f : 1.0f;
        if ( e.m_pos.x + side * r < 30.0f || e.m_pos.x + side * r > FieldW - 30.0f ) side = -side;
        goal.x = e.m_pos.x + side * ( r * 0.9f + 4.0f );
    }
    // Near a lens the shots have no way left to bend.
    if ( f.m_lens > 0 ) goal.y = clampf( e.m_pos.y + 130.0f, FieldH * 0.3f, FieldH * 0.8f );
    for ( const Enemy &o : w.m_enemies )
    {
        float d = o.m_def->m_foe.m_dome;
        if ( d <= 0 || o.m_dead || o.m_gone || !o.m_entered || dist2( o.m_pos, e.m_pos ) > d * d || o.m_pos.y > FieldH * 0.7f ) continue;
        goal.y = clampf( std::min( e.m_pos.y + d * 0.8f, o.m_pos.y + d * 0.8f ), FieldH * 0.2f, FieldH * 0.8f );
    }
}

float foeDanger( const World &w, Vector2 at, float t )
{
    float danger = 0.0f;
    for ( const Strike &k : w.m_strikes )
    {
        if ( k.m_ground ) continue;
        float left = k.m_warn - k.m_t - t, d2 = dist2( k.m_pos, at ), r = k.m_r + 18.0f;
        if ( d2 < r * r ) danger += left < 0.25f ? 25.0f : 5.0f;
    }
    for ( const Sight &o : w.m_sights )
    {
        Vector2 d = dirOf( o.m_dir ), rel = sub( at, o.m_from );
        if ( rel.x * d.x + rel.y * d.y < 0.0f ) continue;
        if ( std::fabs( rel.x * -d.y + rel.y * d.x ) < 34.0f ) danger += 1.0f + 14.0f * o.m_lock * o.m_lock;
    }
    for ( const Enemy &e : w.m_enemies )
    {
        const FoeTraits &f = e.m_def->m_foe;
        if ( ( f.m_blast <= 0 && f.m_searchArc <= 0 && f.m_jam <= 0 && f.m_latch <= 0 ) || e.m_dead || e.m_gone || w.out( e ) ) continue;
        Vector2 ep = add( e.m_pos, mul( e.m_vel, t ) );
        float   d2 = dist2( ep, at );
        if ( f.m_blast > 0 )
        {
            float r = ( e.m_fs.m_fuseT > 0.0f ? f.m_blast : std::max( f.m_blastNear, f.m_blast * 0.6f ) ) + 14.0f;
            if ( d2 < r * r ) danger += e.m_fs.m_fuseT > 0.0f ? 24.0f : 6.0f;
        }
        if ( f.m_latch > 0 && e.m_fs.m_stage == 0 && d2 < 70.0f * 70.0f ) danger += 8.0f;
        if ( f.m_jam > 0 && d2 < f.m_jam * f.m_jam ) danger += 0.4f;
        if ( f.m_searchArc > 0 && e.m_fs.m_cool <= 0.0f && d2 < f.m_searchRange * f.m_searchRange &&
             std::fabs( wrapDeg( angleOf( sub( at, e.m_pos ) ) - e.m_fs.m_dir ) ) < f.m_searchArc * 0.5f + 4.0f )
            danger += 0.6f + 3.0f * e.m_fs.m_spot;
    }
    return danger;
}

bool foeClings( const World &w, int pilot )
{
    for ( const Enemy &e : w.m_enemies )
        if ( e.m_fs.m_host == pilot && !e.m_dead && !e.m_gone ) return true;
    return false;
}

}   // namespace zenith
