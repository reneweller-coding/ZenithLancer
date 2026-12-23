/**
 * @file Perks.h
 * @brief The expedition's refits ("Umbauten"): what a pilot's ship gains for the rest of a run. Each is a rule of the
 *        simulation, so they live in the code beside it and not in a data file: a line of data could name a refit, but
 *        not make one; src/ is the same in every part, so a refit names no gun, ship or enemy; and the replays'
 *        checksum of the data stays what it was. This table holds what the cards show, Sim.cpp what they do (every
 *        place asks Player::perk(), without refits the simulation is the same to the bit).
 * @author Rene Weller
 */
#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace zenith
{

/** @brief The refits (the order is the save files' only through their names). */
enum class PerkE : int
{
    // Stock: solid work, most of them more than once.
    CALIBRATED,   ///< every gun hits harder
    COOLANT,      ///< the guns need less energy
    REARLOAD,     ///< the rear gun hits much harder
    WINGMEN,      ///< the sidekicks fire faster
    TRACTOR,      ///< pickups come from afar
    SALVAGE,      ///< more credits
    PLATING,      ///< more armour
    CAPACITOR,    ///< the shield holds more
    QUICKSHIELD,  ///< the shield comes back sooner
    // Custom: they change how the ship fights.
    PIERCE,       ///< the front gun's shots pass one enemy more
    ARC,          ///< a kill sends a lightning arc to the next enemy
    SACRIFICE,    ///< the first hit of a stretch does nothing
    PATCH,        ///< credits picked up mend the hull
    HAIRLINE,     ///< grazes charge the shield and the generator
    VOLATILE,     ///< what is shot down blows up what is near it
    STEADY,       ///< slow flight: the guns hit harder
    FEVER,        ///< the longer the chain, the harder the guns hit
    SPARE,        ///< more charges for the special
    BIGGAME,      ///< bosses and their parts take more
    SHOCKWAVE,    ///< a hit on the armour sweeps the bullets around the ship away
    LASTSTAND,    ///< with little armour left the guns hit much harder
    // Prototypes: one of a kind.
    SECONDLIFE,   ///< shot down once, the ship flies on
    REBOUND,      ///< what the shield takes flies back
    ECHO,         ///< every third volley of the front gun is fired twice
    SATELLITES,   ///< three satellites circle the ship, swallow bullets and ram enemies
    COUNT
};

constexpr int PerkCount = (int)PerkE::COUNT;   ///< how many there are

/** @brief How often a pilot has each refit. */
using PerkSet = std::array<uint8_t, PerkCount>;

/** @brief What a refit needs on the ship to be of any use. */
enum class PerkNeedE : int
{
    NONE, REAR, SIDEKICK, SPECIAL, SHIELD,
    ENERGY   ///< guns and shield that want more than the generator gives
};

/** @brief A refit as the cards show it. */
struct PerkDef
{
    PerkE       m_id;
    const char *m_name;     ///< its name in save files and replays
    int         m_rarity;   ///< 0 stock, 1 custom, 2 prototype
    int         m_max;      ///< how often a pilot can have it
    PerkNeedE   m_need;
    const char *m_title;    ///< German; T() gives the English
    const char *m_desc;
};

/**
 * @brief A refit's entry in the table.
 * @param[in] id  the refit
 * @return its entry
 */
const PerkDef &perkDef( PerkE id );

/**
 * @brief A pilot's refits as text, for save files and replays.
 * @param[in] s  the refits
 * @return "pierce:2,arc:1" ("-" for none)
 */
std::string perkText( const PerkSet &s );

/**
 * @brief Reads what perkText() wrote (unknown names are left out, counts held to what a refit allows).
 * @param[in] text  the text
 * @return the refits
 */
PerkSet readPerks( const std::string &text );

/** @return how many refits a set holds in all */
int perkTotal( const PerkSet &s );

}   // namespace zenith
