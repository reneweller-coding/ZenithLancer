/**
 * @file Expedition.h
 * @brief The expedition: a run through a chain of stretches on a map whose ways part and meet again. After each stretch
 *        flown the pilot takes one of three improvements for the rest of the run (gear, or a refit from Perks.h); on
 *        the way lie supply stops, where the run's credits buy repairs and goods, and incidents, a few lines with a
 *        choice. The run ends with the ship or after the last great boss. This file is the run without a picture: the
 *        map of a seed, the cards, the goods, the incidents, the file that keeps a run between two starts of the
 *        program, and the autopilot that flies whole runs for the balance. The screens are in AppExpedition.cpp.
 *
 *        Everything a run offers comes from its seed and the choices made so far, so the day's expedition is the same
 *        for everyone; goods, waves, bosses and grounds come from the Catalog by tier, never by name.
 * @author Rene Weller
 */
#pragma once

#include "Data.h"
#include "Perks.h"
#include "Replay.h"
#include "Sim.h"
#include "Survival.h"

#include <cstdint>
#include <string>
#include <vector>

namespace zenith
{

constexpr int ExpColumns = 14;   ///< places on the way, the last one the great boss

/** @brief What lies at a place of the map. */
enum class NodeE : int
{
    FLIGHT,     ///< a stretch
    HARD,       ///< a harder one: rarer cards, more credits
    SUPPLY,     ///< repairs and goods for the run's credits
    INCIDENT,   ///< a short text and a choice
    BOSS,       ///< a stretch with a boss at its end: the best cards
    GREAT       ///< the last one
};

/** @brief A place on the map. */
struct ExpNode
{
    NodeE            m_kind = NodeE::FLIGHT;
    float            m_y = 0.5f;       ///< where in its column it is drawn (0..1)
    std::vector<int> m_next;           ///< the places of the next column a way leads to
    StretchSpec      m_spec;           ///< flights: what is flown
    int              m_incident = 0;   ///< incidents: which
};

/** @brief A run's map: columns of places, from the first to the last. */
struct ExpMap
{
    std::vector<std::vector<ExpNode>> m_cols;
};

/**
 * @brief The map of a seed.
 * @param[in] cat   the catalog
 * @param[in] seed  the run's seed
 * @return the map (the same for the same seed and data)
 */
ExpMap expeditionMap( const Catalog &cat, uint32_t seed );

/** @brief What a card or a good is. */
enum class GoodE : int
{
    PERK,      ///< a refit
    FRONT, REAR, SIDEL, SIDER, GEN, SHIELD, SPECIAL, SHIP,
    REPAIR     ///< armour
};

/** @brief A card after a stretch, or a good at a supply stop. */
struct Card
{
    GoodE       m_kind = GoodE::PERK;
    PerkE       m_perk = PerkE::CALIBRATED;
    std::string m_item;             ///< the good's name in the catalog
    int         m_level = 1;        ///< guns: the level it comes with
    bool        m_up = false;       ///< guns: the one fitted, raised to that level
    int         m_rarity = 0;       ///< 0 stock, 1 custom, 2 prototype
    float       m_amount = 0.0f;    ///< repairs: the share of the armour
    long long   m_price = 0;        ///< at a supply stop
};

/** @brief A pilot in a run. */
struct ExpPilot
{
    Loadout   m_load;
    PerkSet   m_perks = {};
    float     m_armor = 1.0f;       ///< the armour left (0..1): it stays from stretch to stretch
    long long m_score = 0;
    int       m_ship = 0;           ///< which arcade pilot started it (the score list names it)
};

/** @brief What the run waits for. */
enum class ExpPhaseE : int
{
    ROUTE,      ///< the next place to be chosen
    CARDS,      ///< a card to be taken (m_turn: whose)
    SUPPLY,     ///< at a supply stop
    INCIDENT,   ///< in an incident (m_option: chosen already)
    OVER        ///< done (m_won)
};

/** @brief A run. */
struct Expedition
{
    uint32_t         m_seed = 1;
    std::string      m_day;                          ///< the day's expedition: its date ("" a free one)
    int              m_difficulty = 2;
    int              m_pilots = 1;
    ExpPilot         m_pilot[2];
    std::vector<int> m_path;                         ///< the places taken, a column each
    ExpPhaseE        m_phase = ExpPhaseE::ROUTE;
    int              m_turn = 0;                     ///< cards: the pilot who chooses
    long long        m_credits = 0;                  ///< the run's purse (both pilots')
    int              m_stretches = 0;                ///< stretches flown
    int              m_bosses = 0;
    int              m_kills = 0;
    double           m_seconds = 0;                  ///< in flight
    bool             m_alert = false;                ///< the next flight is harder (an incident's doing)
    uint32_t         m_bought = 0;                   ///< goods of this stop already sold (a bit each, 8 a pilot)
    int              m_option = -1;                  ///< the incident's choice (-1 not made yet)
    bool             m_luck = true;                  ///< ... and whether it went well
    PerkSet          m_gained[2] = {};               ///< refits this incident brought (its result names them)
    bool             m_won = false;

    /** @return the column the run is at (-1 before the first) */
    int column() const { return (int)m_path.size() - 1; }

    /** @return the place it is at (nullptr before the first) */
    const ExpNode *at( const ExpMap &map ) const;

    /** @return the places open next (indices in the next column) */
    std::vector<int> open( const ExpMap &map ) const;

    /** @return the score so far, both pilots */
    long long score() const { return m_pilot[0].m_score + ( m_pilots > 1 ? m_pilot[1].m_score : 0 ); }

    /**
     * @brief Writes the run down (between two stretches).
     * @param[in] path  the file
     * @return whether all of it was written
     */
    bool save( const std::string &path ) const;

    /**
     * @brief Reads a run back.
     * @param[in] path  the file
     * @param[in] cat   the catalog (a run whose gear or map it does not know is refused)
     * @return whether there is a run to go on with
     */
    bool load( const std::string &path, const Catalog &cat );
};

/** @return the file a run waits in (<user>/expedition.txt) */
std::string expeditionPath();

/**
 * @brief A new run.
 * @param[in] cat         the catalog
 * @param[in] seed        its seed
 * @param[in] difficulty  the difficulty's index
 * @param[in] pilots      1 or 2
 * @param[in] ship        the arcade pilots' hulls and gear each begins with
 * @return the run, before its first place
 */
Expedition beginExpedition( const Catalog &cat, uint32_t seed, int difficulty, int pilots, const int ship[2] );

/**
 * @brief The set-up of the stretch the run is at, for startWorld and the replay (its mission is made by expeditionLevel).
 * @param[in] map  the run's map
 * @param[in] run  the run
 * @return the header (mode, mission, difficulty, seed, pilots, gear, refits, armour)
 */
ReplayHeader expeditionHeader( const ExpMap &map, const Expedition &run );

/**
 * @brief The mission of a stretch.
 * @param[in] cat   the catalog
 * @param[in] text  ReplayHeader::m_stretch
 * @return the mission (name "expedition")
 */
LevelDef expeditionLevel( const Catalog &cat, const std::string &text );

/**
 * @brief Goes on to a place of the next column (open() names them): a supply stop or an incident begins, a flight is to
 *        be flown and then landed.
 * @param[in]     map   the run's map
 * @param[in,out] run   the run
 * @param[in]     node  the place
 */
void enterNode( const ExpMap &map, Expedition &run, int node );

/** @return whether the place the run is at is flown */
bool isFlight( NodeE kind );

/**
 * @brief After a stretch: what the flight left of the pilots, their money and points; then the cards, or the run's end.
 * @param[in]     cat  the catalog
 * @param[in]     map  the run's map
 * @param[in,out] run  the run
 * @param[in]     w    the World at its end
 * @param[in]     won  whether the stretch was flown to its end
 */
void landExpedition( const Catalog &cat, const ExpMap &map, Expedition &run, const World &w, bool won );

/**
 * @brief The three cards of the stretch just flown.
 * @param[in] cat    the catalog
 * @param[in] map    the run's map
 * @param[in] run    the run
 * @param[in] pilot  whose
 * @return three cards
 */
std::vector<Card> expeditionCards( const Catalog &cat, const ExpMap &map, const Expedition &run, int pilot );

/** @return the credits for taking none of the cards */
long long passBonus( const Catalog &cat, const Expedition &run );

/** @return the credits a hard flight pays on top */
long long bounty( const Catalog &cat, const Expedition &run );

/**
 * @brief Takes a card (or none, for credits); then it is the other pilot's turn, or on with the way.
 * @param[in]     cat   the catalog
 * @param[in,out] run   the run
 * @param[in]     card  the card (nullptr: none)
 */
void takeCard( const Catalog &cat, Expedition &run, const Card *card );

/**
 * @brief The goods of a supply stop, the repairs first.
 * @param[in] cat    the catalog
 * @param[in] map    the run's map
 * @param[in] run    the run
 * @param[in] pilot  for whom (gear and refits go by what a pilot has)
 * @return the goods (always the same places in the list; sold ones too)
 */
std::vector<Card> supplyGoods( const Catalog &cat, const ExpMap &map, const Expedition &run, int pilot );

/** @return whether a good of supplyGoods was sold to that pilot */
bool sold( const Expedition &run, int pilot, int good );

/**
 * @brief Buys a good.
 * @param[in]     cat    the catalog
 * @param[in,out] run    the run
 * @param[in]     pilot  for whom
 * @param[in]     good   its place in the list
 * @param[in]     c      the good
 * @return false when the purse does not reach, it is sold, or the hull needs no repair
 */
bool buyGood( const Catalog &cat, Expedition &run, int pilot, int good, const Card &c );

/** @brief Leaves a supply stop, or an incident whose choice was made. */
void leavePlace( Expedition &run );

/** @brief What an incident's choice does. */
enum class EffectE : int
{
    NONE,
    ARMOR,     ///< m_a: the share of the armour (negative: lost, never the last twentieth)
    CREDITS,   ///< m_a: times the stop's usual price (negative: paid)
    PERK,      ///< a refit of rarity m_a
    FRONTUP,   ///< the front gun up m_a levels
    REARUP,    ///< the rear gun up m_a levels (a first one where there is none)
    SHIELD,    ///< a better shield
    GEN,       ///< a better generator
    ALERT      ///< the next flight is harder
};

/** @brief One thing an incident's choice does. */
struct Effect
{
    EffectE m_what = EffectE::NONE;
    float   m_a = 0.0f;
};

/** @brief A choice of an incident. */
struct IncidentOption
{
    const char *m_text;                ///< what the pilot does (German; T() gives the English)
    Effect      m_do[2];               ///< what it brings
    const char *m_then;                ///< how it went
    float       m_risk = 0.0f;         ///< the chance that it goes wrong ...
    Effect      m_bad = {};            ///< ... and what happens then instead
    const char *m_else = "";           ///< ... in words
};

/** @brief An incident. */
struct IncidentDef
{
    const char    *m_title;
    const char    *m_text;
    int            m_n;                ///< its choices
    IncidentOption m_options[3];
};

/** @return the incidents */
const std::vector<IncidentDef> &incidents();

/**
 * @brief Whether a choice can be made (its price is in the purse).
 * @param[in] cat  the catalog
 * @param[in] run  the run
 * @param[in] o    the choice
 * @return true if it can
 */
bool canChoose( const Catalog &cat, const Expedition &run, const IncidentOption &o );

/**
 * @brief Makes a choice in the incident the run is in.
 * @param[in]     cat     the catalog
 * @param[in]     map     the run's map
 * @param[in,out] run     the run (m_option, m_luck tell how it went)
 * @param[in]     option  the choice
 */
void chooseOption( const Catalog &cat, const ExpMap &map, Expedition &run, int option );

/** @return the usual price at the run's place: what a good shield or generator of its tier costs */
long long stopPrice( const Catalog &cat, const Expedition &run );

/**
 * @brief What a card makes of a pilot's gear.
 * @param[in] p  the pilot
 * @param[in] c  the card
 * @return the gear with it
 */
Loadout withCard( const ExpPilot &p, const Card &c );

/** @brief What the autopilot made of a run. */
struct ExpResult
{
    bool        m_won = false;
    int         m_column = 0;       ///< the column it ended in (0 based)
    int         m_stretches = 0;
    int         m_deaths = 0;       ///< (not --mortal: how often it would have been shot down)
    double      m_seconds = 0;
    long long   m_score = 0;
    std::string m_killer;           ///< what ended it
};

/**
 * @brief Flies a run headless: the autopilot at the stick, a simple rule for the map, the cards, the stops and the
 *        incidents.
 * @param[in] cat         the catalog (its "expedition" mission is made anew for each stretch)
 * @param[in] seed        the run's seed
 * @param[in] difficulty  the difficulty
 * @param[in] mortal      the ship can be lost
 * @param[in] pilots      1 or 2
 * @param[in] ship        the first pilot's arcade ship
 * @param[in] tell        print the stretches and the choices
 * @return what became of it
 */
ExpResult flyExpedition( Catalog &cat, uint32_t seed, int difficulty, bool mortal, int pilots, int ship, bool tell );

/**
 * @brief What each refit is worth: the same stretches (a flight and a boss of several runs) flown by the autopilot, who
 *        cannot die, without a refit and with each one at a time; kills, damage taken, credits and boss time compared.
 * @param[in] cat         the catalog (its "expedition" mission is made anew for each stretch)
 * @param[in] difficulty  the difficulty
 * @param[in] runs        how many runs' stretches
 */
void refitTable( Catalog &cat, int difficulty, int runs );

/**
 * @brief A stretch in the middle of a run with every refit on board, for the replays' test.
 * @param[in] cat   the catalog
 * @param[in] seed  the run's seed
 * @param[in] boss  the first boss (else a flight after it)
 * @return its set-up (expeditionLevel makes its mission)
 */
ReplayHeader sampleStretch( const Catalog &cat, uint32_t seed, bool boss );

}   // namespace zenith
