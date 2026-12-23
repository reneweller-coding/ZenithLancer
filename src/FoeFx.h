/**
 * @file FoeFx.h
 * @brief The picture of the enemies' traits (Foes.h): sights, marked places, fields, cables, burning wakes, the light of
 *        an open bay. The Renderer lends its brush; everything is drawn from the World as it is, nothing is kept.
 * @author Rene Weller
 */
#pragma once

#include "Sim.h"

#include <functional>

namespace zenith
{

/** @brief The Renderer's sprites and beams, as the traits' picture needs them. */
struct FoeBrush
{
    /** @brief The sprites by name; the Renderer fills in its table's numbers. */
    int m_soft = 0, m_core = 0, m_ring = 0, m_streak = 0, m_spark = 0, m_smoke = 0, m_shard = 0, m_hex = 0, m_coin = 0, m_bracket = 0;

    std::function<void( float )>                                                 m_boost;   ///< brightness of what follows
    std::function<void( int, Vector2, float, Color, float, float, Vector2 )>     m_sprite;  ///< as Renderer::sprite
    std::function<void( Vector2, Vector2, float, Color )>                        m_beam;    ///< as Renderer::beam
};

/**
 * @brief The dark parts under the light: the ground of fields and marks, dust and foam (blended).
 * @param[in] w     the field
 * @param[in] time  the picture's clock
 * @param[in] b     the brush
 */
void foeFxUnder( const World &w, float time, const FoeBrush &b );

/**
 * @brief The light: lines, rings, lamps (added).
 * @param[in] w     the field
 * @param[in] time  the picture's clock
 * @param[in] b     the brush
 */
void foeFx( const World &w, float time, const FoeBrush &b );

/** @brief How an enemy's model is drawn now. */
struct FoeDress
{
    const EnemyDef *m_def = nullptr;   ///< whose model (a mimic asleep wears another's)
    float           m_scale = 1.0f;    ///< its size against the model's own
    float           m_down = 0.0f;     ///< 0 in its place .. 1 all the way down (dived)
    bool            m_hide = false;    ///< not at all
};

/** @return how an enemy's model is drawn now */
FoeDress foeDress( const Enemy &e );

}   // namespace zenith
