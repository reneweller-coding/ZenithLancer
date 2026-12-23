/**
 * @file Deep.h
 * @brief Fire, smoke, steam and dim lights between the ground and the field: what the capital ships (Fleet.h) and the
 *        landmarks (Sights.h) give off. They live in the world, not on the field: drawn before everything that flies,
 *        hidden by what lies above them, passing with the ground, and never as bright as a bullet.
 * @author Rene Weller
 */
#pragma once

#include "Util.h"

#include <raylib.h>

#include <vector>

namespace zenith
{

/** @brief The renderer's pictures and shaders the deep things are drawn with. */
struct DeepTools
{
    Texture2D m_noise = {};       ///< burning gas is made of it
    Texture2D m_soft = {};        ///< a soft round spot
    Texture2D m_streak = {};      ///< a soft line
    Texture2D m_ring = {};        ///< a thin ring
    Texture2D m_smoke = {};       ///< a lump of smoke
    Vector3   m_light = { 0.2f, 0.2f, 0.2f };   ///< the smoke's colour in the light of the place
    Vector3   m_day = { 1.0f, 1.0f, 1.0f };     ///< the light that falls on steam (1: white stays white)
};

/** @brief The particles between the ground and the field, in world coordinates. */
class DeepFx
{
public:
    /** @brief Lets go of all of them. */
    void clear();

    /** @brief Lets go of the shader. */
    void unload();

    /**
     * @brief Moves them on.
     * @param[in] dt    seconds
     * @param[in] ride  how fast the ground passes (world units a second)
     */
    void update( float dt, float ride );

    /**
     * @brief A puff of fire that burns out into smoke.
     * @param[in] at     where (world)
     * @param[in] vel    its way over the ground
     * @param[in] size0  its size at first
     * @param[in] size1  ... and at last
     * @param[in] life   seconds
     * @param[in] wait   seconds until it starts
     * @param[in] hue    0 fire, else the colour it burns in (0..1 round the colour wheel)
     * @param[in] alpha  its opacity
     */
    void fire( Vector3 at, Vector3 vel, float size0, float size1, float life, float wait, float hue, float alpha );

    /**
     * @brief A puff of steam or smoke that spreads and thins out.
     * @param[in] at     where (world)
     * @param[in] vel    its way over the ground
     * @param[in] size0  its size at first
     * @param[in] size1  ... and at last
     * @param[in] life   seconds
     * @param[in] c      its colour and opacity
     */
    void steam( Vector3 at, Vector3 vel, float size0, float size1, float life, Color c );

    /** @brief A spot of light for this frame. @param[in] at where @param[in] size how large @param[in] c colour, strength */
    void glow( Vector3 at, float size, Color c ) { m_glows.push_back( { at, at, size, c, 0 } ); }

    /** @brief A line of light for this frame. */
    void line( Vector3 a, Vector3 b, float width, Color c ) { m_glows.push_back( { a, b, width, c, 1 } ); }

    /** @brief A flat ring of light for this frame. */
    void ring( Vector3 at, float r, Color c ) { m_glows.push_back( { at, at, r * 2.0f, c, 2 } ); }

    /**
     * @brief Draws them (inside BeginMode3D, before what flies); the lights of the frame are used up.
     * @param[in] t  pictures and shaders
     */
    void draw( const DeepTools &t );

    Rng m_rng;   ///< their looks (nothing of the game depends on it)

private:
    /** @brief One puff. */
    struct Puff
    {
        Vector3 m_pos, m_vel;
        float   m_age = 0.0f, m_life = 1.0f, m_size0 = 10.0f, m_size1 = 20.0f, m_rot = 0.0f, m_spin = 0.0f;
        Color   m_c = WHITE;       ///< fire: seed (g), hue (b), opacity (a); steam: its colour
        bool    m_fire = false;
    };
    /** @brief One light of this frame. */
    struct Glow
    {
        Vector3 m_a, m_b;
        float   m_size = 10.0f;
        Color   m_c = WHITE;
        int     m_kind = 0;        ///< 0 spot, 1 line, 2 ring
    };
    Shader            m_fire = {};
    int               m_locLight = -1;
    std::vector<Puff> m_puffs;
    std::vector<Glow> m_glows;
};

}   // namespace zenith
