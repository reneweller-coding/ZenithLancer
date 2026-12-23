/**
 * @file Hull.h
 * @brief How ships look close up: the lit shader's text (plates, seams, worn edges, soot, canopies, chitin, crystal,
 *        and the scars of a damaged hull), and the pilots' hulls with the gear they carry mounted on them.
 * @author Rene Weller
 */
#pragma once

#include "Forge.h"
#include "Sim.h"

#include <string>

namespace zenith
{

constexpr int MaxWounds = 6;   ///< the burning places a hull hands the shader

/** @return the lit vertex shader (every model of the Forge) */
const char *hullVs();

/** @return the lit fragment shader */
const char *hullFs();

/**
 * @brief How badly something is hurt, in steps: scorched below 60 % of its strength, torn below 40 %, wrecked below 20 %.
 * @param[in] share  what is left of its strength (0..1)
 * @return 0 (sound) .. 3
 */
int harmStep( float share );

/**
 * @brief The name a pilot's hull with its gear on is kept under in the Forge: the same gear, the same mesh.
 * @param[in] p  the pilot
 * @return the key
 */
std::string dressKey( const Player &p );

/**
 * @brief A pilot's hull with the gear mounted on it: the front and rear gun by their kind and level, brackets for the
 *        sidekicks, generator, shield and special. The guns the hull's own model has in front make way for the real one.
 * @param[in] hull  the hull's model
 * @param[in] bare  the same, built (to find its upper side)
 * @param[in] p     the pilot
 * @return a model of hull and gear
 */
ModelDef dressHull( const ModelDef &hull, const ModelMesh &bare, const Player &p );

}   // namespace zenith
