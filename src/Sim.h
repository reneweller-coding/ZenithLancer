/**
 * @file Sim.h
 * @brief The game itself, without pictures or sound: the field, the pilots, the enemies and their bullets, the
 *        mission's timeline. It steps 60 times a second and is the same on every machine for the same seed, so it
 *        runs headless too (the autopilot's balance runs, the tests). What the eyes and ears need it leaves as
 *        events (explosions, hits, shots) for the renderer and the sound.
 * @author Rene Weller
 */
#pragma once

#include "Data.h"
#include "Perks.h"
#include "Terrain.h"

#include <algorithm>
#include <string>
#include <memory>
#include <vector>

namespace zenith
{

/** @brief How the game is played. */
enum class ModeE : int
{
    CAMPAIGN,   ///< the full game: workshop, money, log crystals, branches
    ARCADE,     ///< lives, power-ups from the enemies, no workshop
    BOSSRUSH,   ///< the bosses one after another
    PREVIEW,    ///< the workshop's test range: one pilot, a target
    EXPEDITION  ///< a stretch of an expedition: the campaign's money, no lives, the run's refits (Perks.h)
};

/** @brief What a pilot does in a step (from the pad, the keys, the mouse or the autopilot). */
struct PlayerInput
{
    float   m_x = 0.0f, m_y = 0.0f;      ///< the stick: -1..1 (y down)
    bool    m_fire = false;              ///< the trigger held
    bool    m_focus = false;             ///< slow, precise flight
    bool    m_mode = false;              ///< pressed: the rear gun's other mode
    bool    m_special = false;           ///< pressed: the special
    bool    m_mouse = false;             ///< fly to m_target instead
    Vector2 m_target = { 0, 0 };         ///< where the mouse points (field units)
};

/** @brief Sim's messages to the renderer and the sound. */
enum class EvE : int
{
    EXPLODE,     ///< m_a: 0 small .. 3 huge; m_color
    HIT,         ///< a bullet hit an enemy
    SPARK,       ///< a bullet hit armour that does not care
    SHOT,        ///< a pilot's gun fired (m_name: its sound)
    ENEMYSHOT,   ///< an enemy fired
    PLAYERHIT,   ///< the pilot was hit (m_a: the damage, m_b: 1 if the shield took it all)
    PLAYERDIE,   ///< the pilot is gone
    PICKUP,      ///< something taken (m_name: what)
    TEXT,        ///< a radio line (m_name: the story key)
    WARN,        ///< a boss comes
    BOSSDIE,     ///< a boss is down
    MUSIC,       ///< change the music (m_name)
    LASER,       ///< an enemy laser starts (warning first)
    CHAIN,       ///< a lightning arc from m_pos to m_to
    NOVA,        ///< a special went off (m_name: its kind)
    SHAKE,       ///< the screen shakes (m_a: strength)
    MODE,        ///< the rear gun changed its mode (m_a: 1 or 2)
    THEME,       ///< the ground changes (m_name: the theme)
    BOSSSTART,   ///< a boss enters (the app keeps the field here: a lost fight restarts from it)
    EMPTY,       ///< the special has no charges left
    GRAZE        ///< an enemy bullet passed the pilot closely (m_b: the pilot)
};

/** @brief The weekly flight's rules (bits of World::m_rules). */
enum class RuleE : int
{
    DOUBLE = 1 << 0,     ///< the enemies fire twice as often
    GLASS = 1 << 1,      ///< the pilots' guns and the enemies' hits both count twice
    FAST = 1 << 2,       ///< the enemies and their bullets a third faster
    NOSHIELD = 1 << 3,   ///< no shield
    ONELIFE = 1 << 4,    ///< no lives in reserve (the app gives none)
    TOUGH = 1 << 5,      ///< the enemies hold out 60 % longer and are worth half as much again
    HASTE = 1 << 6,      ///< the chain breaks after one second instead of two
    REAR = 1 << 7        ///< the front gun is silent: the rear gun and the sidekicks fight
};

constexpr int   RuleCount = 8;       ///< the rules (bits 0 .. RuleCount - 1)
constexpr float ChainTime = 2.0f;    ///< seconds a chain of kills waits for the next kill or graze
constexpr float GrazeRange = 20.0f;  ///< how close beyond its hit circle a bullet must pass to graze the pilot

/**
 * @brief The chain's score multiplier: each kill of the chain adds a twentieth, up to five times.
 * @param[in] chain  kills in the chain
 * @return the multiplier
 */
inline float chainMult( int chain ) { return 1.0f + 0.05f * (float)std::min( std::max( chain, 0 ), 80 ); }

/** @brief One message. */
struct SimEvent
{
    EvE         m_type;
    Vector2     m_pos = { 0, 0 };
    Vector2     m_to = { 0, 0 };
    float       m_a = 0.0f, m_b = 0.0f;
    Color       m_color = WHITE;
    std::string m_name;
    bool        m_ground = false;
};

/** @brief How an enemy moves (from its path line). */
struct PathState
{
    int                  m_kind = 0;      ///< which path
    float                m_speed = 160.0f;
    float                m_amp = 80.0f, m_freq = 0.5f;
    float                m_stop = 160.0f, m_wait = 3.0f;
    float                m_dir = 0.0f, m_turn = 90.0f;
    float                m_cx = 360.0f, m_cy = 300.0f, m_r = 120.0f;
    float                m_dur = 4.0f, m_accel = 0.0f;
    int                  m_side = 1;      ///< 1 from the left, -1 from the right
    float                m_exit = 0.0f;   ///< leave direction for hover (0 down, 180 up)
    std::vector<Vector2> m_pts;           ///< spline points
    float                m_phase = 0.0f;
    bool                 m_drive = false; ///< a ground enemy that also drives (dir, speed given)
    int                  m_hops = 3;      ///< blink: jumps before it leaves; bounce: walls it comes back from
    int                  m_hop = 0;       ///< ... done so far
};

/** @brief An enemy on the field. */
struct Enemy
{
    const EnemyDef    *m_def = nullptr;
    int                m_id = 0;
    Vector2            m_pos = { 0, 0 };
    Vector2            m_vel = { 0, 0 };
    Vector2            m_base = { 0, 0 };   ///< where its path is measured from
    float              m_t = 0.0f;          ///< seconds alive
    float              m_hp = 1.0f, m_hpMax = 1.0f;
    float              m_face = 0.0f;       ///< heading in degrees (0 = down the screen)
    float              m_head = 0.0f;       ///< the turning head's heading
    float              m_bank = 0.0f;       ///< leaning into a turn (-1..1)
    float              m_flash = 0.0f;      ///< the hit's white, fading
    int                m_parent = -1;       ///< index of the enemy it is part of
    Vector2            m_off = { 0, 0 };    ///< where on the parent
    bool               m_ground = false;
    bool               m_dead = false;      ///< destroyed (counts as a kill)
    bool               m_gone = false;      ///< left the field
    bool               m_entered = false;   ///< has been on the field
    PathState          m_path;
    std::vector<float> m_fireT;             ///< each fire line's countdown
    std::vector<int>   m_fireN;             ///< volleys fired
    std::vector<int>   m_burstLeft;
    float              m_spin = 0.0f;       ///< ring/spiral turning
    float              m_hpScale = 1.0f;
    std::vector<DropDef> m_extraDrops;      ///< drops the wave added
    int                m_wave = -1;         ///< which wave (all of a wave killed: a bonus)
    float              m_lift = 0.0f;       ///< parts: drawn this far above the parent's plane
    std::string        m_faceAs;            ///< the wave's own facing (instead of the enemy's)
    float              m_rise = 0.0f;       ///< seconds still rising from the ground (launched from a pad): not hit, no fire
    bool               m_extra = false;     ///< launched from a pad: counted like a swarm flier, not in the kill ratio
    int                m_tether = 0;        ///< the id of the enemy its tether beam runs to (0: none)
    int                m_leader = 0;        ///< the id of the leader it follows in a flock (0: none)
    float              m_slot = 0.0f;       ///< its place on the leader's ring (degrees)
    FoeState           m_fs;                ///< what its traits keep (Foes.h)
};

/** @brief A beam between two enemies this step: a tether (it hurts) or a mender's line (it only shows). */
struct Bond
{
    Vector2         m_a = { 0, 0 }, m_b = { 0, 0 };
    Vector2         m_va = { 0, 0 }, m_vb = { 0, 0 };   ///< how its ends move (the autopilot looks ahead)
    bool            m_tether = true;
    float           m_damage = 0.0f;     ///< a second
    Color           m_color = WHITE;
    const EnemyDef *m_src = nullptr;
    int             m_id = 0;            ///< pieces of one line (a trail, a cable) hurt once: its enemy's id
    float           m_age = -1.0f;       ///< a trail's piece: 0 fresh .. 1 cold (-1: a beam)
    bool            m_cable = false;     ///< a balloon's cable
};

/** @brief A bullet (the pilot's or an enemy's). */
struct Bullet
{
    Vector2     m_pos = { 0, 0 };
    Vector2     m_vel = { 0, 0 };
    Vector2     m_origin = { 0, 0 };
    float       m_radius = 4.0f;
    float       m_damage = 1.0f;
    float       m_age = 0.0f, m_life = 3.0f;
    float       m_accel = 0.0f;
    float       m_home = 0.0f;       ///< degrees a second towards a target
    float       m_amp = 0.0f, m_freq = 0.0f;
    float       m_explode = 0.0f;    ///< blast radius on impact
    float       m_drag = 0.0f;
    float       m_spin = 0.0f;       ///< orbiting shots: degrees a second about the ship
    int         m_pierce = 0;        ///< enemies it passes through
    int         m_bounce = 0;        ///< walls it comes back from
    int         m_split = 0;         ///< splits into this many on impact
    int         m_sprite = 0;        ///< how it looks (Render's table)
    Color       m_color = WHITE;
    bool        m_player = false;
    int         m_owner = 0;         ///< which pilot
    int         m_lastHit = -1;      ///< the enemy it hit last (piercing shots hit each once)
    bool        m_dead = false;
    bool        m_mine = false;
    const EnemyDef *m_src = nullptr; ///< the enemy that fired it (the play log names it)
    float       m_slow = 0.0f;       ///< flame: slows to a stop
    float       m_length = 0.0f;     ///< drawn this long along its way
    float       m_phase = 0.0f;      ///< weaving shots: where in their swing they start (radians)
    bool        m_grazed = false;    ///< it has grazed a pilot (counts once)
    float       m_absorb = 0.0f;     ///< a well: swallows the enemies' bullets this close
    float       m_span = 0.0f;       ///< a tether shot: half the length of the burning line between its ends
    float       m_ripen = 0.0f;      ///< a seed: bursts into a ring of its splinters at this age
    bool        m_return = false;    ///< a boomerang: turns back to its pilot halfway
    bool        m_back = false;      ///< ... and is on its way back
    uint32_t    m_tag = 0;           ///< Motion knows it again by this; the game itself never reads it
};

/** @brief A pilot's beam this step (the renderer draws it from its muzzle up the field). */
struct BeamShot
{
    Vector2 m_from = { 0, 0 };
    float   m_width = 10.0f;
    Color   m_color = WHITE;
};

/** @brief An enemy laser beam. */
struct Laser
{
    int     m_owner = -1;            ///< the enemy
    Vector2 m_off = { 0, 0 };        ///< the muzzle on it
    float   m_dir = 0.0f;            ///< degrees
    float   m_sweep = 0.0f;          ///< degrees a second it turns
    bool    m_aim = false;
    float   m_warn = 0.8f, m_dur = 1.0f, m_width = 14.0f;
    float   m_t = 0.0f;
    float   m_damage = 30.0f;        ///< a second
    Color   m_color = { 255, 60, 80, 255 };
    bool    m_dead = false;
    Vector2 m_from = { 0, 0 };       ///< where it starts this step (for the renderer)
    uint32_t m_tag = 0;              ///< as Bullet::m_tag
};

/** @brief What lies on the field to be taken. */
enum class PickE : int
{
    CREDITS, POWER, SHIELD, ARMOR, WEAPON, REAR, SIDE, LIFE, SPECIAL, CUBE, KEY, PLAN
};

/** @brief A pickup. */
struct Pickup
{
    PickE       m_kind = PickE::CREDITS;
    Vector2     m_pos = { 0, 0 };
    Vector2     m_vel = { 0, 0 };
    int         m_value = 0;
    std::string m_item;
    float       m_t = 0.0f;
    bool        m_dead = false;
    int         m_fake = 0;         ///< no pickup at all: the id of the mimic that plays it
    uint32_t    m_tag = 0;           ///< as Bullet::m_tag
};

/** @brief A sidekick in flight. */
struct Sidekick
{
    const SidekickDef *m_def = nullptr;
    int                m_side = -1;      ///< -1 left, 1 right
    Vector2            m_pos = { 0, 0 };
    float              m_t = 0.0f;       ///< fire countdown
    int                m_ammo = 0;
    float              m_reload = 0.0f;
    float              m_charge = 0.0f;
    int                m_volley = 0;
};

/** @brief A pilot on the field. */
struct Player
{
    bool                m_active = false;
    Loadout             m_load;
    const ShipDef      *m_ship = nullptr;
    const WeaponDef    *m_front = nullptr;
    const WeaponDef    *m_rear = nullptr;
    const GeneratorDef *m_gen = nullptr;
    const ShieldDef    *m_shieldDef = nullptr;
    const SpecialDef   *m_special = nullptr;
    Sidekick            m_side[2];
    Vector2             m_pos = { FieldW * 0.5f, FieldH - 120.0f };
    Vector2             m_vel = { 0, 0 };
    float               m_armor = 20.0f, m_armorMax = 20.0f;
    float               m_shield = 0.0f;
    float               m_energy = 0.0f, m_energyMax = 1.0f;
    float               m_shieldWait = 0.0f;
    float               m_frontT = 0.0f, m_rearT = 0.0f;
    int                 m_frontVolley = 0, m_rearVolley = 0;
    int                 m_rearMode = 1;
    int                 m_charges = 0;
    float               m_invuln = 0.0f;     ///< seconds without harm (after a respawn)
    float               m_bank = 0.0f;
    bool                m_alive = true;
    float               m_dead = 0.0f;       ///< seconds since death
    int                 m_lives = 0;         ///< arcade
    long long           m_score = 0;
    int                 m_credits = 0;       ///< money taken in this mission
    bool                m_firing = false;
    bool                m_beam = false;      ///< a beam gun burns this step
    float               m_beamWidth = 0.0f;
    Color               m_beamColor = WHITE;
    std::vector<BeamShot> m_beams;           ///< every beam burning this step (guns, rear guns, sidekicks)
    float               m_barrier = 0.0f;    ///< special: seconds of the barrier
    float               m_drones = 0.0f;     ///< special: seconds of the drone swarm
    float               m_magnet = 0.0f;
    int                 m_hits = 0;          ///< hits taken this mission
    float               m_damageTaken = 0.0f;
    int                 m_chain = 0;         ///< kills in the chain (a hit breaks it, so does a pause of ChainTime)
    float               m_chainT = 0.0f;     ///< seconds the chain still waits
    int                 m_bestChain = 0;     ///< the longest chain of the mission
    int                 m_grazes = 0;        ///< bullets grazed this mission
    int                 m_jam = 0;           ///< what a jammer near it silences now (JamE bits)
    float               m_drag = 1.0f;       ///< the share of its speed left (something clings to the hull)
    float               m_shieldMax = 0.0f;  ///< what the shield holds (the shield's own, and the refits' share)

    // An expedition's refits (World::setRefits; nobody else has any).
    PerkSet             m_perks = {};
    bool                m_slowed = false;    ///< flies slowly this step
    int                 m_plates = 0;        ///< hits the sacrificial plates still take in this stretch
    float               m_sweepT = 0.0f;     ///< seconds to the next shock wave
    float               m_satT = 0.0f;       ///< seconds to the satellites' next round

    /** @return how often the ship has a refit */
    int perk( PerkE p ) const { return m_perks[(size_t)p]; }
};

/** @brief Where and by what a pilot was shot down (the play log). */
struct DeathNote
{
    int         m_pilot = 0;
    float       m_t = 0.0f;           ///< seconds into the mission
    Vector2     m_pos = { 0, 0 };
    std::string m_by;                 ///< the enemy (its name) or ""
    std::string m_how;                ///< bullet, laser, ram
    bool        m_boss = false;       ///< in a boss fight
};

/** @brief What a mission came to. */
struct Stats
{
    int                      m_spawned = 0;     ///< enemies that could be killed
    int                      m_kills = 0;
    int                      m_credits = 0;     ///< money taken
    int                      m_bossKills = 0;
    std::vector<std::string> m_cubes;           ///< log crystals found
    std::vector<std::string> m_keys;            ///< secret keys found
    std::vector<std::string> m_plans;           ///< plans found (new goods for the workshop)
    float                    m_time = 0.0f;     ///< seconds flown
    float                    m_damage = 0.0f;   ///< damage taken
    int                      m_deaths = 0;
    std::vector<DeathNote>   m_deathNotes;
    int                      m_bestChain = 0;   ///< the longest chain of kills (either pilot)
    int                      m_grazes = 0;      ///< bullets grazed (both pilots)
    int                      m_structures = 0;  ///< structures of the ground destroyed
    int                      m_swarm = 0;       ///< swarm fliers that came (not in m_spawned)
    int                      m_swarmKills = 0;  ///< ... and were shot down (not in m_kills)
};

/** @brief A set of structures standing on the ground: a theme's "structures" line. */
struct StructureSet
{
    std::vector<const EnemyDef *> m_defs;     ///< what may stand there
    float                         m_every = 0.0f;   ///< field units of ground between two groups of them
    int                           m_group = 3;      ///< at most so many in a group
    float                         m_dist = 0.0f;    ///< guns: ground still to pass before the next battery
    float                         m_due = 0.0f;     ///< the others: what is due so far (a block takes the whole ones)
    bool                          m_armed = false;  ///< they fire: batteries of their own instead of houses in a block
    bool                          m_beyond = false; ///< they belong to the ground beyond the border (World::shiftGround)
};

/** @brief What a plan on the ground is. */
enum class PlanE : int
{
    ROAD, PAD, ROUND
};

/** @brief A road or a paved place, moving down with the ground (World::planBlock makes them, the Renderer draws them). */
struct GroundPlan
{
    PlanE   m_kind = PlanE::ROAD;
    Vector2 m_at = { 0, 0 };     ///< its middle (field units)
    Vector2 m_half = { 0, 0 };   ///< half its length and width
    float   m_turn = 0.0f;       ///< degrees
};

/** @brief How a world builds: streets and yards, grown rings, ships and jetties, or one here and one there. */
enum class SettleE : int
{
    TOWN, COLONY, FLEET, LOOSE
};

/** @brief The field and all on it. */
class World
{
public:
    /**
     * @brief Sets a mission up.
     * @param[in] cat         the catalog
     * @param[in] level       the mission (nullptr for the test range)
     * @param[in] mode        how it is played
     * @param[in] difficulty  the difficulty's index
     * @param[in] seed        the random seed
     */
    void begin( const Catalog *cat, const LevelDef *level, ModeE mode, int difficulty, uint32_t seed );

    /**
     * @brief Puts a pilot on the field.
     * @param[in] i      0 or 1
     * @param[in] load   the gear
     * @param[in] lives  arcade lives (0 in the campaign)
     */
    void addPlayer( int i, const Loadout &load, int lives );

    /** @brief Fits a pilot's gear anew (arcade power-ups) keeping armour and position. */
    void refit( int i );

    /**
     * @brief New Game+: the enemies tougher, faster and harder hitting with every round finished (after begin()).
     * @param[in] plus  the rounds finished before (0: the first round, nothing changes)
     */
    void setPlus( int plus );

    /**
     * @brief The weekly flight's rules (after begin(), before addPlayer()).
     * @param[in] rules  RuleE bits
     */
    void setRules( int rules );

    /**
     * @brief An expedition's refits and the armour a pilot comes with (after addPlayer()).
     * @param[in] i      0 or 1
     * @param[in] perks  the refits
     * @param[in] armor  the armour left of the hull's (0..1)
     */
    void setRefits( int i, const PerkSet &perks, float armor );

    /** @return whether the pilots earn credits here (the campaign and the expedition) */
    bool earning() const { return m_mode == ModeE::CAMPAIGN || m_mode == ModeE::EXPEDITION; }

    /** @return whether a rule holds */
    bool rule( RuleE r ) const { return ( m_rules & (int)r ) != 0; }

    /** @return seconds a chain waits for the next kill */
    float chainTime() const { return rule( RuleE::HASTE ) ? 1.0f : ChainTime; }

    /**
     * @brief One step (1/60 s).
     * @param[in] in  the two pilots' input
     */
    void step( const PlayerInput in[2] );

    /**
     * @brief Puts an enemy on the field (missions, the test range, the spawn pattern).
     * @param[in] def     what
     * @param[in] pos     where
     * @param[in] path    its path line (nullptr: the enemy's own)
     * @param[in] parent  the enemy it belongs to (-1 none)
     * @return its index
     */
    int spawn( const EnemyDef *def, Vector2 pos, const Line *path, int parent = -1 );

    /** @return whether the mission is over (won) */
    bool finished() const { return m_finished; }
    /** @return whether all pilots are out (lost) */
    bool failed() const { return m_failed; }
    /** @return the boss on the field (-1 none) */
    int boss() const;

    /**
     * @brief Whether a phaser is faded out of reach now (shots pass, it neither rams nor fires).
     * @param[in] e  the enemy
     * @return true while faded
     */
    bool phased( const Enemy &e ) const;

    // The enemies' traits (Foes.cpp).

    /**
     * @brief Whether an enemy is out of reach now: faded, dived or clinging to a ship.
     * @param[in] e  the enemy
     * @return true while no shot reaches it and it rams nobody
     */
    bool out( const Enemy &e ) const;

    /**
     * @brief Whether an enemy's own guns are silent now (out of reach, asleep, one part of a gathering ...).
     * @param[in] e  the enemy
     * @return true while it does not fire
     */
    bool quiet( const Enemy &e ) const;

    /**
     * @brief An enemy by its id.
     * @param[in] id  Enemy::m_id
     * @return its index, -1 when it is gone from the list
     */
    int byId( int id ) const;

    std::vector<Strike>  m_strikes;            ///< shells and bombs on their way, places marked
    std::vector<Sight>   m_sights;             ///< snipers' sights
    std::vector<Blast>   m_blasts;             ///< explosions that reach out at the next step
    int                  m_domes = 0;          ///< enemies with a dome on the field

    const Catalog       *m_cat = nullptr;
    const LevelDef      *m_level = nullptr;
    ModeE                m_mode = ModeE::CAMPAIGN;
    int                  m_diffIndex = 2;
    int                  m_plus = 0;           ///< New Game+ (setPlus)
    int                  m_rules = 0;          ///< the weekly flight's rules (setRules)
    std::vector<StructureSet> m_structSets;    ///< what stands on the ground now (setStructures)
    std::vector<GroundPlan> m_plans;           ///< the roads and yards of the ground the field shows
    SettleE              m_settle = SettleE::TOWN;
    std::shared_ptr<const Terrain> m_land;     ///< the shape of the ground (where its water is)
    float                m_planTop = -60.0f;   ///< the upper end of the last block (field units, it rides with the ground)
    const EnemyDef      *m_sight = nullptr;    ///< the landmark of this stretch (nullptr: none, or it stands already)
    GroundSite           m_site;               ///< its place (the renderer levels its ground there too)
    std::map<std::string, const EnemyDef *> m_sightOf;   ///< each ground's landmark in this mission (planSights)
    float                m_roadX = 0.0f;       ///< the road through the blocks
    // A change of ground under way (Settle.cpp): the border comes down the field, each side is built as its own.
    GroundShift          m_shift;              ///< what the Renderer follows
    std::string          m_ground;             ///< the theme of the ground flown over (before the border)
    uint32_t             m_groundSeed = 1;
    std::shared_ptr<const Terrain> m_landNext; ///< the ground beyond the border (nullptr: none is coming)
    const EnemyDef      *m_sightNext = nullptr;   ///< its landmark ...
    GroundSite           m_siteNext;           ///< ... and its place
    SettleE              m_settleNext = SettleE::TOWN;
    float                m_roadNext = 0.0f;
    bool                 m_beyond = false;     ///< the acting side: m_settle and m_roadX are those beyond the border
    bool                 m_planBeyond = false; ///< the blocks planned now lie beyond it
    std::vector<std::pair<std::string, GroundBorder::KindE>> m_shiftWait;   ///< changes due while one is on
    Rng                  m_srng;               ///< their own random numbers (the enemies' stay as they were)
    const EpisodeDef    *m_swarmEp = nullptr;  ///< whose swarm fliers come between the waves (none: no swarm)
    float                m_swarmT = 0.0f;      ///< seconds to the next squad
    DifficultyDef        m_diff;
    Rng                  m_rng;
    float                m_clock = 0.0f;       ///< seconds since the start
    float                m_time = 0.0f;        ///< the timeline (stands while a boss holds it)
    size_t               m_next = 0;           ///< the next event
    bool                 m_hold = false;       ///< a boss holds the timeline
    float                m_scroll = 60.0f;     ///< the ground's speed now
    float                m_scrollGoal = 60.0f;
    double               m_scrollPos = 0.0;    ///< how far the ground has come (world units)
    float                m_slow = 1.0f;        ///< the special's slowed time (1: none)
    float                m_slowT = 0.0f;
    std::vector<Enemy>   m_enemies;
    std::vector<Bullet>  m_bullets;
    std::vector<Laser>   m_lasers;
    std::vector<Bond>    m_bonds;              ///< tethers and menders' lines this step (moveBonds)
    std::vector<std::pair<int, int>> m_tetherOpen;   ///< (wave, id): a tether member still waiting for its partner
    struct Split
    {
        const EnemyDef *m_def = nullptr;
        Vector2         m_pos = { 0, 0 };
        int             m_n = 0;
    };
    std::vector<Split>   m_splits;             ///< what destroyed splitters break into (made after the step's hits)
    /** @brief What a kill sets off through the pilot's refits: a lightning arc or a blast. */
    struct Aftershock
    {
        Vector2 m_pos = { 0, 0 };
        float   m_strength = 0.0f;   ///< the hit points of what was shot down
        int     m_owner = 0;
    };
    std::vector<Aftershock> m_aftershocks;     ///< (done after the step's hits: the list of enemies must not change under them)
    bool                 m_shaking = false;    ///< they are being done: what they kill sets off nothing more
    float                m_fightT = 0.0f;      ///< seconds a boss has held the timeline (wearBosses)
    float                m_shotMul = 1.0f;     ///< the damage of the shots being fired, through the refits
    int                  m_shotPierce = 0;     ///< ... and the enemies more they pass
    std::vector<Pickup>  m_pickups;
    Player               m_players[2];
    std::vector<SimEvent> m_events;            ///< this step's messages (cleared at the next step)
    Stats                m_stats;
    std::string          m_music;
    std::string          m_bossTitle;
    std::string          m_bossTitleEn;
    float                m_bossShown = 0.0f;   ///< the boss bar's fill (0..1)
    float                m_endT = -1.0f;       ///< counting down to the end
    bool                 m_finished = false;
    bool                 m_failed = false;
    int                  m_nextId = 1;
    int                  m_waves = 0;
    std::vector<int>     m_waveLeft;           ///< enemies of each wave still alive and unkilled
    std::vector<int>     m_waveKilled;
    std::vector<int>     m_waveSize;
    int                  m_powerKills = 0;     ///< arcade: kills since the last power-up
    bool                 m_noTimeline = false; ///< the test range: no events
    bool                 m_immortal = false;   ///< balance runs: the pilot cannot die (damage is still counted)
    bool                 m_holdLast = false;   ///< the boss that held the timeline is gone: the end follows

    /** @brief An enemy waiting to enter (a column's later ships). */
    struct Pending
    {
        float                m_t = 0.0f;   ///< when (m_clock)
        const EnemyDef      *m_def = nullptr;
        Vector2              m_pos = { 0, 0 };
        Line                 m_path;
        int                  m_wave = -1;
        float                m_hp = 1.0f;
        std::vector<DropDef> m_drops;
        float                m_rise = 0.0f;   ///< rises from the ground first (launched from a pad)
        bool                 m_extra = false;   ///< launched, called: not in the kill ratio
    };
    std::vector<Pending>  m_pending;
    std::vector<std::pair<float, size_t>> m_free;   ///< events a boss does not hold: (clock, index)
    std::vector<char>     m_freeDone;              ///< ... marked so the timeline skips them
    std::vector<Bullet>   m_born;              ///< bullets made while others are moved (joined after the step)
    std::vector<DropDef>  m_waveDrop;          ///< what a wave leaves when all of it is killed
    std::vector<Vector2>  m_waveLast;          ///< where its last one died
    std::vector<int>      m_waveBonus;         ///< credits for all of it (-1: by its size)
    std::vector<char>     m_shut;              ///< enemies whose shield holds while their parts live (this step)

    /** @brief Marks the shielded bodies whose parts still live (m_shut). */
    void markShut();

    /**
     * @brief Turns an enemy and carries its parts along (the archive's models; no step needed).
     * @param[in] idx   the enemy
     * @param[in] face  its heading (degrees, 0 = down the screen)
     */
    void turn( int idx, float face );

    /**
     * @brief The ground's structures for a theme: its "structures" line (data/themes.txt), none where it has none.
     * @param[in] theme  the theme's name
     * @param[in] fill   also stand them all over the field now (a mission's start: its first picture is built up)
     */
    void setStructures( const std::string &theme, bool fill = false );

private:
    void runTimeline();
    void runEvent( const LevelEvent &ev );
    void spawnWave( const Line &p, bool ground );

    /** @brief The ground moves on: its plans, and what comes at its upper edge (Settle.cpp). */
    void moveGround();
    /**
     * @brief The ground changes under way: the next one begins at a border beyond what is in view and built up.
     * @param[in] theme  the next ground's theme
     * @param[in] kind   what the border is made of (NONE: it follows from the two grounds)
     */
    void shiftGround( const std::string &theme, GroundBorder::KindE kind );
    /** @brief The border's part of a step: once it has left the view the old ground is gone. */
    void moveBorder();
    /**
     * @brief Reads how a theme builds and what (setStructures, shiftGround).
     * @param[in]  theme   the theme
     * @param[in]  beyond  its sets belong to the ground beyond the border
     * @param[out] settle  how it builds
     */
    void readStructures( const std::string &theme, bool beyond, SettleE &settle );
    /**
     * @brief Lets one side of the border act: its way of building and its road.
     * @param[in] beyond  the side beyond it
     */
    void actFor( bool beyond );
    /** @return the field y of a place along the ground (world units) */
    float groundY( float g ) const { return FieldH * 0.5f + (float)( m_scrollPos - (double)g ) * GroundFactor; }

    /** @brief Blocks planned until the ground above the field is built up. */
    void planGround();

    /** @brief The next stretch of ground: a street, a yard, a depot, a colony, a harbour, open country or the landmark's. */
    void planBlock();

    /** @brief Says at a mission's start which landmark stands on which of its grounds (m_sightOf). */
    void planSights();

    /**
     * @brief Looks for a place for a ground's landmark, at the middle of the stretch flown over it.
     * @param[in]     theme  the ground
     * @param[in,out] land   its shape (levelled there)
     * @param[in]     border where the ground begins, for one that comes under way (0: it is there from the start)
     * @param[out]    sight  the landmark (nullptr: none, or too short a stretch)
     * @param[out]    site   its place
     */
    void chooseSight( const std::string &theme, Terrain &land, float border, const EnemyDef *&sight, GroundSite &site );

    /**
     * @param[in] site  a landmark's place
     * @return its middle (field units; it rides with the ground)
     */
    Vector2 sightAt( const GroundSite &site ) const;

    /**
     * @brief The landmark takes its place: its paving and the roads to it, then itself.
     * @param[in] bottom  the block's lower end (field units)
     */
    void standSight( float bottom );

    /**
     * @brief Stands a structure on the ground where it fits: inside the field, off the road, clear of the others.
     * @param[in] d        the structure
     * @param[in] at       where (field units)
     * @param[in] face     its turn (degrees)
     * @param[in] offRoad  keep the road through the block free
     * @param[in] deck     it stands on a yard or a jetty: water below is no hindrance
     * @return its index, -1 when there is no room
     */
    int stand( const EnemyDef *d, Vector2 at, float face, bool offRoad, bool deck = false );

    /**
     * @brief A battery of the ground's guns.
     * @param[in] s  the armed set
     * @param[in] y  where (field units)
     */
    void spawnGuns( StructureSet &s, float y );

    void spawnSwarm();
    void movePlayer( int i, const PlayerInput &in );
    void firePlayer( int i, const PlayerInput &in );
    void fireShots( int i, const std::vector<ShotDef> &shots, int level, int maxLevel, int mode, int volley,
                    Vector2 from, float baseDir, bool sidekick, const Sidekick *sk );
    void useSpecial( int i );
    void moveSidekicks( int i, const PlayerInput &in );
    void moveEnemies();

    /** @brief The tethers' beams and the menders' mending (m_bonds), after the enemies moved. */
    void moveBonds();

    /** @brief The pieces of destroyed splitters (m_splits) take the field. */
    void spawnSplits();

    void moveEnemy( Enemy &e );

    // Foes.cpp: the hooks of the enemies' traits.
    void foeSpawned( int idx );                   ///< what it brings along (segments, a winch, a gathering, a disguise)
    bool foeStill( Enemy &e );                    ///< a mimic asleep moves with the ground; true when it was one
    void foePath( Enemy &e, float dt );           ///< the paths of Foes.cpp
    bool foePass( Enemy &e );                     ///< a guard whose ship is down takes the next; false when there is none
    void moveFoes();                              ///< the traits' step, after the enemies moved
    void foeStep( int idx );                      ///< ... of one enemy
    bool foeFire( int idx, const FireDef &fd, Vector2 at, int pilot );   ///< fire patterns mortar, bomb, snipe
    float foePace( const FireDef &fd ) const;     ///< how much faster this difficulty fires it (bombs that burn on: never)
    bool foeHit( int idx, float &dmg, int owner, Vector2 at );           ///< false: the hit does nothing
    bool foeReflect( Enemy &e, const Bullet &b, Vector2 at );            ///< a mirror throws a shot back
    void foeKilled( int idx, int owner );         ///< blasts, chains, a thief's loot, a worm's next tail
    void foeBurst( int idx );                     ///< it goes off by itself
    void makeExtra( Enemy &e );                   ///< not in the kill ratio, a fifth of its worth
    int  bring( const EnemyDef *d, Vector2 at, bool extra );              ///< spawns by its own path
    void launch( const EnemyDef *d, Vector2 at, float wait );             ///< joins after `wait` seconds, extra
    void foeBullet( const EnemyDef *src, Vector2 at, float dir, float speed, float damage, int sprite, Color c );

    void fireEnemy( int idx );
    void enemyBullet( const Enemy &e, const FireDef &f, Vector2 at, float dir, float speed );
    void moveBullets();
    void moveLasers();
    void movePickups();
    void collide();
    void hitEnemy( int idx, float dmg, int owner, Vector2 at );

    /** @brief The refits' arcs and blasts of this step's kills (m_aftershocks). */
    void aftershocks();

    /** @brief An expedition's boss that holds out too long against what the cards gave burns out, a little a step. */
    void wearBosses();

    /** @brief The enemies' bullets within reach of a place vanish. */
    void sweepBullets( Vector2 at, float reach );

    /** @return the refits' share in the damage of a pilot's shots fired now (1: none) */
    float gunMul( const Player &p ) const;

    /** @brief The satellites' next round (a refit): shots that circle the ship. */
    void fireSatellites( int i );
    void killEnemy( int idx, int owner );
    void hurtPlayer( int i, float dmg, Vector2 at, const EnemyDef *by = nullptr, const char *how = "bullet" );
    void revive( Player &p );
    void drop( const Enemy &e, const DropDef &d );
    void dropAt( PickE k, Vector2 at, int value, const std::string &item );
    void take( int i, Pickup &p );
    void compact();
    void emit( EvE t, Vector2 at, float a = 0, float b = 0, const std::string &name = "", Color c = WHITE );
    int  nearestEnemy( Vector2 from, float range, int skip = -1 ) const;
    int  nearestPlayer( Vector2 from ) const;
    Vector2 worldPos( const Enemy &e, Vector2 off ) const;
};

/**
 * @brief The autopilot: flies a pilot about, keeps firing, dodges bullets and lasers, takes pickups.
 * @param[in] w  the field
 * @param[in] i  the pilot
 * @return its input
 */
PlayerInput autopilot( const World &w, int i );

/**
 * @brief How much the autopilot wants an enemy's traits in front of its guns (Foes.cpp).
 * @param[in] w  the field
 * @param[in] e  the enemy
 * @return added to its distance: less is better, 1e9 not at all
 */
float foeWorth( const World &w, const Enemy &e );

/**
 * @brief Where to stand against an enemy's traits: past a mirror, near a lens, inside a dome.
 * @param[in]     w     the field
 * @param[in]     e     the target
 * @param[in]     p     the pilot
 * @param[in,out] goal  where the autopilot flies
 */
void foeGoal( const World &w, const Enemy &e, const Player &p, Vector2 &goal );

/**
 * @brief The danger of the traits at a place: marked ground, sights, blasts, lights.
 * @param[in] w   the field
 * @param[in] at  the place
 * @param[in] t   seconds from now
 * @return as the autopilot counts bullets
 */
float foeDanger( const World &w, Vector2 at, float t );

/** @return whether something clings to a pilot's hull (to be shaken off) */
bool foeClings( const World &w, int pilot );

/**
 * @brief A path's number by its name.
 * @param[in] name  as in the data files
 * @return PathState::m_kind
 */
int pathOf( const std::string &name );

/** @brief A mission flown by the autopilot. */
struct SimResult
{
    std::string m_level;
    bool        m_won = false;
    float       m_time = 0.0f;
    int         m_kills = 0, m_spawned = 0, m_credits = 0;
    float       m_damage = 0.0f;
    int         m_deaths = 0;
    float       m_bossTime = 0.0f;   ///< seconds the bosses held the timeline
    int         m_cubes = 0, m_keys = 0, m_plans = 0;   ///< what was picked up
    int         m_swarm = 0, m_swarmKills = 0;          ///< swarm fliers that came, shot down
    int         m_structures = 0;                       ///< structures of the ground destroyed
    float       m_firstDeath = -1.0f;   ///< seconds to the first death (-1: none)
    float       m_timeline = 0.0f;      ///< how far the timeline came (it stands while a boss holds it)
    int         m_bosses = 0;           ///< bosses destroyed
    std::string m_stuck;                ///< not won in time: the boss still on the field ("" none)
    std::string m_killer;               ///< lost: what brought the pilot down last, and how ("" none)
};

/**
 * @brief Flies a mission headless with the autopilot (balance and tests).
 * @param[in] cat         the catalog
 * @param[in] level       the mission
 * @param[in] difficulty  the difficulty
 * @param[in] load        the gear
 * @param[in] seed        the seed
 * @param[in] immortal    the pilot cannot die (to measure a whole mission)
 * @param[in] mode        the rules (arcade: lives, power-ups from the enemies)
 * @param[in] lives       arcade lives in reserve (as addPlayer)
 * @return what happened
 */
SimResult simulate( const Catalog &cat, const LevelDef &level, int difficulty, const Loadout &load, uint32_t seed,
                    bool immortal, ModeE mode = ModeE::CAMPAIGN, int lives = 0 );

/**
 * @brief The boss rush's mission: the great bosses (each episode's _05, _09 and _10 missions) one after another,
 *        each episode over its own ground.
 * @param[in] cat  the catalog
 * @return the mission (name "bossrush")
 */
LevelDef bossRush( const Catalog &cat );

/**
 * @brief The gear a player has bought by the middle of an episode (docs/DESIGN.md's prices against the credits an
 *        episode earns): the autopilot's balance runs and the practice flights fly with it.
 * @param[in] cat      the catalog
 * @param[in] episode  the episode (1..5)
 * @return the gear
 */
Loadout midLoadout( const Catalog &cat, int episode );

/** @return the sprite index of a bullet kind name (orb, needle, big ...) */
int spriteOf( const std::string &name );

}   // namespace zenith
