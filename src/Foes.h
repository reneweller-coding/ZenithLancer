/**
 * @file Foes.h
 * @brief What sets an enemy apart beyond its path and its guns: bays that open, worms that lose their tail, thieves,
 *        mimics, snipers' sights, bombs that burn on the ground ... (docs/DATA.md, "What an enemy can do"). Here are
 *        the traits an enemy entry may name and what a flying enemy keeps of them; World's side is in Foes.cpp, the
 *        picture of it in FoeFx.cpp.
 * @author Rene Weller
 */
#pragma once

#include "Util.h"

#include <string>
#include <utility>
#include <vector>

namespace zenith
{

struct Line;
struct EnemyDef;

/** @brief An enemy's traits, each a line of its entry; what is 0 or empty it does not have. */
struct FoeTraits
{
    std::string m_bay;                 ///< bay: what its bay launches ...
    int         m_bayN = 6;            ///< ... this many in a stream
    float       m_bayGap = 0.35f;      ///< ... seconds apart
    float       m_bayEvery = 5.0f;     ///< seconds the bay stays shut between two streams
    float       m_bayShell = 0.3f;     ///< the share of a hit that gets through while it is shut
    float       m_bayHold = 0.3f;      ///< hits worth this share of its strength into the open bay jam it for good
    float       m_bayZ = 0.0f;         ///< where on it the bay is (positive: forwards)
    float       m_blast = 0.0f;        ///< blast: how far its explosion reaches ...
    float       m_blastDamage = 0.0f;  ///< ... and what it costs a pilot (enemies four times as much)
    float       m_blastNear = 0.0f;    ///< it goes off by itself when a pilot comes this close ...
    float       m_blastWarn = 0.6f;    ///< ... after blinking this long
    float       m_fuse = 0.0f;         ///< fuse: seconds until the next one of its chain goes off ...
    float       m_fuseRange = 0.0f;    ///< ... within this distance
    std::string m_worm;                ///< worm: the segment that follows it ...
    int         m_wormN = 0;           ///< ... this many
    float       m_wormGap = 26.0f;     ///< ... this far apart
    bool        m_wormCut = false;     ///< any segment can be shot and what is behind flies on by itself (else only the tail)
    std::string m_lay;                 ///< lay: what it leaves behind on its way ...
    float       m_layStep = 60.0f;     ///< ... every so many units
    int         m_layN = 8;            ///< ... at most
    int         m_laySkip = 0;         ///< ... leaving out every n-th: a gap
    std::string m_moor;                ///< moor: the winch on the ground its cable runs to ...
    float       m_moorLen = 150.0f;    ///< ... this long
    float       m_moorDamage = 9.0f;   ///< ... and what it costs to fly into it (a second, x4)
    std::string m_gather;              ///< gather: the ships that join it to one ...
    int         m_gatherN = 0;         ///< ... this many
    float       m_gatherR = 36.0f;     ///< ... on a ring this wide
    float       m_gatherHold = 80.0f;  ///< hits it takes until it falls apart ...
    float       m_gatherLoose = 5.0f;  ///< ... for so many seconds
    std::string m_search;              ///< search: whom its light calls ...
    int         m_searchN = 4;         ///< ... this many
    float       m_searchArc = 0.0f;    ///< the cone's width in degrees
    float       m_searchRange = 0.0f;  ///< ... and its reach
    float       m_searchSpot = 0.7f;   ///< seconds in the light until it calls
    float       m_searchSweep = 50.0f; ///< how far it swings to either side
    std::string m_mimic;               ///< mimic: what it looks like asleep: a pickup's name, house, or an enemy entry
    float       m_mimicNear = 0.0f;    ///< it wakes when a pilot comes this close
    float       m_mirror = 0.0f;       ///< mirror: degrees about its facing that throw shots back ...
    float       m_mirrorSpeed = 250.0f;   ///< ... at this speed
    float       m_dome = 0.0f;         ///< dome: shots from outside die at this distance
    float       m_lens = 0.0f;         ///< lens: bends the pilots' shots within this distance ...
    float       m_lensTurn = 200.0f;   ///< ... by so many degrees a second
    float       m_jam = 0.0f;          ///< jam: a field this wide ...
    int         m_jamWhat = 0;         ///< ... that silences: JamE bits
    float       m_rally = 0.0f;        ///< rally: the enemies near it fire this many times as often ...
    float       m_rallyRange = 0.0f;   ///< ... within this distance
    float       m_echo = 0.0f;         ///< echo: repeats the pilots' shots after so many seconds
    float       m_trail = 0.0f;        ///< trail: a burning line behind it that lasts so many seconds ...
    float       m_trailDamage = 0.0f;  ///< ... and hurts this much a second (x4, like lasers)
    float       m_diveUp = 0.0f;       ///< dive: seconds it stays up ...
    float       m_diveDown = 0.0f;     ///< ... then down, out of reach
    float       m_diveReach = 140.0f;  ///< how far it goes towards the pilot while it is down
    float       m_latch = 0.0f;        ///< latch: clings to a ship it reaches and bursts after so many seconds ...
    float       m_latchSlow = 0.6f;    ///< ... slowing it to this share
    int         m_latchShake = 5;      ///< turns from side to side that shake it off
    int         m_steal = 0;           ///< steal: pickups it carries off (it gives them back when shot)
    float       m_panic = 0.0f;        ///< panic: flees this many times as fast once it or one of its wave is hit
    bool        m_pass = false;        ///< pass: a flock's followers guard the next ship when their leader dies
    bool        m_burns = false;       ///< burns: it is a fire (flames and smoke are drawn on it)
    Color       m_tint = { 0, 0, 0, 0 };   ///< tint: the colour of its lines and fields (else its first gun's)

    /**
     * @brief Reads one line of an enemy entry.
     * @param[in] l  the line
     * @return whether it was a trait
     */
    bool read( const Line &l );

    /** @return the enemy entries it names (Catalog::check) */
    std::vector<std::string> names() const;
};

/** @brief What a jammer silences (FoeTraits::m_jamWhat, Player::m_jam). */
enum JamE : int
{
    JAM_SIDE = 1,     ///< the sidekicks
    JAM_REAR = 2,     ///< the rear gun
    JAM_SHIELD = 4    ///< the shield does not grow back
};

/** @brief What an enemy on the field keeps of its traits. */
struct FoeState
{
    int     m_stage = 0;        ///< bay: 0 shut 1 opening 2 open 3 jammed; gather: 1 joined; plunge: 0 in 1 aiming 2 falling
    float   m_timer = 0.0f;     ///< seconds in the stage (or to the next)
    float   m_cool = 0.0f;      ///< seconds until it may do its trick again
    int     m_count = 0;        ///< launched, laid, turned ... so far
    float   m_dealt = 0.0f;     ///< hits taken in this stage
    float   m_fuseT = 0.0f;     ///< seconds until it goes off (0: not lit)
    int     m_fuseBy = -1;      ///< the pilot who lit the chain
    float   m_sunk = 0.0f;      ///< 0 up .. 1 down (dive)
    float   m_from = 0.0f, m_to = 0.0f;   ///< dive: where it goes while it is down
    bool    m_asleep = false;   ///< a mimic not woken yet
    const EnemyDef *m_guise = nullptr;    ///< the structure it looks like meanwhile (nullptr: a pickup)
    int     m_lead = 0;         ///< worm: the id of the one before it; a moored balloon: its winch
    int     m_link = 0;         ///< the last thing it laid (webs tie each to the one before)
    int     m_family = 0;       ///< the id of the enemy that brought it along (worm segments, joined ships)
    bool    m_tail = false;     ///< the last of a worm: the one that can be hurt
    float   m_run = 0.0f;       ///< units flown since the last thing laid
    float   m_pace = 1.0f;      ///< how fast its time runs (panic, a worm that has lost its tail)
    float   m_haste = 1.0f;     ///< how fast its guns' time runs (a tug near it)
    float   m_dir = 0.0f;       ///< degrees: the search light, a plunge
    float   m_spot = 0.0f;      ///< 0 .. 1: how far the search light has made a pilot out
    int     m_host = -1;        ///< latch: the pilot it clings to
    float   m_lastVx = 0.0f;    ///< ... and which way that one flew last
    Vector2 m_mark = { 0, 0 };  ///< where it will strike (plunge), where it clings (latch)
    std::vector<Vector2>                 m_path;   ///< worm, trail: where it has been (the newest last)
    std::vector<float>                   m_when;   ///< ... and when
    std::vector<std::pair<float, float>> m_echo;   ///< echo: (when, direction) still to be thrown back
    std::vector<std::pair<int, int>>     m_loot;   ///< what a thief carries: (PickE, value)
};

/** @brief A place about to be struck: a shell or a bomb on its way, or where a plunging ship will come down. */
struct Strike
{
    Vector2         m_pos = { 0, 0 };
    Vector2         m_from = { 0, 0 };       ///< where it comes from (the line to it)
    float           m_t = 0.0f, m_warn = 1.0f;   ///< seconds so far, and until it strikes
    float           m_r = 40.0f;             ///< how far it reaches
    float           m_damage = 12.0f;
    int             m_n = 0;                 ///< splinters it throws
    float           m_speed = 150.0f;        ///< ... this fast
    Color           m_color = { 255, 120, 60, 255 };
    bool            m_ground = false;        ///< a bomb: it moves with the ground, harms nothing in the air ...
    const EnemyDef *m_spawn = nullptr;       ///< ... and leaves this (a burning place)
    const EnemyDef *m_src = nullptr;
    int             m_owner = 0;             ///< a plunging ship's id: it strikes itself, this only marks the place
    bool            m_dead = false;
};

/** @brief A sniper's sight: it turns after the pilot and fires once it has held the line. */
struct Sight
{
    int             m_owner = 0;             ///< the sniper's id
    Vector2         m_from = { 0, 0 };
    float           m_dir = 0.0f;            ///< degrees
    float           m_lock = 0.0f;           ///< 0 .. 1
    float           m_t = 0.0f;
    float           m_warn = 2.0f;           ///< seconds on the line until it fires
    float           m_turn = 32.0f;          ///< degrees a second
    float           m_width = 14.0f, m_damage = 30.0f;
    Color           m_color = { 255, 60, 60, 255 };
    bool            m_dead = false;
};

/** @brief An explosion that hurts what is near (made at the next step: hits must not spread while they are counted). */
struct Blast
{
    Vector2         m_pos = { 0, 0 };
    float           m_r = 60.0f, m_damage = 15.0f;
    int             m_by = -1;               ///< the pilot who caused it (enemies it destroys count for them)
    const EnemyDef *m_src = nullptr;
};

/**
 * @brief The colour of an enemy's lines, fields and marks.
 * @param[in] d  the enemy
 * @return its tint, else its first gun's colour
 */
Color foeColor( const EnemyDef &d );

/**
 * @brief The paths of Foes.cpp by name.
 * @param[in] name  road, plunge, shy, flow, steal, latch
 * @return PathState::m_kind, 0 (straight) for any other name
 */
int foePathKind( const std::string &name );

}   // namespace zenith
