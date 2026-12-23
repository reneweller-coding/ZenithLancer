/**
 * @file Fleet.h
 * @brief The capital ships between the ground and the field: patrols, convoys, ships with a load in tow and battles of
 *        two sides, by a theme's or a mission's "fleet" lines (docs/DATA.md). They are only seen: nothing hits them,
 *        they hit nothing, and the World knows nothing of them. The mission's seed plans them all at its start, so a
 *        mission always looks the same; where each of them is follows from the clock alone.
 *
 *        They must never compete with what is fought: drawn dim, greyed, hazed towards the fog, before everything that
 *        flies, their shots and fires faint.
 * @author Rene Weller
 */
#pragma once

#include "Deep.h"
#include "Forge.h"
#include "Sim.h"
#include "Terrain.h"

#include <raylib.h>

#include <string>
#include <vector>

namespace zenith
{

/** @brief What a frame hands the fleet. */
struct FleetFrame
{
    Vector3      m_camPos = { 0, 0, 0 };
    float        m_time = 0.0f;                    ///< seconds (blinking lamps, turning parts)
    unsigned int m_shadowTex = 0;                  ///< the shadows of what flies (green channel), 0: none
    Vector4      m_shadowRect = { 0, 0, 1, 1 };    ///< the world rectangle of that picture
    float        m_shadowY = 0.0f;                 ///< the plane it lies on
};

/** @brief The capital ships of a mission. */
class Fleet
{
public:
    /** @brief A new ground or mission: they are planned anew at the next update. */
    void renew() { m_planned = false; }

    /** @brief Lets go of the shader. */
    void unload();

    /**
     * @brief Moves the clock on: plans the mission's passages if need be, lets hits burn and wrecks smoke.
     * @param[in]     w      the field
     * @param[in]     land   the ground (its theme, its height)
     * @param[in]     forge  the models
     * @param[in,out] fx     fire and lights
     */
    void update( const World &w, const Terrain &land, Forge &forge, DeepFx &fx );

    /**
     * @brief Their shadows into the picture of the flying shadows (inside its pass; the red channel is the ground's).
     * @param[in] w      the field
     * @param[in] forge  the models
     * @param[in] mat    the shadow material
     */
    void drawShadows( const World &w, Forge &forge, Material &mat );

    /**
     * @brief Draws them (inside BeginMode3D, after the ground) and leaves their lights and shots with the fx.
     * @param[in]     w      the field
     * @param[in]     land   the ground: its light and air
     * @param[in]     forge  the models
     * @param[in]     f      the frame
     * @param[in,out] fx     takes the shots, lamps and engine glows
     */
    void draw( const World &w, const Terrain &land, Forge &forge, const FleetFrame &f, DeepFx &fx );

    /** @return how many are in view now (for measuring) */
    int seen() const { return m_seen; }

private:
    /** @brief One ship of a passage. */
    struct Ship
    {
        const CapitalDef *m_def = nullptr;
        int               m_team = 0;
        Vector2           m_at = { 0, 0 };       ///< on the field's plane at the passage's middle ...
        Vector2           m_vel = { 0, 0 };      ///< ... and how it passes there (field units a second)
        float             m_face = 180.0f;       ///< its heading (degrees, 0 down the screen)
        float             m_depth = 120.0f;      ///< below the field (world units)
        float             m_reach = 150.0f;      ///< half its length
        float             m_phase = 0.0f;        ///< its own random number (0..1)
        float             m_in = 0.0f, m_out = 0.0f;   ///< in view (the passage's clock)
        float             m_hurt = 1e9f;         ///< burns from then on
        float             m_dies = 1e9f;         ///< breaks then
        int               m_load = -1;           ///< what it tows
        std::vector<Vector3> m_lampAt;           ///< the model's lamps ...
        std::vector<Color>   m_lampCol;          ///< ... and their colours
    };
    /** @brief Ships that come and go together. */
    struct Passage
    {
        float             m_mid = 0.0f;          ///< the clock at its middle
        float             m_from = 0.0f, m_to = 0.0f;   ///< in view (the World's clock)
        bool              m_battle = false;
        std::vector<Ship> m_ships;
    };
    /** @brief A shot on its way. */
    struct Shot
    {
        Vector3 m_a, m_b;               ///< from, to
        float   m_t0 = 0.0f, m_t1 = 0.0f;   ///< fired, arrives (the passage's clock)
        bool    m_hits = true;
        Color   m_color = WHITE;
    };

    void    plan( const World &w, const Terrain &land, Forge &forge );
    bool    make( Passage &p, const Line &l, const World &w, Forge &forge, Rng &r );
    Vector3 place( const Ship &s, float t ) const;
    Matrix  pose( const Ship &s, float t, int half ) const;
    void    shots( const Passage &p, float t, float back, std::vector<Shot> &out ) const;
    void    meshes( const ModelMesh &m, const Matrix &at, float time, Material &mat ) const;

    std::vector<Passage> m_passages;
    std::vector<Shot>    m_shots;        ///< scratch
    bool                 m_planned = false;
    bool                 m_deep = false;    ///< planned deep below: all of the mission's grounds are space
    bool                 m_space = false;   ///< no ground below now
    float                m_open = 0.0f;     ///< how much of space's air there is (it follows m_space slowly)
    float                m_ride = 60.0f; ///< how fast the ground passes (world units a second)
    float                m_last = 0.0f;  ///< the clock at the last update
    int                  m_seen = 0;
    Shader               m_shader = {};
    Material             m_mat = {};
    bool                 m_ready = false;
    int                  m_loc[16] = {};
};

}   // namespace zenith
