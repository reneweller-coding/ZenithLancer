/**
 * @file Expedition.cpp
 * @brief The expedition's run: map, cards, goods, incidents, its file, and the autopilot's runs for the balance.
 * @author Rene Weller
 */
#include "Expedition.h"

#include "Files.h"
#include "Lang.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <sstream>

namespace zenith
{

namespace
{

// The run's shape. Balanced with the autopilot (--expedition SEED --runs N --mortal; docs/DESIGN.md, "Expedition").
constexpr int   BossAt[] = { 4, 9 };        ///< the columns of the bosses on the way (the last column has the great one)
constexpr float TierRise = 4.4f;            ///< from the first mission's waves to nearly the last one's
constexpr float PressFrom = 0.38f;         ///< how dense the first stretch is ...
constexpr float PressRise = 0.85f;          ///< ... and what the way adds
constexpr float PartPress[] = { 0.0f, 0.0f, 0.2f, 0.2f };   ///< by part: its enemies shoot less than the first one's, so they come denser
constexpr float HardTier = 0.4f;            ///< a hard flight: further on in the campaign ...
constexpr float HardPress = 0.25f;          ///< ... denser ...
constexpr float HardHp = 1.2f;              ///< ... tougher
constexpr float WaveHpFall = 0.3f;          ///< the waves hold less than in the campaign the further the way goes: the gear is a run's, not a workshop's
constexpr float BossHpFrom = 1000.0f;       ///< the bosses (with their parts): this ...
constexpr float BossHpRise = 4200.0f;       ///< ... and what the whole way adds (by the square of it)
constexpr int   StartFront = 3;             ///< the front gun's level at the start ...
constexpr int   StartRear = 2;              ///< ... and the rear gun's
constexpr float PairHp = 1.9f;               ///< for two pilots everything holds this much more ...
constexpr float PairPress = 0.3f;           ///< ... and comes denser
constexpr float CrewPatch = 0.08f;          ///< the armour the crew mends after a stretch
constexpr float DockPatch = 0.15f;          ///< ... and at a supply stop, for nothing
constexpr float RepairShare = 0.2f;         ///< one repair at a supply stop
constexpr int   PerkLines = 8;              ///< goods a supply stop has for a pilot (m_bought's bits)

/** @return two numbers stirred into one (the run's own random streams) */
uint32_t mix( uint32_t a, uint32_t b )
{
    uint32_t h = a * 2654435761u ^ ( b + 0x9e3779b9u + ( a << 6 ) + ( a >> 2 ) );
    h ^= h >> 15;
    h *= 0x2c1b3c6du;
    h ^= h >> 12;
    return h ? h : 1u;
}

/** @return the share of the way a column lies at (0 the first, 1 the last) */
float along( int column ) { return (float)std::max( 0, column ) / (float)( ExpColumns - 1 ); }

/** @return the workshop's tier of a column (1..5) */
int goodsTier( int column ) { return std::clamp( 1 + (int)( 4.0f * along( column ) + 0.5f ), 1, 5 ); }

/** @brief A flight made harder: a hard place, or an incident's alarm. */
void harden( StretchSpec &s )
{
    s.m_tier = std::min( s.m_tier + HardTier, 5.9f );
    s.m_press += HardPress;
    s.m_hp *= HardHp;
}

/** @return energy a second a gun draws at a level */
float draw( const WeaponDef &w, int lv )
{
    float t = ( (float)lv - 1.0f ) / 10.0f;
    return w.m_energy.at( t ) * w.m_rate.at( t );
}

/** @return energy a second a hull's generator gives */
float supply( const Catalog &cat, const Loadout &o )
{
    const GeneratorDef *g = cat.generator( o.m_gen );
    const ShipDef      *s = cat.ship( o.m_ship );
    return ( g ? g->m_power : 30.0f ) * ( 1.0f + ( s ? s->m_genBonus : 0.0f ) );
}

/** @brief A list of cards with their weights to draw from. */
struct Draw
{
    std::vector<std::pair<Card, float>> m_c;

    void add( const Card &c, float w )
    {
        if ( w > 0 ) m_c.push_back( { c, w } );
    }

    /** @return one of them by weight (false when there is none) */
    bool take( Rng &rng, Card &out ) const
    {
        float sum = 0.0f;
        for ( const auto &[c, w] : m_c ) sum += w;
        if ( m_c.empty() ) return false;
        float r = rng.range( 0.0f, sum );
        for ( const auto &[c, w] : m_c )
        {
            r -= w;
            if ( r <= 0.0f )
            {
                out = c;
                return true;
            }
        }
        out = m_c.back().first;
        return true;
    }
};

/** @return a gun's level that beats the one fitted by a share (0: none does) */
int levelAbove( const WeaponDef &w, float dps, float more )
{
    for ( int lv = 1; lv <= 11; ++lv )
        if ( weaponDps( w, lv ) >= dps * more ) return lv;
    return 0;
}

/** @return a gun of a slot and tier, not the one fitted, by the stream's choice (nullptr: none) */
const WeaponDef *pickGun( const Catalog &cat, const std::string &slot, int tier, const std::string &not0, Rng &rng )
{
    std::vector<const WeaponDef *> c;
    for ( const auto &[n, w] : cat.m_weapons )
        if ( w.m_slot == slot && !w.m_hidden && w.m_tier == tier && n != not0 ) c.push_back( &w );
    uint32_t r = rng.next();   // drawn whether there is one or not: the stream stays in step
    return c.empty() ? nullptr : c[r % c.size()];
}

/** @brief The next better generator or shield for a pilot (its place in the catalog, "" when there is none). */
template <typename M, typename F> std::string better( const M &goods, int tier, float now, F value )
{
    std::string best;
    float       bv = now * 1.05f;
    int         bt = 0;
    for ( const auto &[n, g] : goods )
    {
        if ( g.m_hidden || g.m_tier > tier || value( g ) <= bv ) continue;
        // The best of the highest tier there is.
        if ( g.m_tier < bt || ( g.m_tier == bt && value( g ) <= value( goods.at( best ) ) ) ) continue;
        best = n;
        bt = g.m_tier;
    }
    return best;
}

/** @return whether a pilot's guns, with the shield charging beside them, want more energy than the generator gives */
bool starved( const Catalog &cat, const ExpPilot &p )
{
    const Loadout   &o = p.m_load;
    const WeaponDef *front = cat.weapon( o.m_front ), *rear = o.m_rear.empty() ? nullptr : cat.weapon( o.m_rear );
    const ShieldDef *shield = cat.shield( o.m_shield );
    float            guns = ( front ? draw( *front, o.m_frontLv ) : 0.0f ) + ( rear ? draw( *rear, o.m_rearLv ) : 0.0f );
    guns *= 1.0f - 0.25f * (float)p.m_perks[(size_t)PerkE::COOLANT];
    return guns + ( shield ? shield->m_regen * shield->m_cost : 0.0f ) > supply( cat, o );
}

/** @return whether a refit is of any use to a pilot, and may be had once more */
bool wants( const Catalog &cat, const ExpPilot &p, const PerkDef &d )
{
    if ( p.m_perks[(size_t)d.m_id] >= d.m_max ) return false;
    switch ( d.m_need )
    {
    case PerkNeedE::REAR: return !p.m_load.m_rear.empty();
    case PerkNeedE::SIDEKICK: return !p.m_load.m_sideL.empty() || !p.m_load.m_sideR.empty();
    case PerkNeedE::SPECIAL: return !p.m_load.m_special.empty();
    case PerkNeedE::SHIELD: return !p.m_load.m_shield.empty();
    case PerkNeedE::ENERGY: return starved( cat, p );
    case PerkNeedE::NONE: break;
    }
    return true;
}

/** @brief The gear cards of a rarity a pilot may be offered. */
void gearCards( const Catalog &cat, const ExpPilot &p, int column, int rarity, Rng &rng, Draw &out )
{
    const Loadout &o = p.m_load;
    int            tier = std::min( 5, goodsTier( column ) + rarity );
    float          more = 1.08f + 0.14f * (float)rarity;
    auto           card = [&]( GoodE k, const std::string &item, int level = 1, bool up = false ) {
        Card c;
        c.m_kind = k;
        c.m_item = item;
        c.m_level = level;
        c.m_up = up;
        c.m_rarity = rarity;
        return c;
    };
    const WeaponDef *front = cat.weapon( o.m_front ), *rear = o.m_rear.empty() ? nullptr : cat.weapon( o.m_rear );
    float            need = ( front ? draw( *front, o.m_frontLv ) : 0.0f ) + ( rear ? draw( *rear, o.m_rearLv ) : 0.0f );
    bool             hungry = need > supply( cat, o );
    if ( front && o.m_frontLv < 11 ) out.add( card( GoodE::FRONT, o.m_front, std::min( 11, o.m_frontLv + 1 + rarity ), true ), 3.0f );
    if ( const WeaponDef *w = pickGun( cat, "front", tier, o.m_front, rng ) )
        if ( int lv = levelAbove( *w, front ? weaponDps( *front, o.m_frontLv ) : 1.0f, more ) ) out.add( card( GoodE::FRONT, w->m_name, lv ), 1.6f );
    if ( rear && o.m_rearLv < 11 ) out.add( card( GoodE::REAR, o.m_rear, std::min( 11, o.m_rearLv + 1 + rarity ), true ), 1.6f );
    if ( const WeaponDef *w = pickGun( cat, "rear", tier, o.m_rear, rng ) )
        if ( int lv = rear ? levelAbove( *w, weaponDps( *rear, o.m_rearLv ), more ) : std::clamp( o.m_frontLv - 1 + rarity, 1, 11 ) )
            out.add( card( GoodE::REAR, w->m_name, lv ), rear ? 1.0f : 2.0f );
    {
        // A sidekick: into an empty place, else in place of the lesser one.
        std::vector<std::string> c;
        for ( const auto &[n, s] : cat.m_sidekicks )
            if ( !s.m_hidden && s.m_tier == tier && n != o.m_sideL && n != o.m_sideR ) c.push_back( n );
        uint32_t           r = rng.next();
        const SidekickDef *l = o.m_sideL.empty() ? nullptr : cat.sidekick( o.m_sideL ), *ri = o.m_sideR.empty() ? nullptr : cat.sidekick( o.m_sideR );
        int                tl = l ? l->m_tier : 0, tr = ri ? ri->m_tier : 0;
        if ( !c.empty() && std::min( tl, tr ) < tier )
            out.add( card( tl <= tr ? GoodE::SIDEL : GoodE::SIDER, c[r % c.size()] ), std::min( tl, tr ) == 0 ? 2.0f : 1.2f );
    }
    const GeneratorDef *g = cat.generator( o.m_gen );
    const ShieldDef    *s = cat.shield( o.m_shield );
    const ShipDef      *h = cat.ship( o.m_ship );
    std::string         gen = better( cat.m_generators, tier, g ? g->m_power : 0.0f, []( const GeneratorDef &x ) { return x.m_power; } );
    if ( !gen.empty() ) out.add( card( GoodE::GEN, gen ), hungry ? 3.5f : 1.2f );
    std::string shield = better( cat.m_shields, tier, s ? s->m_max : 0.0f, []( const ShieldDef &x ) { return x.m_max; } );
    if ( !shield.empty() ) out.add( card( GoodE::SHIELD, shield ), 1.5f );
    std::string ship = better( cat.m_ships, tier, h ? h->m_armor : 0.0f, []( const ShipDef &x ) { return x.m_armor; } );
    if ( !ship.empty() ) out.add( card( GoodE::SHIP, ship ), 1.0f );
    {
        std::vector<std::string> c;
        for ( const auto &[n, x] : cat.m_specials )
            if ( !x.m_hidden && x.m_tier == tier && n != o.m_special ) c.push_back( n );
        uint32_t r = rng.next();
        if ( !c.empty() ) out.add( card( GoodE::SPECIAL, c[r % c.size()] ), o.m_special.empty() ? 1.2f : 0.6f );
    }
}

/** @brief The refits of a rarity a pilot may be offered. */
void perkCards( const Catalog &cat, const ExpPilot &p, int rarity, Draw &out )
{
    for ( int i = 0; i < PerkCount; ++i )
    {
        const PerkDef &d = perkDef( (PerkE)i );
        if ( d.m_rarity != rarity || !wants( cat, p, d ) ) continue;
        Card c;
        c.m_kind = GoodE::PERK;
        c.m_perk = d.m_id;
        c.m_rarity = rarity;
        out.add( c, 1.0f );
    }
}

/** @return whether two cards are for the same place on the ship (or the same refit) */
bool sameSlot( const Card &a, const Card &b )
{
    if ( a.m_kind != b.m_kind ) return false;
    return a.m_kind != GoodE::PERK || a.m_perk == b.m_perk;
}

/** @brief One card of a rarity (or the nearest one that has any), gear or a refit, unlike those given already. */
Card drawCard( const Catalog &cat, const ExpPilot &p, int column, int rarity, bool perk, const std::vector<Card> &have, Rng &rng )
{
    static const int order[3][3] = { { 0, 1, 2 }, { 1, 0, 2 }, { 2, 1, 0 } };
    for ( int side = 0; side < 2; ++side )
        for ( int r : order[std::clamp( rarity, 0, 2 )] )
        {
            Draw all, d;
            if ( perk == ( side == 0 ) ) perkCards( cat, p, r, all );
            else gearCards( cat, p, column, r, rng, all );
            for ( const auto &[c, w] : all.m_c )
            {
                bool seen = false;
                for ( const Card &h : have ) seen = seen || sameSlot( c, h );
                if ( !seen ) d.add( c, w );
            }
            Card out;
            if ( d.take( rng, out ) ) return out;
        }
    // Nothing left to improve: the hull is mended.
    Card c;
    c.m_kind = GoodE::REPAIR;
    c.m_amount = 0.3f;
    return c;
}

/** @brief Fits a card's good to a pilot. */
void fit( ExpPilot &p, const Card &c )
{
    if ( c.m_kind == GoodE::PERK )
    {
        uint8_t &n = p.m_perks[(size_t)c.m_perk];
        n = (uint8_t)std::min( perkDef( c.m_perk ).m_max, n + 1 );
    }
    else if ( c.m_kind == GoodE::REPAIR )
        p.m_armor = std::min( 1.0f, p.m_armor + c.m_amount );
    else
        p.m_load = withCard( p, c );
}

/** @return a pilot's refit of a rarity by the stream's choice (the nearest rarity that has one; false: none left) */
bool randomPerk( const Catalog &cat, const ExpPilot &p, int rarity, Rng &rng, PerkE &out )
{
    for ( int r : { rarity, rarity - 1, rarity + 1, 0, 1, 2 } )
    {
        if ( r < 0 || r > 2 ) continue;
        Draw d;
        Card c;
        perkCards( cat, p, r, d );
        if ( d.take( rng, c ) )
        {
            out = c.m_perk;
            return true;
        }
    }
    return false;
}

}   // namespace

// ---------------------------------------------------------------------------------------------------- the map

bool isFlight( NodeE kind ) { return kind == NodeE::FLIGHT || kind == NodeE::HARD || kind == NodeE::BOSS || kind == NodeE::GREAT; }

ExpMap expeditionMap( const Catalog &cat, uint32_t seed )
{
    ExpMap map;
    Rng    rng;
    rng.seed( mix( seed, 0x3a9u ) );
    // The incidents in an order of their own: none twice while there are others.
    std::vector<int> deck;
    for ( int i = 0; i < (int)incidents().size(); ++i ) deck.push_back( i );
    for ( size_t i = deck.size(); i > 1; --i ) std::swap( deck[i - 1], deck[(size_t)rng.below( (int)i )] );
    size_t dealt = 0;
    for ( int c = 0; c < ExpColumns; ++c )
    {
        std::vector<ExpNode> col;
        bool                 great = c == ExpColumns - 1;
        bool                 boss = great || c == BossAt[0] || c == BossAt[1];
        bool                 before = c + 1 == ExpColumns - 1 || c + 1 == BossAt[0] || c + 1 == BossAt[1];
        int                  n = boss ? 1 : c == 0 || before || rng.chance( 0.65f ) ? 3 : 2;
        bool                 stop = false, story = false;
        for ( int i = 0; i < n; ++i )
        {
            ExpNode nd;
            nd.m_y = n == 1 ? 0.5f : n == 2 ? 0.28f + 0.44f * (float)i : 0.12f + 0.38f * (float)i;
            if ( !boss ) nd.m_y += rng.range( -0.045f, 0.045f );
            float u = rng.unit();
            if ( boss ) nd.m_kind = great ? NodeE::GREAT : NodeE::BOSS;
            else if ( c == 0 ) nd.m_kind = i == 1 ? NodeE::HARD : NodeE::FLIGHT;
            // Before a boss there is a supply stop, in the middle, where every way can reach it.
            else if ( before && i == 1 ) nd.m_kind = NodeE::SUPPLY;
            else if ( u < 0.3f && !story ) nd.m_kind = NodeE::INCIDENT;
            else if ( u < 0.4f && !stop && !before && c > 1 ) nd.m_kind = NodeE::SUPPLY;
            else if ( u < 0.66f ) nd.m_kind = NodeE::HARD;
            if ( nd.m_kind == NodeE::INCIDENT ) nd.m_incident = deck[dealt++ % deck.size()];
            stop = stop || nd.m_kind == NodeE::SUPPLY;
            story = story || nd.m_kind == NodeE::INCIDENT;

            float        w = along( c );
            StretchSpec &s = nd.m_spec;
            s.m_seed = mix( seed, (uint32_t)( 100 + c * 8 + i ) );
            s.m_tier = 1.0f + TierRise * w;
            s.m_length = boss ? 34.0f + 8.0f * w : rng.range( 64.0f, 76.0f );
            s.m_press = PressFrom + PressRise * w + PartPress[std::clamp( part::Number, 1, 3 )];
            s.m_hp = 1.0f - WaveHpFall * w;
            if ( nd.m_kind == NodeE::HARD ) harden( s );
            s.m_boss = boss;
            s.m_last = great;
            s.m_bossHp = BossHpFrom + BossHpRise * w * w;
            col.push_back( nd );
        }
        map.m_cols.push_back( col );
    }
    // The ways: to the places near one's own height, two at least where there are two.
    for ( int c = 0; c + 1 < ExpColumns; ++c )
    {
        std::vector<ExpNode> &a = map.m_cols[(size_t)c], &b = map.m_cols[(size_t)c + 1];
        for ( ExpNode &nd : a )
        {
            std::vector<int> by;
            for ( int j = 0; j < (int)b.size(); ++j ) by.push_back( j );
            std::stable_sort( by.begin(), by.end(), [&]( int x, int y ) {
                return std::fabs( b[(size_t)x].m_y - nd.m_y ) < std::fabs( b[(size_t)y].m_y - nd.m_y );
            } );
            for ( size_t k = 0; k < by.size(); ++k )
                if ( k < 2 || std::fabs( b[(size_t)by[k]].m_y - nd.m_y ) < 0.46f ) nd.m_next.push_back( by[k] );
            std::sort( nd.m_next.begin(), nd.m_next.end() );
        }
    }
    std::vector<StretchSpec *> chain;
    for ( std::vector<ExpNode> &col : map.m_cols )
        for ( ExpNode &nd : col )
            if ( isFlight( nd.m_kind ) ) chain.push_back( &nd.m_spec );
    castStretches( cat, mix( seed, 0x77u ), chain );
    return map;
}

// ---------------------------------------------------------------------------------------------------- the run

const ExpNode *Expedition::at( const ExpMap &map ) const
{
    int c = column();
    if ( c < 0 || c >= (int)map.m_cols.size() ) return nullptr;
    const std::vector<ExpNode> &col = map.m_cols[(size_t)c];
    return m_path.back() >= 0 && m_path.back() < (int)col.size() ? &col[(size_t)m_path.back()] : nullptr;
}

std::vector<int> Expedition::open( const ExpMap &map ) const
{
    std::vector<int> out;
    if ( const ExpNode *n = at( map ) ) return n->m_next;
    if ( !map.m_cols.empty() )
        for ( int i = 0; i < (int)map.m_cols[0].size(); ++i ) out.push_back( i );
    return out;
}

Expedition beginExpedition( const Catalog &cat, uint32_t seed, int difficulty, int pilots, const int ship[2] )
{
    Expedition run;
    run.m_seed = seed;
    run.m_difficulty = difficulty;
    run.m_pilots = std::clamp( pilots, 1, 2 );
    for ( int i = 0; i < run.m_pilots; ++i )
        if ( !cat.m_arcadeShips.empty() )
        {
            run.m_pilot[i].m_ship = std::clamp( ship[i], 0, (int)cat.m_arcadeShips.size() - 1 );
            Loadout &o = run.m_pilot[i].m_load;
            o = cat.m_arcadeShips[(size_t)run.m_pilot[i].m_ship].m_loadout;
            // Every ship's gun begins as strong as the first ship's: the ships differ, not their chances.
            const WeaponDef *g = cat.weapon( o.m_front ), *first = cat.weapon( cat.m_arcadeShips[0].m_loadout.m_front );
            int              lv = g && first ? levelAbove( *g, weaponDps( *first, StartFront ), 0.95f ) : 0;
            o.m_frontLv = std::max( o.m_frontLv, lv > 0 ? lv : StartFront );
            if ( !o.m_rear.empty() ) o.m_rearLv = std::max( o.m_rearLv, StartRear );
        }
    return run;
}

ReplayHeader expeditionHeader( const ExpMap &map, const Expedition &run )
{
    ReplayHeader h;
    h.m_mode = ModeE::EXPEDITION;
    h.m_mission = "expedition";
    h.m_difficulty = run.m_difficulty;
    h.m_pilots = run.m_pilots;
    if ( const ExpNode *n = run.at( map ) ) h.m_seed = n->m_spec.m_seed;
    char text[64];
    snprintf( text, sizeof( text ), "%u %d %d %d %d", run.m_seed, run.column(), run.m_path.empty() ? 0 : run.m_path.back(),
              run.m_alert ? 1 : 0, run.m_pilots );
    h.m_stretch = text;
    for ( int i = 0; i < run.m_pilots; ++i )
    {
        h.m_load[i] = run.m_pilot[i].m_load;
        h.m_perks[i] = run.m_pilot[i].m_perks;
        h.m_armor[i] = run.m_pilot[i].m_armor;
        h.m_score[i] = run.m_pilot[i].m_score;
    }
    return h;
}

LevelDef expeditionLevel( const Catalog &cat, const std::string &text )
{
    unsigned seed = 1;
    int      c = 0, i = 0, alert = 0, pilots = 1;
    if ( sscanf( text.c_str(), "%u %d %d %d %d", &seed, &c, &i, &alert, &pilots ) < 3 ) c = i = 0;
    ExpMap      map = expeditionMap( cat, seed );
    StretchSpec s;
    if ( c >= 0 && c < (int)map.m_cols.size() && i >= 0 && i < (int)map.m_cols[(size_t)c].size() ) s = map.m_cols[(size_t)c][(size_t)i].m_spec;
    if ( alert ) harden( s );
    if ( pilots > 1 )
    {
        s.m_hp *= PairHp;
        s.m_bossHp *= PairHp;
        s.m_press += PairPress;
    }
    return stretch( cat, s );
}

void enterNode( const ExpMap &map, Expedition &run, int node )
{
    run.m_path.push_back( node );
    run.m_bought = 0;
    run.m_option = -1;
    run.m_luck = true;
    run.m_gained[0] = run.m_gained[1] = {};
    const ExpNode *n = run.at( map );
    if ( !n ) return;
    if ( n->m_kind == NodeE::SUPPLY )
    {
        run.m_phase = ExpPhaseE::SUPPLY;
        for ( ExpPilot &p : run.m_pilot ) p.m_armor = std::min( 1.0f, p.m_armor + DockPatch );
    }
    else if ( n->m_kind == NodeE::INCIDENT )
        run.m_phase = ExpPhaseE::INCIDENT;
}

void landExpedition( const Catalog &cat, const ExpMap &map, Expedition &run, const World &w, bool won )
{
    run.m_seconds += w.m_stats.m_time;
    run.m_kills += w.m_stats.m_kills + w.m_stats.m_swarmKills;
    run.m_bosses += w.m_stats.m_bossKills;
    for ( int i = 0; i < run.m_pilots; ++i )
    {
        const Player &p = w.m_players[i];
        ExpPilot     &o = run.m_pilot[i];
        o.m_score = p.m_score;
        run.m_credits += p.m_credits;
        // A second life may be used up. A pilot down at the end comes back with little.
        o.m_perks = p.m_perks;
        o.m_armor = std::min( 1.0f, ( p.m_alive ? p.m_armor / std::max( 1.0f, p.m_armorMax ) : 0.2f ) + CrewPatch );
    }
    run.m_alert = false;
    if ( !won )
    {
        run.m_phase = ExpPhaseE::OVER;
        run.m_won = false;
        return;
    }
    ++run.m_stretches;
    const ExpNode *n = run.at( map );
    if ( run.column() >= ExpColumns - 1 )
    {
        // Through: the purse turns to points, and a fifth of the score on top.
        run.m_phase = ExpPhaseE::OVER;
        run.m_won = true;
        run.m_pilot[0].m_score += run.m_credits;
        for ( int i = 0; i < run.m_pilots; ++i ) run.m_pilot[i].m_score += run.m_pilot[i].m_score / 5;
        return;
    }
    if ( n && n->m_kind == NodeE::HARD ) run.m_credits += bounty( cat, run );
    run.m_phase = ExpPhaseE::CARDS;
    run.m_turn = 0;
}

long long stopPrice( const Catalog &cat, const Expedition &run )
{
    // The average price of the shields and generators of the tier, between two tiers in between.
    auto average = [&]( int tier ) {
        double sum = 0;
        int    n = 0;
        for ( const auto &[k, g] : cat.m_generators )
            if ( !g.m_hidden && g.m_tier == tier ) sum += g.m_price, ++n;
        for ( const auto &[k, s] : cat.m_shields )
            if ( !s.m_hidden && s.m_tier == tier ) sum += s.m_price, ++n;
        return n > 0 ? sum / n : 1500.0 * tier * tier;
    };
    float t = 1.0f + 4.0f * along( run.column() );
    int   lo = std::clamp( (int)t, 1, 4 );
    return std::max( 100ll, (long long)( average( lo ) + ( average( lo + 1 ) - average( lo ) ) * ( t - (float)lo ) ) );
}

// ---------------------------------------------------------------------------------------------------- cards and goods

Loadout withCard( const ExpPilot &p, const Card &c )
{
    Loadout o = p.m_load;
    switch ( c.m_kind )
    {
    case GoodE::FRONT: o.m_front = c.m_item, o.m_frontLv = c.m_level; break;
    case GoodE::REAR: o.m_rear = c.m_item, o.m_rearLv = c.m_level; break;
    case GoodE::SIDEL: o.m_sideL = c.m_item; break;
    case GoodE::SIDER: o.m_sideR = c.m_item; break;
    case GoodE::GEN: o.m_gen = c.m_item; break;
    case GoodE::SHIELD: o.m_shield = c.m_item; break;
    case GoodE::SPECIAL: o.m_special = c.m_item; break;
    case GoodE::SHIP: o.m_ship = c.m_item; break;
    case GoodE::PERK:
    case GoodE::REPAIR: break;
    }
    return o;
}

std::vector<Card> expeditionCards( const Catalog &cat, const ExpMap &map, const Expedition &run, int pilot )
{
    const ExpNode    *n = run.at( map );
    const ExpPilot   &p = run.m_pilot[pilot];
    std::vector<Card> out;
    Rng               rng;
    rng.seed( mix( run.m_seed, (uint32_t)( 1000 + run.column() * 4 + pilot ) ) );
    // Better cards after a hard flight, the best after a boss; a little better the further the way.
    float u = along( run.column() );
    float proto = n && n->m_kind == NodeE::BOSS ? 0.4f : n && n->m_kind == NodeE::HARD ? 0.2f : 0.06f + 0.06f * u;
    float custom = n && n->m_kind == NodeE::BOSS ? 0.6f : n && n->m_kind == NodeE::HARD ? 0.55f : 0.28f + 0.12f * u;
    // One card of gear, one refit, one of either.
    bool either = rng.chance( 0.5f );
    for ( int k = 0; k < 3; ++k )
    {
        float r = rng.unit();
        int   rarity = r < proto ? 2 : r < proto + custom ? 1 : 0;
        out.push_back( drawCard( cat, p, run.column(), rarity, k == 1 || ( k == 2 && either ), out, rng ) );
    }
    return out;
}

long long passBonus( const Catalog &cat, const Expedition &run ) { return stopPrice( cat, run ) / 4 / 10 * 10; }

long long bounty( const Catalog &cat, const Expedition &run ) { return stopPrice( cat, run ) / 4 / 10 * 10; }

void takeCard( const Catalog &cat, Expedition &run, const Card *card )
{
    if ( card ) fit( run.m_pilot[run.m_turn], *card );
    else run.m_credits += passBonus( cat, run );
    if ( ++run.m_turn >= run.m_pilots )
    {
        run.m_turn = 0;
        run.m_phase = ExpPhaseE::ROUTE;
    }
}

std::vector<Card> supplyGoods( const Catalog &cat, const ExpMap &map, const Expedition &run, int pilot )
{
    (void)map;
    const ExpPilot   &p = run.m_pilot[pilot];
    const Loadout    &o = p.m_load;
    std::vector<Card> out;
    double            price = (double)stopPrice( cat, run );
    int               tier = goodsTier( run.column() );
    auto              good = [&]( GoodE k, const std::string &item, double share, int level = 1, bool up = false ) {
        Card c;
        c.m_kind = k;
        c.m_item = item;
        c.m_level = level;
        c.m_up = up;
        c.m_price = std::max( 10ll, (long long)( price * share / 10.0 ) * 10 );
        out.push_back( c );
    };
    // Each line has its own stream: what is bought in one changes nothing in another. A line without a good is a
    // repair of nothing, which the screen leaves out.
    auto stream = [&]( int line ) {
        Rng r;
        r.seed( mix( run.m_seed, (uint32_t)( 3000 + run.column() * 32 + pilot * 16 + line ) ) );
        return r;
    };
    auto none = [&]() { good( GoodE::REPAIR, "", 0.0 ); };
    good( GoodE::REPAIR, "", 0.16 );
    out.back().m_amount = RepairShare;
    if ( o.m_frontLv < 11 ) good( GoodE::FRONT, o.m_front, 0.45, o.m_frontLv + 1, true );
    else none();
    {
        Rng              r = stream( 2 );
        const WeaponDef *w = o.m_rear.empty() ? pickGun( cat, "rear", tier, "", r ) : nullptr;
        if ( w ) good( GoodE::REAR, w->m_name, 0.6, std::max( 1, o.m_frontLv - 1 ) );
        else if ( !o.m_rear.empty() && o.m_rearLv < 11 ) good( GoodE::REAR, o.m_rear, 0.3, o.m_rearLv + 1, true );
        else none();
    }
    {
        Rng                      r = stream( 3 );
        std::vector<std::string> c;
        for ( const auto &[n, s] : cat.m_sidekicks )
            if ( !s.m_hidden && s.m_tier == tier ) c.push_back( n );
        std::string        item = c.empty() ? "" : c[(size_t)r.below( (int)c.size() )];
        const SidekickDef *l = o.m_sideL.empty() ? nullptr : cat.sidekick( o.m_sideL ), *ri = o.m_sideR.empty() ? nullptr : cat.sidekick( o.m_sideR );
        int                tl = l ? l->m_tier : 0, tr = ri ? ri->m_tier : 0;
        if ( !item.empty() && item != o.m_sideL && item != o.m_sideR && std::min( tl, tr ) < tier )
            good( tl <= tr ? GoodE::SIDEL : GoodE::SIDER, item, 0.5 );
        else none();
    }
    {
        const GeneratorDef *g = cat.generator( o.m_gen );
        const ShieldDef    *s = cat.shield( o.m_shield );
        std::string         gen = better( cat.m_generators, tier, g ? g->m_power : 0.0f, []( const GeneratorDef &x ) { return x.m_power; } );
        std::string         shield = better( cat.m_shields, tier, s ? s->m_max : 0.0f, []( const ShieldDef &x ) { return x.m_max; } );
        if ( !gen.empty() ) good( GoodE::GEN, gen, 0.7 );
        else none();
        if ( !shield.empty() ) good( GoodE::SHIELD, shield, 0.7 );
        else none();
    }
    for ( int k = 0; k < 2; ++k )
    {
        // The first refit that fits, in an order dealt when the stop was made. None that hangs on the energy: a
        // generator bought two lines above would turn it into another.
        Rng              r = stream( 6 + k );
        std::vector<int> order;
        for ( int i = 0; i < PerkCount; ++i ) order.push_back( i );
        for ( size_t i = order.size(); i > 1; --i ) std::swap( order[i - 1], order[(size_t)r.below( (int)i )] );
        int rarity = k == 0 ? 0 : r.chance( 0.75f ) ? 1 : 2;
        int found = -1;
        for ( int i : order )
        {
            const PerkDef &d = perkDef( (PerkE)i );
            if ( found < 0 && d.m_rarity == rarity && d.m_need != PerkNeedE::ENERGY && wants( cat, p, d ) ) found = i;
        }
        if ( found < 0 )
        {
            none();
            continue;
        }
        good( GoodE::PERK, "", rarity == 0 ? 0.4 : rarity == 1 ? 0.75 : 1.3 );
        out.back().m_perk = (PerkE)found;
        out.back().m_rarity = rarity;
    }
    return out;
}

bool sold( const Expedition &run, int pilot, int good ) { return ( run.m_bought >> ( pilot * PerkLines + good ) ) & 1u; }

bool buyGood( const Catalog &cat, Expedition &run, int pilot, int good, const Card &c )
{
    (void)cat;
    if ( sold( run, pilot, good ) || c.m_price <= 0 || c.m_price > run.m_credits ) return false;
    if ( c.m_kind == GoodE::REPAIR && ( c.m_amount <= 0 || run.m_pilot[pilot].m_armor >= 0.999f ) ) return false;
    run.m_credits -= c.m_price;
    fit( run.m_pilot[pilot], c );
    // A repair can be had again; everything else once.
    if ( c.m_kind != GoodE::REPAIR ) run.m_bought |= 1u << ( pilot * PerkLines + good );
    return true;
}

void leavePlace( Expedition &run )
{
    run.m_phase = ExpPhaseE::ROUTE;
    run.m_option = -1;
    run.m_bought = 0;
}

// ---------------------------------------------------------------------------------------------------- incidents

const std::vector<IncidentDef> &incidents()
{
    using E = EffectE;
    static const std::vector<IncidentDef> list = {
        { "Stilles Wrack",
          "Ein Frachter treibt quer zur Strecke, die Lichter aus, die Schleuse offen. ORRIN findet keinen Notruf, nur eine Ladeliste.",
          3,
          { { "Den Laderaum ausräumen", { { E::CREDITS, 0.9f } }, "Zwei Container voll, und niemand, der sie zurückhaben will.", 0.3f,
              { E::ARMOR, -0.18f }, "Im zweiten Container schlief eine Drohne. Jetzt nicht mehr." },
            { "Nur die Werkstatt an Bord plündern", { { E::PERK, 0 } }, "Der Bordmechaniker hatte Geschmack. Und beschriftete Schubladen." },
            { "Weiterfliegen", {}, "Manche Wracks sollen in Ruhe bleiben." } } },
        { "Windschatten", "Hinter einem Mond ohne Namen findet dich niemand. Der Funk ist still, zum ersten Mal seit Tagen.",
          2,
          { { "Ausruhen und flicken", { { E::ARMOR, 0.35f } }, "Du hast geschlafen. Das Schiff auch. Beide sehen besser aus." },
            { "Die Frontkanone neu einstellen", { { E::FRONTUP, 1 } }, "Ein halbes Grad nach links. Es war die ganze Zeit ein halbes Grad." } } },
        { "Feldwerft", "Ein Dock ohne Schild und ohne Fragen. Der Meister wischt sich die Hände ab und nennt eine Zahl.",
          3,
          { { "Den Rumpf überholen lassen", { { E::CREDITS, -0.35f }, { E::ARMOR, 0.5f } }, "Er klopft auf die neue Platte. Sie klingt nach Geld." },
            { "Seinen besten Umbau kaufen", { { E::CREDITS, -0.7f }, { E::PERK, 1 } }, "Er erklärt dir, was es tut. Du hast ungefähr die Hälfte verstanden." },
            { "Weiterfliegen", {}, "Er zuckt mit den Schultern. Der Nächste kommt bestimmt." } } },
        { "Notruf", "Eine Fähre voller Leute, ein Schwarm dicht dahinter. Sie rufen seit einer Stunde, und du bist die Erste, die es hört.",
          2,
          { { "Den Schwarm auf dich ziehen", { { E::PERK, 1 }, { E::ALERT, 0 } }, "Die Fähre springt davon. Zum Dank bleibt eine Kiste zurück, und der Schwarm." },
            { "Einen Umweg fliegen", {}, "ORRIN sagt nichts dazu. Das ist schlimmer, als wenn er etwas sagen würde." } } },
        { "Funkenfeld", "Vor dir liegt ein geladenes Trümmerfeld. Zwischen den Blitzen glänzen Frachtkapseln.",
          3,
          { { "Mitten hindurch", { { E::CREDITS, 1.2f }, { E::ARMOR, -0.2f } }, "Vier Kapseln und ein Lack, der nach Gewitter riecht." },
            { "Am Rand entlang", { { E::CREDITS, 0.4f } }, "Eine Kapsel. Sie war das Hinsehen wert.", 0.25f, { E::ARMOR, -0.1f },
              "Der Rand war auch geladen." },
            { "Außen herum", {}, "Du siehst dem Feld noch lange im Rückspiegel beim Blitzen zu." } } },
        { "Kiste ohne Absender", "Eine Kiste treibt auf deinem Kurs, dein Schiffsname steht darauf. Drinnen liegt ein Bauteil, das warm ist.",
          3,
          { { "Einbauen", { { E::PERK, 2 }, { E::ARMOR, -0.3f } }, "Es passt. Nicht ganz ohne Gewalt, aber es passt." },
            { "An den nächsten Händler verkaufen", { { E::CREDITS, 1.1f } }, "Er fragt nicht, woher es kommt. Du auch nicht, wohin es geht." },
            { "Treiben lassen", {}, "Als du dich umsiehst, ist die Kiste verschwunden." } } },
        { "Vergessenes Depot", "Ein altes Lager, die Siegel noch heil, das Licht geht sofort an. Dein Laderaum reicht für eine Sache.",
          3,
          { { "Schildzellen", { { E::SHIELD, 0 } }, "Noch in der Folie. Irgendwer hat hier einmal aufgeräumt." },
            { "Ein Generator", { { E::GEN, 0 } }, "Er springt beim ersten Versuch an und brummt eine Terz tiefer als der alte." },
            { "Munition für das Heck", { { E::REARUP, 2 } }, "Was dir folgt, wird es bereuen." } } },
        { "Geisterfunk", "Jemand ruft dein Schiff beim Namen. Die Stimme kommt aus einer Station, die seit Jahren leer steht.",
          3,
          { { "Andocken", { { E::PERK, 1 } }, "Ein Wartungsautomat, einsam und sehr höflich. Er hat etwas für dich aufgehoben.", 0.35f,
              { E::ARMOR, -0.22f }, "Es war ein Wartungsautomat. Er hielt dich für Ungeziefer." },
            { "Zuhören und mitschreiben", { { E::PERK, 0 } }, "Zwischen den Namen liest die Stimme Schaltpläne vor." },
            { "Den Kanal schließen", {}, "Die Stimme sagt noch: Gute Reise. Dann ist es still." } } },
        { "Alte Zielscheibe", "Eine Übungsdrohne kreist um ihre Boje und wartet auf jemanden, der trifft.",
          3,
          { { "Die Frontkanone einschießen", { { E::FRONTUP, 1 } }, "Zehn von zehn. Die Drohne blinkt anerkennend." },
            { "Die Heckwaffe einschießen", { { E::REARUP, 1 } }, "Rückwärts ist es schwerer. Jetzt nicht mehr so sehr." },
            { "Die Drohne zerlegen", { { E::CREDITS, 0.6f } }, "Gute Teile. Du hast trotzdem ein schlechtes Gewissen." } } },
        { "Leerer Tank", "Ein anderer Pilot treibt mit totem Generator neben der Strecke. Er winkt, aber nicht sehr hoffnungsvoll.",
          2,
          { { "Eine Platte und etwas Energie abgeben", { { E::ARMOR, -0.12f }, { E::PERK, 1 } },
              "Er baut aus, was er nicht mehr braucht, und schraubt es dir selbst fest." },
            { "Für die Bergung kassieren", { { E::CREDITS, 0.7f } }, "Er zahlt, ohne zu handeln. Und ohne zu winken." } } },
    };
    return list;
}

bool canChoose( const Catalog &cat, const Expedition &run, const IncidentOption &o )
{
    for ( const Effect &e : o.m_do )
        if ( e.m_what == EffectE::CREDITS && e.m_a < 0 && (double)run.m_credits < -e.m_a * (double)stopPrice( cat, run ) ) return false;
    return true;
}

void chooseOption( const Catalog &cat, const ExpMap &map, Expedition &run, int option )
{
    const ExpNode *n = run.at( map );
    if ( !n || run.m_option >= 0 ) return;
    const IncidentDef &d = incidents()[(size_t)n->m_incident % incidents().size()];
    option = std::clamp( option, 0, d.m_n - 1 );
    const IncidentOption &o = d.m_options[option];
    Rng                   rng;
    rng.seed( mix( run.m_seed, (uint32_t)( 5000 + run.column() * 4 + option ) ) );
    run.m_option = option;
    run.m_luck = !( o.m_risk > 0 && rng.chance( o.m_risk ) );
    auto apply = [&]( const Effect &e ) {
        if ( e.m_what == EffectE::CREDITS )
            run.m_credits = std::max( 0ll, run.m_credits + (long long)( e.m_a * (double)stopPrice( cat, run ) / 10.0 ) * 10 );
        if ( e.m_what == EffectE::ALERT ) run.m_alert = true;
        for ( int i = 0; i < run.m_pilots; ++i )
        {
            ExpPilot &p = run.m_pilot[i];
            Loadout  &g = p.m_load;
            int       tier = std::min( 5, goodsTier( run.column() ) + 1 );
            switch ( e.m_what )
            {
            case EffectE::ARMOR: p.m_armor = clampf( p.m_armor + e.m_a, std::min( p.m_armor, 0.05f ), 1.0f ); break;
            case EffectE::PERK:
            {
                PerkE k;
                if ( randomPerk( cat, p, (int)e.m_a, rng, k ) )
                {
                    ++p.m_perks[(size_t)k];
                    ++run.m_gained[i][(size_t)k];
                }
                break;
            }
            case EffectE::FRONTUP: g.m_frontLv = std::min( 11, g.m_frontLv + (int)e.m_a ); break;
            case EffectE::REARUP:
                if ( !g.m_rear.empty() ) g.m_rearLv = std::min( 11, g.m_rearLv + (int)e.m_a );
                else if ( const WeaponDef *w = pickGun( cat, "rear", goodsTier( run.column() ), "", rng ) )
                {
                    g.m_rear = w->m_name;
                    g.m_rearLv = std::max( 1, g.m_frontLv - 1 );
                }
                break;
            case EffectE::SHIELD:
            {
                const ShieldDef *s = cat.shield( g.m_shield );
                std::string      b = better( cat.m_shields, tier, s ? s->m_max : 0.0f, []( const ShieldDef &x ) { return x.m_max; } );
                if ( !b.empty() ) g.m_shield = b;
                break;
            }
            case EffectE::GEN:
            {
                const GeneratorDef *s = cat.generator( g.m_gen );
                std::string b = better( cat.m_generators, tier, s ? s->m_power : 0.0f, []( const GeneratorDef &x ) { return x.m_power; } );
                if ( !b.empty() ) g.m_gen = b;
                break;
            }
            default: break;
            }
        }
    };
    if ( run.m_luck )
        for ( const Effect &e : o.m_do ) apply( e );
    else
        apply( o.m_bad );
}

// ---------------------------------------------------------------------------------------------------- the file

std::string expeditionPath() { return userDir() + "expedition.txt"; }

bool Expedition::save( const std::string &path ) const
{
    FILE *f = beginWrite( path );
    if ( !f ) return false;
    fprintf( f, "format 1\nseed %u\n", m_seed );
    if ( !m_day.empty() ) fprintf( f, "day %s\n", m_day.c_str() );
    fprintf( f, "difficulty %d\npilots %d\nphase %d\nturn %d\npath", m_difficulty, m_pilots, (int)m_phase, m_turn );
    for ( int p : m_path ) fprintf( f, " %d", p );
    fprintf( f, "\ncredits %lld\nstretches %d\nbosses %d\nkills %d\nseconds %.0f\nalert %d\nbought %u\noption %d\nluck %d\n", m_credits,
             m_stretches, m_bosses, m_kills, m_seconds, m_alert ? 1 : 0, m_bought, m_option, m_luck ? 1 : 0 );
    for ( int i = 0; i < m_pilots; ++i )
    {
        const ExpPilot &p = m_pilot[i];
        fprintf( f, "load%d %s\nperks%d %s\narmor%d %.9g\nscore%d %lld\nship%d %d\ngained%d %s\n", i, loadoutText( p.m_load ).c_str(), i,
                 perkText( p.m_perks ).c_str(), i, (double)p.m_armor, i, p.m_score, i, p.m_ship, i, perkText( m_gained[i] ).c_str() );
    }
    fprintf( f, "end\n" );
    return endWrite( f, path );
}

bool Expedition::load( const std::string &path, const Catalog &cat )
{
    *this = Expedition();
    std::ifstream in( path );
    std::string   line;
    bool          whole = false;
    while ( std::getline( in, line ) )
    {
        if ( !line.empty() && line.back() == '\r' ) line.pop_back();
        size_t      sp = line.find( ' ' );
        std::string k = line.substr( 0, sp ), v = sp == std::string::npos ? std::string() : line.substr( sp + 1 );
        int         n = atoi( v.c_str() );
        // The pilots' lines carry their number at the end.
        int         i = !k.empty() && k.back() == '1' ? 1 : 0;
        std::string own = !k.empty() && ( k.back() == '0' || k.back() == '1' ) ? k.substr( 0, k.size() - 1 ) : "";
        if ( k == "format" && n != 1 ) return false;
        else if ( k == "seed" ) m_seed = (uint32_t)strtoul( v.c_str(), nullptr, 10 );
        else if ( k == "day" ) m_day = v;
        else if ( k == "difficulty" ) m_difficulty = std::clamp( n, 0, std::max( 0, (int)cat.m_difficulties.size() - 1 ) );
        else if ( k == "pilots" ) m_pilots = std::clamp( n, 1, 2 );
        else if ( k == "phase" ) m_phase = (ExpPhaseE)std::clamp( n, 0, (int)ExpPhaseE::OVER );
        else if ( k == "turn" ) m_turn = std::clamp( n, 0, 1 );
        else if ( k == "path" )
        {
            std::istringstream w( v );
            int                p;
            while ( w >> p ) m_path.push_back( p );
        }
        else if ( k == "credits" ) m_credits = std::max( 0ll, atoll( v.c_str() ) );
        else if ( k == "stretches" ) m_stretches = n;
        else if ( k == "bosses" ) m_bosses = n;
        else if ( k == "kills" ) m_kills = n;
        else if ( k == "seconds" ) m_seconds = atof( v.c_str() );
        else if ( k == "alert" ) m_alert = n != 0;
        else if ( k == "bought" ) m_bought = (uint32_t)strtoul( v.c_str(), nullptr, 10 );
        else if ( k == "option" ) m_option = n;
        else if ( k == "luck" ) m_luck = n != 0;
        else if ( own == "load" )
        {
            m_pilot[i].m_load = Loadout();
            parseLoadout( m_pilot[i].m_load, v );
        }
        else if ( own == "perks" ) m_pilot[i].m_perks = readPerks( v );
        else if ( own == "gained" ) m_gained[i] = readPerks( v );
        else if ( own == "armor" ) m_pilot[i].m_armor = clampf( strtof( v.c_str(), nullptr ), 0.01f, 1.0f );
        else if ( own == "score" ) m_pilot[i].m_score = atoll( v.c_str() );
        else if ( own == "ship" ) m_pilot[i].m_ship = std::clamp( n, 0, std::max( 0, (int)cat.m_arcadeShips.size() - 1 ) );
        else if ( k == "end" ) whole = true;
    }
    if ( !whole || m_phase == ExpPhaseE::OVER || cat.m_arcadeShips.empty() ) return false;
    if ( m_turn >= m_pilots ) m_turn = 0;
    // Gear or a place this data does not have (another version, a mod gone): the run cannot go on.
    for ( int i = 0; i < m_pilots; ++i )
    {
        const Loadout &o = m_pilot[i].m_load;
        if ( !cat.ship( o.m_ship ) || !cat.weapon( o.m_front ) || !cat.generator( o.m_gen ) || !cat.shield( o.m_shield ) ) return false;
        if ( ( !o.m_rear.empty() && !cat.weapon( o.m_rear ) ) || ( !o.m_special.empty() && !cat.special( o.m_special ) ) ) return false;
        if ( ( !o.m_sideL.empty() && !cat.sidekick( o.m_sideL ) ) || ( !o.m_sideR.empty() && !cat.sidekick( o.m_sideR ) ) ) return false;
    }
    ExpMap map = expeditionMap( cat, m_seed );
    if ( column() >= ExpColumns - 1 ) return false;
    for ( size_t c = 0; c < m_path.size(); ++c )
        if ( m_path[c] < 0 || m_path[c] >= (int)map.m_cols[c].size() ) return false;
    // What it waits for must be what lies at its place.
    const ExpNode *nd = at( map );
    NodeE          kind = nd ? nd->m_kind : NodeE::FLIGHT;
    if ( m_phase == ExpPhaseE::CARDS && ( !nd || !isFlight( kind ) ) ) return false;
    if ( m_phase == ExpPhaseE::SUPPLY && ( !nd || kind != NodeE::SUPPLY ) ) return false;
    if ( m_phase == ExpPhaseE::INCIDENT && ( !nd || kind != NodeE::INCIDENT ) ) return false;
    if ( m_phase == ExpPhaseE::INCIDENT && m_option >= incidents()[(size_t)nd->m_incident % incidents().size()].m_n ) m_option = -1;
    return true;
}

// ---------------------------------------------------------------------------------------------------- the autopilot's runs

namespace
{

/** @return how hard a pilot's ship hits, by the numbers: all guns, held to what the generator feeds */
double force( const Catalog &cat, const ExpPilot &p )
{
    const Loadout   &o = p.m_load;
    const WeaponDef *f = cat.weapon( o.m_front ), *r = o.m_rear.empty() ? nullptr : cat.weapon( o.m_rear );
    auto             n = [&]( PerkE k ) { return (double)p.m_perks[(size_t)k]; };
    double           front = f ? weaponDps( *f, o.m_frontLv ) : 0.0, rear = r ? weaponDps( *r, o.m_rearLv ) : 0.0;
    double           thirst = 1.0 - 0.25 * n( PerkE::COOLANT );
    double           need = ( ( f ? draw( *f, o.m_frontLv ) : 0.0 ) + ( r ? draw( *r, o.m_rearLv ) : 0.0 ) ) * thirst + 4.0;
    double           fed = std::min( 1.0, supply( cat, o ) / std::max( 1.0, need ) );
    double           sum = ( front * ( 1.0 + 0.15 * n( PerkE::PIERCE ) + 0.3 * n( PerkE::ECHO ) ) + 0.5 * rear * ( 1.0 + 0.4 * n( PerkE::REARLOAD ) ) ) *
                 ( 0.25 + 0.75 * fed );
    for ( const std::string *s : { &o.m_sideL, &o.m_sideR } )
        if ( const SidekickDef *d = s->empty() ? nullptr : cat.sidekick( *s ) )
        {
            WeaponDef w;
            w.m_shots = d->m_shots;
            w.m_rate = { d->m_rate, d->m_rate };
            sum += 0.7 * weaponDps( w, 1 ) * ( 1.0 + 0.35 * n( PerkE::WINGMEN ) );
        }
    return sum * ( 1.0 + 0.12 * n( PerkE::CALIBRATED ) + 0.1 * n( PerkE::STEADY ) + 0.15 * n( PerkE::FEVER ) + 0.12 * n( PerkE::LASTSTAND ) +
                   0.18 * n( PerkE::ARC ) + 0.18 * n( PerkE::VOLATILE ) + 0.12 * n( PerkE::BIGGAME ) + 0.2 * n( PerkE::SATELLITES ) );
}

/** @return how much a pilot's ship takes, by the numbers */
double hold( const Catalog &cat, const ExpPilot &p )
{
    const ShipDef   *s = cat.ship( p.m_load.m_ship );
    const ShieldDef *d = cat.shield( p.m_load.m_shield );
    auto             n = [&]( PerkE k ) { return (double)p.m_perks[(size_t)k]; };
    double           armor = ( s ? s->m_armor : 20.0 ) * ( 1.0 + 0.2 * n( PerkE::PLATING ) );
    double           shield = d ? ( d->m_max * ( 1.0 + 0.4 * n( PerkE::CAPACITOR ) ) + 8.0 * d->m_regen * ( 1.0 + 0.7 * n( PerkE::QUICKSHIELD ) ) ) : 0.0;
    return ( armor + 1.5 * shield ) * ( 1.0 + 0.45 * n( PerkE::SECONDLIFE ) + 0.15 * n( PerkE::SACRIFICE ) + 0.18 * n( PerkE::PATCH ) +
                                        0.1 * n( PerkE::HAIRLINE ) + 0.15 * n( PerkE::REBOUND ) + 0.12 * n( PerkE::SHOCKWAVE ) +
                                        0.12 * n( PerkE::SATELLITES ) + 0.08 * n( PerkE::SPARE ) );
}

/** @return what a card is worth to a pilot: the growth of the two, and little things by hand */
double worth( const Catalog &cat, const ExpPilot &p, const Card &c )
{
    ExpPilot q = p;
    fit( q, c );
    double v = exact::logD( force( cat, q ) / std::max( 1.0, force( cat, p ) ) ) + exact::logD( hold( cat, q ) / std::max( 1.0, hold( cat, p ) ) );
    if ( c.m_kind == GoodE::REPAIR ) v += ( q.m_armor - p.m_armor ) * 1.6;
    if ( c.m_kind == GoodE::PERK && ( c.m_perk == PerkE::SALVAGE || c.m_perk == PerkE::TRACTOR ) ) v += 0.08;
    if ( c.m_kind == GoodE::SPECIAL ) v += p.m_load.m_special.empty() ? 0.15 : 0.0;
    return v;
}

/** @return a card in words */
std::string cardText( const Card &c )
{
    static const char *kinds[] = { "refit", "front", "rear", "left", "right", "generator", "shield", "special", "hull", "repair" };
    static const char *rarity[] = { "", "*", "**" };
    std::string        s = std::string( kinds[(int)c.m_kind] ) + rarity[std::clamp( c.m_rarity, 0, 2 )] + " ";
    if ( c.m_kind == GoodE::PERK ) return s + perkDef( c.m_perk ).m_name;
    if ( c.m_kind == GoodE::REPAIR ) return s + std::to_string( (int)( c.m_amount * 100 ) ) + "%";
    return s + c.m_item + ( c.m_kind == GoodE::FRONT || c.m_kind == GoodE::REAR ? ":" + std::to_string( c.m_level ) : std::string() );
}

}   // namespace

ExpResult flyExpedition( Catalog &cat, uint32_t seed, int difficulty, bool mortal, int pilots, int ship, bool tell )
{
    int        ships[2] = { ship, ship + 1 };
    ExpResult  res;
    ExpMap     map = expeditionMap( cat, seed );
    Expedition run = beginExpedition( cat, seed, difficulty, pilots, ships );
    auto       w = std::make_unique<World>();
    auto       lowest = [&]() { return run.m_pilots > 1 ? std::min( run.m_pilot[0].m_armor, run.m_pilot[1].m_armor ) : run.m_pilot[0].m_armor; };
    static const char *kinds[] = { "flight", "hard", "supply", "incident", "boss", "great boss" };
    while ( run.m_phase != ExpPhaseE::OVER )
    {
        if ( run.m_phase == ExpPhaseE::ROUTE )
        {
            // Mend when the armour is low, dare when it is high.
            int    best = -1;
            double bv = -1e9;
            float  a = lowest();
            for ( int i : run.open( map ) )
            {
                const ExpNode &n = map.m_cols[(size_t)run.column() + 1][(size_t)i];
                double v = n.m_kind == NodeE::SUPPLY ? ( a < 0.6f ? 3.0 : (double)run.m_credits / (double)stopPrice( cat, run ) > 1.0 ? 1.6 : 0.5 )
                         : n.m_kind == NodeE::INCIDENT ? ( a < 0.5f ? 1.8 : 0.9 )
                         : n.m_kind == NodeE::HARD     ? ( a > 0.8f ? 1.4 : 0.2 )
                                                       : 1.0;
                if ( v > bv ) bv = v, best = i;
            }
            enterNode( map, run, std::max( 0, best ) );
            const ExpNode *n = run.at( map );
            if ( !n || !isFlight( n->m_kind ) ) continue;
            ReplayHeader h = expeditionHeader( map, run );
            cat.m_levels["expedition"] = expeditionLevel( cat, h.m_stretch );
            startWorld( *w, cat, h );
            w->m_immortal = !mortal;
            float limit = w->m_level->m_length + 400.0f, before = lowest();
            while ( !w->finished() && !w->failed() && w->m_clock < limit )
            {
                PlayerInput in[2] = { autopilot( *w, 0 ), run.m_pilots > 1 ? autopilot( *w, 1 ) : PlayerInput() };
                w->step( in );
            }
            long long had = run.m_credits;
            landExpedition( cat, map, run, *w, w->finished() );
            res.m_deaths += w->m_stats.m_deaths;
            if ( tell )
                printf( "%2d %-10s %-7s tier %.1f %-14s %4.0fs %3d/%-3d armour %3.0f%% -> %3.0f%%  +%lld Cr (%lld, price %lld)%s\n", run.column() + 1,
                        kinds[(int)n->m_kind], n->m_spec.m_stage.c_str(), n->m_spec.m_tier, n->m_spec.m_enemy.c_str(), w->m_clock,
                        w->m_stats.m_kills, w->m_stats.m_spawned, before * 100, lowest() * 100, run.m_credits - had, run.m_credits,
                        stopPrice( cat, run ), w->finished() ? "" : "  LOST" );
            if ( !w->finished() )
            {
                res.m_killer = w->failed() && !w->m_stats.m_deathNotes.empty()
                                   ? w->m_stats.m_deathNotes.back().m_by + " (" + w->m_stats.m_deathNotes.back().m_how + ")" : "out of time";
            }
        }
        else if ( run.m_phase == ExpPhaseE::CARDS )
        {
            const ExpPilot   &p = run.m_pilot[run.m_turn];
            std::vector<Card> cards = expeditionCards( cat, map, run, run.m_turn );
            const Card       *best = nullptr;
            double            bv = 0.0;
            for ( const Card &c : cards )
            {
                double v = worth( cat, p, c );
                if ( tell ) printf( "     card %-32s %5.2f\n", cardText( c ).c_str(), v );
                if ( v > bv ) bv = v, best = &c;
            }
            if ( tell ) printf( "   -> %s\n", best ? cardText( *best ).c_str() : "none" );
            takeCard( cat, run, best );
        }
        else if ( run.m_phase == ExpPhaseE::SUPPLY )
        {
            for ( int i = 0; i < run.m_pilots; ++i )
                for ( int k = 0; k < 20; ++k )
                {
                    // The best for the money, repairs first while the hull needs them.
                    std::vector<Card> goods = supplyGoods( cat, map, run, i );
                    int               best = -1;
                    double            bv = 0.02;
                    for ( int g = 0; g < (int)goods.size(); ++g )
                    {
                        const Card &c = goods[(size_t)g];
                        if ( sold( run, i, g ) || c.m_price <= 0 || c.m_price > run.m_credits || ( c.m_kind == GoodE::REPAIR && c.m_amount <= 0 ) ) continue;
                        double v = worth( cat, run.m_pilot[i], c );
                        if ( c.m_kind == GoodE::REPAIR && run.m_pilot[i].m_armor < 0.75f ) v += 1.0;
                        if ( v > bv ) bv = v, best = g;
                    }
                    if ( best < 0 ) break;
                    if ( tell ) printf( "     buy  %-32s %lld Cr\n", cardText( goods[(size_t)best] ).c_str(), goods[(size_t)best].m_price );
                    if ( !buyGood( cat, run, i, best, goods[(size_t)best] ) ) break;
                }
            if ( tell ) printf( "%2d %-10s armour %.0f%%, %lld Cr left\n", run.column() + 1, "supply", lowest() * 100, run.m_credits );
            leavePlace( run );
        }
        else if ( run.m_phase == ExpPhaseE::INCIDENT )
        {
            const IncidentDef &d = incidents()[(size_t)run.at( map )->m_incident];
            int                best = 0;
            double             bv = -1e9;
            float              a = lowest();
            for ( int k = 0; k < d.m_n; ++k )
            {
                const IncidentOption &o = d.m_options[k];
                if ( !canChoose( cat, run, o ) ) continue;
                auto value = [&]( const Effect &e ) {
                    switch ( e.m_what )
                    {
                    case EffectE::ARMOR: return (double)( e.m_a > 0 ? std::min( e.m_a, 1.0f - a ) * 1.6f : e.m_a * ( a < 0.6f ? 3.0f : 1.2f ) );
                    case EffectE::CREDITS: return 0.2 * e.m_a;
                    case EffectE::PERK: return 0.18 + 0.12 * e.m_a;
                    case EffectE::FRONTUP: return 0.2 * e.m_a;
                    case EffectE::REARUP: return 0.1 * e.m_a;
                    case EffectE::SHIELD:
                    case EffectE::GEN: return 0.25;
                    case EffectE::ALERT: return a < 0.6f ? -0.5 : -0.15;
                    default: return 0.0;
                    }
                };
                double v = ( 1.0 - o.m_risk ) * ( value( o.m_do[0] ) + value( o.m_do[1] ) ) + o.m_risk * value( o.m_bad );
                if ( v > bv ) bv = v, best = k;
            }
            chooseOption( cat, map, run, best );
            if ( tell )
                printf( "%2d %-10s %s: %s%s, armour %.0f%%, %lld Cr\n", run.column() + 1, "incident", d.m_title, d.m_options[best].m_text,
                        run.m_luck ? "" : " (went wrong)", lowest() * 100, run.m_credits );
            leavePlace( run );
        }
    }
    res.m_won = run.m_won;
    res.m_column = run.column();
    res.m_stretches = run.m_stretches;
    res.m_seconds = run.m_seconds;
    res.m_score = run.score();
    if ( tell )
        for ( int i = 0; i < run.m_pilots; ++i )
            printf( "   pilot %d: %s\n            %s\n", i + 1, loadoutText( run.m_pilot[i].m_load ).c_str(), perkText( run.m_pilot[i].m_perks ).c_str() );
    return res;
}

ReplayHeader sampleStretch( const Catalog &cat, uint32_t seed, bool boss )
{
    int        ships[2] = { 0, 1 };
    ExpMap     map = expeditionMap( cat, seed );
    Expedition run = beginExpedition( cat, seed, 2, 1, ships );
    for ( int c = 0; c <= ExpColumns - 2; ++c )
    {
        // The first way on that is a flight; the sample ends at the first boss, or at the first flight after it.
        std::vector<int> open = run.open( map );
        int              best = open[0];
        for ( int i : open )
            if ( isFlight( map.m_cols[(size_t)c][(size_t)i].m_kind ) ) best = i;
        enterNode( map, run, best );
        NodeE kind = run.at( map )->m_kind;
        if ( ( boss && kind == NodeE::BOSS ) || ( !boss && c > BossAt[0] && isFlight( kind ) && kind != NodeE::BOSS ) ) break;
    }
    ExpPilot &p = run.m_pilot[0];
    p.m_load = midLoadout( cat, 3 );
    for ( int i = 0; i < PerkCount; ++i ) p.m_perks[(size_t)i] = 1;
    p.m_armor = 0.8f;
    return expeditionHeader( map, run );
}

void refitTable( Catalog &cat, int difficulty, int runs )
{
    struct Sum
    {
        double m_kills = 0, m_damage = 0, m_credits = 0, m_boss = 0, m_deaths = 0;
    };
    auto w = std::make_unique<World>();
    auto fly = [&]( int refit ) {
        Sum s;
        for ( int r = 0; r < runs * 2; ++r )
        {
            ReplayHeader h = sampleStretch( cat, 1u + (uint32_t)( r / 2 ), r % 2 == 1 );
            h.m_difficulty = difficulty;
            h.m_perks[0] = {};
            h.m_armor[0] = 1.0f;
            if ( refit >= 0 ) h.m_perks[0][(size_t)refit] = (uint8_t)perkDef( (PerkE)refit ).m_max;
            cat.m_levels["expedition"] = expeditionLevel( cat, h.m_stretch );
            startWorld( *w, cat, h );
            w->m_immortal = true;
            while ( !w->finished() && w->m_clock < w->m_level->m_length + 400.0f )
            {
                PlayerInput in[2] = { autopilot( *w, 0 ), {} };
                if ( w->m_hold ) s.m_boss += Dt;
                w->step( in );
            }
            s.m_kills += w->m_stats.m_kills + w->m_stats.m_swarmKills;
            s.m_damage += w->m_stats.m_damage;
            s.m_credits += w->m_stats.m_credits;
            s.m_deaths += w->m_stats.m_deaths;
        }
        return s;
    };
    Sum  none = fly( -1 );
    auto line = [&]( const char *name, int n, const Sum &s ) {
        auto pct = []( double a, double b ) { return b > 0 ? 100.0 * a / b - 100.0 : 0.0; };
        printf( "%-12s x%d  kills %5.0f (%+4.0f %%)  damage %5.0f (%+4.0f %%)  shot down %3.0f  credits %7.0f (%+4.0f %%)  boss %4.0fs (%+4.0f %%)\n", name, n,
                s.m_kills / runs, pct( s.m_kills, none.m_kills ), s.m_damage / runs, pct( s.m_damage, none.m_damage ), s.m_deaths, s.m_credits / runs,
                pct( s.m_credits, none.m_credits ), s.m_boss / runs, pct( s.m_boss, none.m_boss ) );
        fflush( stdout );
    };
    line( "none", 0, none );
    for ( int i = 0; i < PerkCount; ++i ) line( perkDef( (PerkE)i ).m_name, perkDef( (PerkE)i ).m_max, fly( i ) );
}

}   // namespace zenith
