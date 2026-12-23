/**
 * @file Part.h
 * @brief What makes this repository Zenith Lancer: its names, what a pilot starts with, the strongest gear. Everything
 *        else in src/ is the core that all parts share, file by file the same (tools/sync_core.py).
 * @author Rene Weller
 */
#pragma once

namespace zenith::part
{

constexpr int         Number = 1;
constexpr const char *Program = "ZenithLancer";   ///< the program and the player's folder
constexpr const char *Title = "ZENITH LANCER";
constexpr const char *Name = "Zenith Lancer";
constexpr const char *Window = "Zenith Lancer";
constexpr const char *Subtitle = "Die Lanze des Zenits";   ///< under the title
constexpr float       SubtitleSize = 34;
constexpr unsigned char SubtitleRgba[4] = { 110, 200, 255, 255 };

// A new pilot's gear.
constexpr const char *StartShip = "lancer";
constexpr const char *StartFront = "pulse";
constexpr const char *StartGen = "cell";
constexpr const char *StartShield = "veil";

// The strongest of each: the boss rush and the tests at full power.
constexpr const char *BestRear = "tailgun";
constexpr const char *BestGen = "singularity";
constexpr const char *BestShield = "halo_s";

/** The boss rush's grounds, by episode (0: before the first). */
constexpr const char *RushGrounds[] = { "space", "foundry", "ocean", "asteroid", "jungle", "corona", "e6_storm" };

}   // namespace zenith::part
