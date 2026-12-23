/**
 * @file Settle.cpp
 * @brief What stands on the ground, planned block by block as the ground comes: streets with houses on both sides,
 *        yards, depots, colonies, harbours, convoys, and at the mission's middle its landmark (World's part; the
 *        Renderer draws the roads and yards of m_plans).
 * @author Rene Weller
 */
#include "Sim.h"

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

constexpr float RoadHalf = 12.0f;   ///< half a road's width (field units)

/** @brief A structure's radius on the field. */
float groundRadius( const EnemyDef *d ) { return d->m_radius * d->m_scale * GroundFactor; }

}   // namespace

void World::readStructures( const std::string &theme, bool beyond, SettleE &way )
{
    const Block *b = m_cat ? m_cat->theme( theme ) : nullptr;
    if ( !b ) return;
    // How this world builds: named in the theme, else by its ground.
    std::string settle, style;
    bool        space = false, sea = false;
    for ( const Line &l : b->m_lines )
    {
        if ( l.m_key == "settle" ) settle = l.arg( 0 );
        else if ( l.m_key == "style" ) style = l.arg( 0 );
        else if ( l.m_key == "space" ) space = l.argNum( 0, 1 ) > 0;
        else if ( l.m_key == "water" ) sea = l.argNum( 0, 0 ) > 0.05f && l.argNum( 2, 0 ) < 0.5f;
    }
    way = settle == "town"     ? SettleE::TOWN
          : settle == "colony" ? SettleE::COLONY
          : settle == "fleet"  ? SettleE::FLEET
          : settle == "loose"  ? SettleE::LOOSE
          : space              ? SettleE::LOOSE
          : style == "hive"    ? SettleE::COLONY
          : style == "corona"  ? SettleE::LOOSE
          : sea                ? SettleE::FLEET
                               : SettleE::TOWN;
    for ( const Line &l : b->m_lines )
        if ( l.m_key == "structures" )
        {
            StructureSet s;
            s.m_every = std::max( 10.0f, l.num( "every", 110.0f ) );
            s.m_group = std::max( 1, (int)l.num( "group", 3.0f ) );
            for ( const std::string &n : l.m_args )
                if ( const EnemyDef *d = m_cat->enemy( n ) ) s.m_defs.push_back( d );
            if ( s.m_defs.empty() ) continue;
            for ( const EnemyDef *d : s.m_defs ) s.m_armed = s.m_armed || !d->m_fire.empty();
            s.m_dist = s.m_every * 0.3f;
            s.m_beyond = beyond;
            m_structSets.push_back( s );
        }
}

void World::setStructures( const std::string &theme, bool fill )
{
    m_structSets.clear();
    m_plans.clear();
    m_shift = GroundShift();
    m_shiftWait.clear();
    m_landNext = nullptr;
    m_beyond = m_planBeyond = false;
    m_sight = m_sightNext = nullptr;
    m_site = m_siteNext = GroundSite();
    if ( fill ) planSights();
    if ( !m_cat || !m_cat->theme( theme ) ) return;
    readStructures( theme, false, m_settle );
    m_ground = theme;
    // A ground that comes later in the mission is another stretch of it (the App hands the Renderer the same number).
    m_groundSeed = ( m_level ? m_level->m_seed : 1u ) + ( fill ? 0u : 17u );
    // Its shape, as the renderer will draw it: houses stand on land, ships on water.
    auto land = std::make_shared<Terrain>();
    land->shape( *m_cat, theme, m_groundSeed, 640.0f );
    chooseSight( theme, *land, 0.0f, m_sight, m_site );
    m_land = land;
    // At a mission's start the ground the field shows is built up already, as the ground further on will be; guns only
    // in its upper part, away from the pilots.
    m_roadX = m_srng.range( 170.0f, FieldW - 170.0f );
    m_planTop = fill ? FieldH + 60.0f : -60.0f;
    planGround();
    if ( fill )
        for ( StructureSet &s : m_structSets )
            if ( s.m_armed )
                for ( float y = FieldH * 0.4f; y > -40.0f; y -= s.m_every * m_srng.range( 0.6f, 1.4f ) ) spawnGuns( s, y );
}

void World::shiftGround( const std::string &theme, GroundBorder::KindE kind )
{
    if ( !m_cat || !m_cat->theme( theme ) || !m_land ) return;
    if ( m_shift.m_on )
    {
        m_shiftWait.push_back( { theme, kind } );
        return;
    }
    if ( theme == m_ground ) return;
    GroundShift s;
    s.m_n = m_shift.m_n + 1;
    s.m_on = true;
    s.m_from = m_ground;
    s.m_fromSeed = m_groundSeed;
    s.m_to = theme;
    s.m_toSeed = GroundShift::seedOf( m_level ? m_level->m_seed : 1u, theme );
    auto land = std::make_shared<Terrain>(), next = std::make_shared<Terrain>();
    land->shape( *m_cat, s.m_from, s.m_fromSeed, 640.0f );
    next->shape( *m_cat, theme, s.m_toSeed, 640.0f );
    s.m_border.m_kind = kind != GroundBorder::KindE::NONE ? kind : Terrain::borderBetween( *land, *next );
    s.m_border.m_seed = s.m_toSeed;
    // Beyond the view, and beyond the blocks that stand already.
    float reach = s.m_border.reach() + BorderBlend, top = (float)m_scrollPos + ( FieldH * 0.5f - m_planTop ) / GroundFactor;
    s.m_border.m_g = std::max( (float)m_scrollPos + FieldH * 0.5f / GroundFactor + 60.0f + reach, top + s.m_border.reach() + 20.0f );
    // Each side's landmark: the old ground's stays in its place (one that would lie across the border goes), the new one's
    // is looked for beyond.
    if ( m_sight && m_site.m_g + m_site.m_r * 1.6f > s.m_border.m_g - reach )
    {
        m_sight = nullptr;
        m_site = GroundSite();
    }
    land->setSite( m_site );
    chooseSight( theme, *next, s.m_border.m_g + reach, m_sightNext, m_siteNext );
    land->setBorder( s.m_border, -1, next.get() );
    next->setBorder( s.m_border, 1, land.get() );
    m_land = land;
    m_landNext = next;
    m_shift = s;
    readStructures( theme, true, m_settleNext );
    m_roadNext = m_srng.range( 170.0f, FieldW - 170.0f );
    m_planBeyond = false;
}

void World::actFor( bool beyond )
{
    if ( beyond == m_beyond ) return;
    std::swap( m_settle, m_settleNext );
    std::swap( m_roadX, m_roadNext );
    m_beyond = beyond;
}

void World::moveBorder()
{
    if ( !m_shift.m_on || groundY( m_shift.m_border.m_g + m_shift.m_border.reach() + BorderBlend ) < FieldH + 60.0f ) return;
    // Gone: the new ground is the ground now.
    actFor( true );
    m_beyond = m_planBeyond = false;
    m_structSets.erase( std::remove_if( m_structSets.begin(), m_structSets.end(), []( const StructureSet &s ) { return !s.m_beyond; } ), m_structSets.end() );
    for ( StructureSet &s : m_structSets ) s.m_beyond = false;
    m_ground = m_shift.m_to;
    m_groundSeed = m_shift.m_toSeed;
    auto land = std::make_shared<Terrain>();
    land->shape( *m_cat, m_ground, m_groundSeed, 640.0f );
    m_sight = m_sightNext;
    m_site = m_siteNext;
    m_sightNext = nullptr;
    m_siteNext = GroundSite();
    land->setSite( m_site );
    m_land = land;
    m_landNext = nullptr;
    m_shift.m_on = false;
    if ( m_shiftWait.empty() ) return;
    auto next = m_shiftWait.front();
    m_shiftWait.erase( m_shiftWait.begin() );
    shiftGround( next.first, next.second );
}

void World::moveGround()
{
    moveBorder();
    float ride = m_scroll * GroundFactor * Dt;
    for ( GroundPlan &p : m_plans ) p.m_at.y += ride;
    m_plans.erase( std::remove_if( m_plans.begin(), m_plans.end(),
                                   []( const GroundPlan &p ) { return p.m_at.y - std::max( p.m_half.x * std::fabs( exact::sin( p.m_turn * Deg ) ), p.m_half.y ) > FieldH + 160.0f; } ),
                   m_plans.end() );
    m_planTop += ride;
    planGround();
    // Guns come in over the field's upper edge: those of the side that lies there.
    bool beyond = m_shift.m_on && groundY( m_shift.m_border.m_g ) > -60.0f;
    actFor( beyond );
    for ( StructureSet &s : m_structSets )
    {
        if ( !s.m_armed || s.m_beyond != beyond ) continue;
        s.m_dist -= ride;
        while ( s.m_dist <= 0.0f )
        {
            spawnGuns( s, -60.0f );
            s.m_dist += s.m_every * m_srng.range( 0.6f, 1.4f );
        }
    }
}

void World::planGround()
{
    bool any = m_sight || m_sightNext;
    for ( const StructureSet &s : m_structSets ) any = any || !s.m_armed;
    if ( !any ) return;
    while ( m_planTop > -60.0f ) planBlock();
}

int World::stand( const EnemyDef *d, Vector2 at, float face, bool offRoad, bool deck )
{
    float r = groundRadius( d );
    if ( at.x < r * 0.7f + 10.0f || at.x > FieldW - r * 0.7f - 10.0f ) return -1;
    if ( offRoad && m_settle == SettleE::TOWN && std::fabs( at.x - m_roadX ) < r * 0.85f + RoadHalf + 3.0f ) return -1;
    if ( m_shift.m_on )
    {
        // Nothing stands on the border.
        float x = FieldW * 0.5f + ( at.x - FieldW * 0.5f ) / GroundFactor, g = (float)m_scrollPos - ( at.y - FieldH * 0.5f ) / GroundFactor;
        if ( std::fabs( m_shift.m_border.distance( x, g ) ) < r / GroundFactor + ( m_shift.m_border.m_kind == GroundBorder::KindE::RIVER ? 26.0f : 16.0f ) ) return -1;
    }
    if ( m_land && ( d->m_afloat || !deck ) )
    {
        float depth = m_land->depthAt( at, m_scrollPos );
        if ( d->m_afloat ? depth < 2.0f : depth > 0.0f ) return -1;
    }
    // Between the bands of a ring and in an open deck one looks into space: nothing stands there.
    if ( m_land && !deck && m_land->openAt( at, r, m_scrollPos ) ) return -1;
    for ( const Enemy &e : m_enemies )
    {
        float rr = ( r + groundRadius( e.m_def ) ) * 0.92f;
        if ( e.m_dead || e.m_gone || !e.m_ground || std::fabs( e.m_pos.y - at.y ) > rr ) continue;
        if ( dist2( e.m_pos, at ) < rr * rr ) return -1;
    }
    int i = spawn( d, at, nullptr );
    if ( i >= 0 ) m_enemies[(size_t)i].m_face = m_enemies[(size_t)i].m_head = face;
    return i;
}

void World::spawnGuns( StructureSet &s, float y )
{
    // A battery: one to m_group of them side by side on a paved place of their own.
    int     n = 1 + (int)m_srng.below( s.m_group );
    Vector2 at = { m_srng.range( 60.0f, FieldW - 60.0f ), y - m_srng.range( 0.0f, 50.0f ) };
    int     put = 0;
    float   x = at.x, wide = 0.0f;
    for ( int tries = 0; put < n && tries < 3 * n + 3; ++tries )
    {
        const EnemyDef *d = s.m_defs[(size_t)m_srng.below( (int)s.m_defs.size() )];
        float           r = groundRadius( d );
        if ( stand( d, { x, at.y }, 90.0f * (float)m_srng.below( 4 ), true ) >= 0 )
        {
            if ( put == 0 ) at.x = x;
            wide = std::max( wide, std::fabs( x - at.x ) + r );
            ++put;
            x += r * 2.2f;
        }
        else
            x = m_srng.range( 60.0f, FieldW - 60.0f );
        if ( put == 0 ) at.x = x;
    }
    if ( put == 1 && m_settle == SettleE::TOWN )
    {
        GroundPlan p;
        p.m_kind = PlanE::PAD;
        p.m_at = at;
        p.m_half = { wide + 5.0f, wide + 5.0f };
        m_plans.push_back( p );
    }
}

void World::planSights()
{
    // The mission's own landmark stands on its first ground, every other ground has one of its own: none comes twice.
    m_sightOf.clear();
    if ( !m_level || !m_cat || m_level->m_landmark == "none" ) return;
    std::vector<const EnemyDef *> seen;
    auto                          pick = [&]( const std::string &theme, bool first ) {
        const Block *b = m_cat->theme( theme );
        if ( !b || m_sightOf.count( theme ) ) return;
        const EnemyDef *d = first && !m_level->m_landmark.empty() ? m_cat->enemy( m_level->m_landmark ) : nullptr;
        if ( !d )
        {
            uint32_t h = m_level->m_seed;
            for ( char c : theme ) h = ( h ^ (unsigned char)c ) * 16777619u;
            std::vector<const EnemyDef *> any;
            for ( const Line &l : b->m_lines )
                if ( l.m_key == "landmark" )
                    for ( const std::string &n : l.m_args )
                    {
                        const EnemyDef *e = m_cat->enemy( n );
                        if ( e && n != m_level->m_landmark && std::find( seen.begin(), seen.end(), e ) == seen.end() ) any.push_back( e );
                    }
            if ( !any.empty() ) d = any[( h >> 8 ) % any.size()];
        }
        if ( !d ) return;
        seen.push_back( d );
        // (An endless flight comes back to them after a while.)
        if ( seen.size() > 6 ) seen.erase( seen.begin() );
        m_sightOf[theme] = d;
    };
    pick( m_level->m_theme, true );
    for ( const LevelEvent &ev : m_level->m_events )
        if ( ev.m_type == "theme" || ev.m_type == "shift" ) pick( ev.m_p.arg( 0 ), false );
}

void World::chooseSight( const std::string &theme, Terrain &land, float border, const EnemyDef *&sight, GroundSite &site )
{
    sight = nullptr;
    site = GroundSite();
    auto it = m_sightOf.find( theme );
    if ( it == m_sightOf.end() || !m_level || land.look().m_space ) return;
    // The middle of the stretch flown over this ground, and how far the ground will have come by then (a boss that
    // holds the timeline lets it come sooner on it).
    float  until = std::max( m_time + 1.0f, m_level->m_length );
    for ( const LevelEvent &ev : m_level->m_events )
        if ( ( ev.m_type == "theme" || ev.m_type == "shift" ) && ev.m_t > m_time + 0.5f ) until = std::min( until, ev.m_t );
    float  at = ( m_time + until ) * 0.5f, t = m_time, v = m_scrollGoal;
    double g = m_scrollPos;
    for ( const LevelEvent &ev : m_level->m_events )
        if ( ev.m_type == "scroll" && ev.m_t > m_time && ev.m_t < at )
        {
            g += (double)( v * ( ev.m_t - t ) );
            t = ev.m_t;
            v = ev.m_p.argNum( 0, v );
        }
    g += (double)( v * ( at - t ) );
    float  r = it->second->m_radius * it->second->m_scale;
    double first = m_scrollPos + 1100.0;   // nearer it would stand in the first picture
    if ( border > 0.0f )
    {
        // A ground that comes under way begins at its border ahead, and lasts to the next one, which lies as far ahead then.
        g += ( (double)border - m_scrollPos ) * ( until < m_level->m_length ? 1.0 : 0.5 );
        first = (double)border + (double)r * 1.6;
    }
    if ( g < first ) return;   // too short a stretch
    site = land.findSite( (float)g, r, it->second->m_afloat );
    land.setSite( site );
    sight = it->second;
}

Vector2 World::sightAt( const GroundSite &site ) const
{
    return { FieldW * 0.5f + ( site.m_x - FieldW * 0.5f ) * GroundFactor, groundY( site.m_g ) };
}

void World::standSight( float bottom )
{
    const EnemyDef *&next = m_planBeyond ? m_sightNext : m_sight;
    const EnemyDef  *d = next;
    next = nullptr;
    Vector2     at = sightAt( m_planBeyond ? m_siteNext : m_site );
    float       r = groundRadius( d );
    std::string site = d->m_site;
    auto        plan = [&]( PlanE kind, Vector2 mid, Vector2 half, float turn = 0.0f ) {
        GroundPlan p;
        p.m_kind = kind;
        p.m_at = mid;
        p.m_half = half;
        p.m_turn = turn;
        m_plans.push_back( p );
    };
    if ( m_settle == SettleE::TOWN )
    {
        // The road passes beside it, on the side with more room, and a broad spur leads to it.
        float keep = r + RoadHalf + 16.0f, old = m_roadX;
        if ( std::fabs( old - at.x ) < keep )
        {
            float left = at.x - keep, right = at.x + keep;
            bool  toLeft = right > FieldW - 26.0f || ( left >= 26.0f && std::fabs( old - left ) <= std::fabs( old - right ) );
            m_roadX = clampf( toLeft ? left : right, 26.0f, FieldW - 26.0f );
            plan( PlanE::ROAD, { ( old + m_roadX ) * 0.5f, bottom }, { std::fabs( m_roadX - old ) * 0.5f + RoadHalf, RoadHalf } );
        }
        plan( PlanE::ROAD, { m_roadX, ( bottom + m_planTop ) * 0.5f }, { ( bottom - m_planTop ) * 0.5f + RoadHalf, RoadHalf }, 90.0f );
        if ( !d->m_afloat )
        {
            float edge = at.x + ( m_roadX > at.x ? r * 0.8f : -r * 0.8f );
            plan( PlanE::ROAD, { ( m_roadX + edge ) * 0.5f, at.y }, { std::fabs( m_roadX - edge ) * 0.5f, RoadHalf * 1.3f } );
            // Out into the country on its other side.
            float far = at.x < m_roadX ? -40.0f : FieldW + 40.0f, near = at.x + ( at.x < m_roadX ? -r * 0.8f : r * 0.8f );
            plan( PlanE::ROAD, { ( near + far ) * 0.5f, at.y }, { std::fabs( near - far ) * 0.5f, RoadHalf * 0.8f } );
        }
    }
    if ( site == "pad" ) plan( PlanE::PAD, at, { r + 9.0f, r + 9.0f } );
    else if ( site == "round" ) plan( PlanE::ROUND, at, { r + 12.0f, r + 12.0f } );
    else if ( site == "ring" )
        for ( int i = 0; i < 20; ++i )
        {
            // A road all round it.
            float   a = 18.0f * (float)i, q = r + RoadHalf + 2.0f;
            Vector2 dir = dirOf( a );
            plan( PlanE::ROAD, add( at, mul( dir, q ) ), { q * 0.165f, RoadHalf }, a );
        }
    int i = spawn( d, at, nullptr );
    if ( i < 0 ) return;
    Enemy &e = m_enemies[(size_t)i];
    e.m_face = e.m_head = site == "bare" ? m_srng.range( 0.0f, 360.0f ) : 90.0f * (float)m_srng.below( 4 );
}

void World::planBlock()
{
    // The next stretch of ground above the last one, with as many things on it as its length is due.
    float h = m_srng.range( 190.0f, 290.0f ), bottom = m_planTop;
    if ( m_shift.m_on && !m_planBeyond )
    {
        // The last block before a border ends there; the next one begins beyond it.
        float gap = bottom - groundY( m_shift.m_border.m_g - m_shift.m_border.reach() * 0.6f );
        if ( gap < 80.0f )
        {
            m_planBeyond = true;
            m_planTop = groundY( m_shift.m_border.m_g + m_shift.m_border.reach() * 0.6f );
            return;
        }
        h = std::min( h, gap );
    }
    actFor( m_planBeyond );
    const EnemyDef *&next = m_planBeyond ? m_sightNext : m_sight;
    bool             sight = false;
    if ( next )
    {
        // The landmark's block is as long as it needs; the one before it ends there.
        float at = sightAt( m_planBeyond ? m_siteNext : m_site ).y, r = groundRadius( next ) + 30.0f, gap = bottom - ( at + r );
        sight = gap < 110.0f;
        if ( sight ) h = bottom - ( at - r );
        else h = std::min( h, gap );
    }
    float mid = bottom - h * 0.5f;
    m_planTop = bottom - h;
    std::vector<const EnemyDef *> bigs, smalls;
    bool                          first = true;
    for ( StructureSet &s : m_structSets )
    {
        if ( s.m_armed || s.m_beyond != m_planBeyond ) continue;
        s.m_due += h * ( 1.0f + (float)s.m_group ) * 0.5f / s.m_every * m_srng.range( 0.75f, 1.25f );
        int n = (int)s.m_due;
        s.m_due -= (float)n;
        // Only a few kinds in one place: it reads as a refinery, a depot, a quarter instead of a jumble.
        const EnemyDef *kinds[4];
        for ( const EnemyDef *&k : kinds ) k = s.m_defs[(size_t)m_srng.below( (int)s.m_defs.size() )];
        for ( int i = 0; i < n; ++i ) ( first ? bigs : smalls ).push_back( kinds[m_srng.below( first ? 4 : 3 )] );
        first = false;
    }
    auto plan = [&]( PlanE kind, Vector2 at, Vector2 half, float turn = 0.0f ) {
        GroundPlan p;
        p.m_kind = kind;
        p.m_at = at;
        p.m_half = half;
        p.m_turn = turn;
        m_plans.push_back( p );
    };
    bool town = m_settle == SettleE::TOWN;
    int  kind = (int)m_srng.below( 100 );
    if ( sight )
    {
        standSight( bottom );
        kind = 90;   // round it open country: one here, one there
    }
    if ( town && !sight )
    {
        // The road through it all, now and then a turn to another line.
        float old = m_roadX;
        if ( m_srng.unit() < 0.3f )
        {
            m_roadX = clampf( old + m_srng.range( 120.0f, 300.0f ) * ( old > FieldW * 0.5f ? -1.0f : 1.0f ), 120.0f, FieldW - 120.0f );
            plan( PlanE::ROAD, { ( old + m_roadX ) * 0.5f, bottom }, { std::fabs( m_roadX - old ) * 0.5f + RoadHalf, RoadHalf } );
        }
        plan( PlanE::ROAD, { m_roadX, mid }, { h * 0.5f + RoadHalf, RoadHalf }, 90.0f );
    }
    std::vector<int> put;
    bool             onDeck = false;
    auto small = [&]( Vector2 at, float face ) {
        if ( smalls.empty() ) return false;
        if ( stand( smalls.back(), at, face, true, onDeck ) < 0 )
        {
            // Another kind may fit the next place (a boat finds no berth ashore).
            std::swap( smalls.back(), smalls[(size_t)m_srng.below( (int)smalls.size() )] );
            return false;
        }
        smalls.pop_back();
        return true;
    };
    // Small things stand by the big ones: at a wall, square to it.
    auto beside = [&]() {
        for ( size_t k = 0; k < put.size() * 3 && !smalls.empty() && !put.empty(); ++k )
        {
            const Enemy &e = m_enemies[(size_t)put[(size_t)m_srng.below( (int)put.size() )]];
            Vector2      at = e.m_pos;
            float        face = e.m_face, r = groundRadius( e.m_def ) + groundRadius( smalls.back() ) + m_srng.range( 1.0f, 6.0f );
            float        side = m_srng.range( -0.6f, 0.6f ) * r;
            switch ( m_srng.below( 4 ) )
            {
            case 0: at = { at.x + r, at.y + side }; break;
            case 1: at = { at.x - r, at.y + side }; break;
            case 2: at = { at.x + side, at.y + r }; break;
            default: at = { at.x + side, at.y - r }; break;
            }
            small( at, face );
        }
    };
    if ( town && kind < 36 )
    {
        // A street across, houses on both sides with their fronts to it, lamps and carts along the kerb.
        plan( PlanE::ROAD, { FieldW * 0.5f, mid }, { 900.0f, RoadHalf } );
        for ( const EnemyDef *d : bigs )
            for ( int t = 0; t < 7; ++t )
            {
                float r = groundRadius( d ), up = m_srng.below( 2 ) ? -1.0f : 1.0f;
                int   i = stand( d, { m_srng.range( 40.0f, FieldW - 40.0f ), mid + up * ( RoadHalf + 5.0f + r ) }, up > 0 ? 0.0f : 180.0f, true );
                if ( i < 0 ) continue;
                put.push_back( i );
                break;
            }
        for ( float x = m_srng.range( 24.0f, 60.0f ); x < FieldW - 20.0f && (float)smalls.size() > 0; x += m_srng.range( 60.0f, 130.0f ) )
            small( { x, mid + ( m_srng.below( 2 ) ? 1.0f : -1.0f ) * ( RoadHalf + 4.0f + groundRadius( smalls.back() ) * 0.7f ) }, 0.0f );
        beside();
    }
    else if ( town && kind < 82 )
    {
        // A paved yard beside the road: a compound round its middle, or a depot in rows.
        bool  depot = kind >= 62;
        float w = m_srng.range( 250.0f, 400.0f ), hh = h * 0.42f;
        float right = m_roadX + RoadHalf + 14.0f + w * 0.5f, left = m_roadX - RoadHalf - 14.0f - w * 0.5f;
        bool  onRight = m_roadX < FieldW * 0.5f;
        float cx = onRight ? std::min( right, FieldW + 10.0f - w * 0.5f ) : std::max( left, w * 0.5f - 10.0f );
        cx = onRight ? std::max( cx, m_roadX + RoadHalf + 6.0f + w * 0.5f ) : std::min( cx, m_roadX - RoadHalf - 6.0f - w * 0.5f );
        onDeck = true;
        plan( PlanE::PAD, { cx, mid }, { w * 0.5f, hh } );
        plan( PlanE::ROAD, { ( cx + m_roadX ) * 0.5f, mid }, { std::fabs( cx - m_roadX ) * 0.5f, RoadHalf * 0.8f } );
        if ( depot && !bigs.empty() )
        {
            // The same two kinds in rows.
            float r = 0.0f;
            for ( size_t i = 0; i < bigs.size(); ++i )
            {
                bigs[i] = bigs[i % std::min<size_t>( 2, bigs.size() )];
                r = std::max( r, groundRadius( bigs[i] ) );
            }
            float pitch = r * 2.0f + 8.0f, face = 90.0f * (float)m_srng.below( 2 );
            int   cols = std::max( 1, (int)( ( w - 16.0f ) / pitch ) ), rows = std::max( 1, (int)( ( hh * 2.0f - 12.0f ) / pitch ) );
            for ( size_t k = 0; k < bigs.size(); ++k )
            {
                int c = (int)k % cols, q = (int)k / cols;
                if ( q >= rows ) break;
                int n = std::min( cols, (int)bigs.size() - q * cols );
                int i = stand( bigs[k], { cx + ( c - ( n - 1 ) * 0.5f ) * pitch, mid + ( q - ( std::min( rows, ( (int)bigs.size() + cols - 1 ) / cols ) - 1 ) * 0.5f ) * pitch },
                               face, true, true );
                if ( i >= 0 ) put.push_back( i );
            }
        }
        else
        {
            // The largest in the middle, the others along the edges, their fronts inwards.
            std::stable_sort( bigs.begin(), bigs.end(), []( const EnemyDef *a, const EnemyDef *b2 ) { return groundRadius( a ) > groundRadius( b2 ); } );
            for ( size_t k = 0; k < bigs.size(); ++k )
                for ( int t = 0; t < 6; ++t )
                {
                    float   r = groundRadius( bigs[k] );
                    int     edge = (int)m_srng.below( 4 );
                    float   u = m_srng.range( -1.0f, 1.0f );
                    float   ix = w * 0.5f - r * 0.9f - 4.0f, iy = hh - r * 0.9f - 4.0f;
                    Vector2 at = k == 0 ? Vector2{ cx, mid } : edge < 2 ? Vector2{ cx + ( edge ? ix : -ix ), mid + u * iy } : Vector2{ cx + u * ix, mid + ( edge == 2 ? iy : -iy ) };
                    int     i = stand( bigs[k], at, k == 0 ? 0.0f : edge == 0 ? 270.0f : edge == 1 ? 90.0f : edge == 2 ? 180.0f : 0.0f, true, true );
                    if ( i < 0 ) continue;
                    put.push_back( i );
                    break;
                }
        }
        beside();
    }
    else if ( m_settle == SettleE::COLONY && kind < 72 )
    {
        // Grown, not built: rings round a middle, everything turned outwards.
        Vector2 c = { m_srng.range( 170.0f, FieldW - 170.0f ), mid };
        float   ring = m_srng.range( 62.0f, 100.0f ), a0 = m_srng.range( 0.0f, 360.0f );
        plan( PlanE::ROUND, c, { ring + 34.0f, ( ring + 34.0f ) * 0.85f }, a0 );
        for ( size_t k = 0; k < bigs.size(); ++k )
        {
            float   a = a0 + 360.0f * (float)k / (float)bigs.size() + m_srng.range( -9.0f, 9.0f );
            Vector2 dir = dirOf( a );
            int     i = stand( bigs[k], add( c, { dir.x * ring * 1.15f, dir.y * ring * 0.95f } ), a, false );
            if ( i >= 0 ) put.push_back( i );
        }
        for ( int t = 0; t < 40 && !smalls.empty(); ++t )
        {
            float a = m_srng.range( 0.0f, 360.0f ), q = m_srng.range( 0.0f, 1.0f );
            small( add( c, mul( dirOf( a ), ring * ( 0.1f + 1.9f * q * q ) ) ), a );
        }
    }
    else if ( m_settle == SettleE::FLEET )
    {
        std::vector<const EnemyDef *> ships, houses;
        for ( const EnemyDef *d : bigs ) ( d->m_afloat ? ships : houses ).push_back( d );
        // Ashore: a village round a place on dry land, square to it.
        Vector2 c = { 0, 0 };
        bool    shore = false;
        for ( int t = 0; t < 14 && !shore && !houses.empty(); ++t )
        {
            c = { m_srng.range( 70.0f, FieldW - 70.0f ), m_srng.range( m_planTop + 50.0f, bottom - 50.0f ) };
            shore = m_land->depthAt( c, m_scrollPos ) < -1.0f;
        }
        if ( shore )
            for ( const EnemyDef *d : houses )
                for ( int t = 0; t < 10; ++t )
                {
                    // Each draw a statement of its own: C++ leaves the order of a call's arguments to the compiler.
                    Vector2 off = { m_srng.range( -130.0f, 130.0f ), m_srng.range( -90.0f, 90.0f ) };
                    float   face = 90.0f * (float)m_srng.below( 4 );
                    int     i = stand( d, add( c, off ), face, false );
                    if ( i < 0 ) continue;
                    put.push_back( i );
                    break;
                }
        // At sea: a line of ships on one course, ships at a jetty built out from the coast, or one here, one there.
        float coast = -1.0f, out = 0.0f, run = 0.0f;
        if ( kind < 45 && !ships.empty() )
            for ( float x = 6.0f; x < FieldW; x += 12.0f )
            {
                // The longest stretch of water from a coast (or from the field's edge) along the block's middle.
                bool wet = m_land->depthAt( { x, mid }, m_scrollPos ) > 1.0f;
                if ( wet ) run += 12.0f;
                if ( ( !wet || x + 12.0f >= FieldW ) && run > 0.0f )
                {
                    if ( run > out )
                    {
                        out = run;
                        coast = wet ? x + 6.0f - run : x - 6.0f - run;
                    }
                    run = 0.0f;
                }
            }
        if ( out > 150.0f )
        {
            float len = std::min( out * 0.8f, m_srng.range( 220.0f, 420.0f ) );
            bool  east = coast < 8.0f ? m_srng.below( 2 ) == 0 : true;   // from the west coast, or open sea: from either edge
            float x0 = east ? coast - 14.0f : coast + out + 14.0f, cx = east ? x0 + len * 0.5f : x0 - len * 0.5f;
            plan( PlanE::PAD, { cx, mid }, { len * 0.5f, 8.0f } );
            for ( const EnemyDef *d : ships )
                for ( int t = 0; t < 8; ++t )
                {
                    float r = groundRadius( d ), up = m_srng.below( 2 ) ? -1.0f : 1.0f;
                    int   i = stand( d, { cx + m_srng.range( -0.5f, 0.5f ) * ( len - r ), mid + up * ( 10.0f + r ) }, up > 0 ? 0.0f : 180.0f, false );
                    if ( i < 0 ) continue;
                    put.push_back( i );
                    break;
                }
        }
        else if ( kind < 75 && !ships.empty() )
        {
            float   course = m_srng.below( 2 ) ? 90.0f : 270.0f;
            course += m_srng.range( -24.0f, 24.0f );
            Vector2 dir = dirOf( course ), at = { dir.x > 0 ? m_srng.range( 40.0f, 200.0f ) : FieldW - m_srng.range( 40.0f, 200.0f ), mid - dir.y * 200.0f };
            size_t  k = 0;
            for ( int t = 0; t < 24 && k < ships.size(); ++t )
            {
                float r = groundRadius( ships[k] );
                at = add( at, mul( dir, r ) );
                int i = stand( ships[k], at, course, false );
                if ( i >= 0 )
                {
                    put.push_back( i );
                    ++k;
                }
                at = add( at, mul( dir, r + m_srng.range( 10.0f, 26.0f ) ) );
            }
        }
        else
            for ( const EnemyDef *d : ships )
                for ( int t = 0; t < 10; ++t )
                {
                    Vector2 at = { m_srng.range( 40.0f, FieldW - 40.0f ), m_srng.range( m_planTop + 20.0f, bottom - 20.0f ) };
                    float   face = m_srng.range( 0.0f, 360.0f );
                    int     i = stand( d, at, face, false );
                    if ( i < 0 ) continue;
                    put.push_back( i );
                    break;
                }
        beside();
    }
    else
        for ( const EnemyDef *d : bigs )
            for ( int t = 0; t < 10; ++t )
            {
                // Open country: one here, one there.
                float face = m_settle == SettleE::TOWN ? 90.0f * (float)m_srng.below( 4 ) : m_srng.range( 0.0f, 360.0f );
                int   i = stand( d, { m_srng.range( 40.0f, FieldW - 40.0f ), m_srng.range( m_planTop + 20.0f, bottom - 20.0f ) }, face, true );
                if ( i < 0 ) continue;
                put.push_back( i );
                if ( m_srng.unit() < 0.5f ) beside();
                break;
            }
    // What found no place by the houses lies about the block.
    onDeck = false;
    for ( int t = 0; t < 90 && !smalls.empty(); ++t )
    {
        Vector2 at = { m_srng.range( 24.0f, FieldW - 24.0f ), m_srng.range( m_planTop + 10.0f, bottom - 10.0f ) };
        float   face = 90.0f * (float)m_srng.below( 4 );
        small( at, face );
    }
}

}   // namespace zenith
