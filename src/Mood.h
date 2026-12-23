/**
 * @file Mood.h
 * @brief How light and weather change on a mission's way: dusk falls, a storm draws up, ash comes down, a moon crosses
 *        the sun. A mood (data/moods.txt, docs/DATA.md "Moods") says what becomes of a theme's own light and air and
 *        when; the ground (Terrain) mixes the two by how far the mission has come.
 * @author Rene Weller
 */
#pragma once

#include "Data.h"

#include <raylib.h>

#include <string>
#include <utility>
#include <vector>

namespace zenith
{

/** @brief The light and air of a theme. */
struct Look
{
    Color   m_sky = { 8, 10, 18, 255 };          ///< what is behind everything
    Color   m_fog = { 20, 24, 40, 255 };
    float   m_fogDensity = 0.0012f;
    Vector3 m_sunDir = { -0.35f, -0.85f, -0.4f }; ///< the light's direction (pointing from the sun)
    Color   m_sunColor = { 255, 244, 228, 255 };
    float   m_sunPower = 1.25f;
    Color   m_ambUp = { 80, 90, 120, 255 };
    Color   m_ambDown = { 30, 26, 30, 255 };
    bool    m_space = false;                       ///< no ground: stars
    float   m_exposure = 1.0f;
    float   m_bloom = 0.9f;
    float   m_groundLight = 0.55f;                ///< how bright the ground is lit (it must not outshine the ships)
};

/** @brief All of a theme that a mood can change. */
struct Air
{
    Look  m_look;
    float m_clouds = 0.0f, m_lightning = 0.0f, m_windows = 0.0f, m_waves = 0.5f, m_mist = 0.0f;
    float m_stars = 1.0f, m_nebula = 1.0f, m_aurora = 0.0f;
    Color m_cloudColor = WHITE, m_mistColor = WHITE, m_nebulaA = WHITE, m_nebulaB = WHITE, m_planetColor = WHITE;
    Color m_auroraA = { 90, 255, 170, 255 }, m_auroraB = { 90, 130, 255, 255 };
};

/** @brief One change of light and weather. */
class Mood
{
public:
    /**
     * @brief The mood a mission has over a ground: its own, or one of the theme's by the mission's seed (a third of the
     *        missions have none).
     * @param[in] cat    the catalog
     * @param[in] theme  the theme's name
     * @param[in] level  the mission
     * @return its name ("" none)
     */
    static std::string choose( const Catalog &cat, const std::string &theme, const LevelDef &level );

    /**
     * @brief Reads one.
     * @param[in] b  its block (nullptr: none)
     */
    void read( const Block *b );

    /** @return whether there is one */
    bool on() const { return m_on; }

    /**
     * @brief How much of it is there.
     * @param[in] progress  how far the mission has come (0..1)
     * @return 0 the theme's own light .. 1 the mood's
     */
    float share( float progress ) const;

    /**
     * @brief The theme's air with some of the mood in it.
     * @param[in] a  the theme's own
     * @param[in] k  how much of the mood (0..1)
     * @return the mix
     */
    Air mix( const Air &a, float k ) const;

    /** @return whether it brings clouds */
    bool clouds() const { return m_clouds > 0.0f; }

    std::vector<Line> m_fore;   ///< the foreground's layers it brings ("fore" lines as in a theme)

private:
    /** @brief A colour mixed in, and by how much. */
    struct Tint
    {
        Color m_color = WHITE;
        float m_share = 0.0f;
    };
    static Tint  tint( const Line &l, size_t i, float share );
    static Color blend( Color c, const Tint &t, float k );

    bool    m_on = false;
    std::vector<std::pair<float, float>> m_curve;   ///< (progress, share)
    bool    m_turns = false;                        ///< the light comes from elsewhere
    Vector3 m_sunDir = { 0, -1, 0 };
    Tint    m_sun, m_ambUp, m_ambDown, m_sky, m_fog, m_cloud, m_mistTint, m_neb, m_planet;
    float   m_sunPower = 1.0f, m_ambient = 1.0f, m_fogTimes = 1.0f, m_ground = 1.0f, m_waves = 1.0f, m_stars = 1.0f, m_nebula = 1.0f;
    float   m_exposure = 1.0f, m_bloom = 1.0f;
    float   m_clouds = 0.0f, m_lightning = 0.0f, m_windows = 0.0f, m_mist = 0.0f, m_aurora = 0.0f;
    Color   m_auroraA = { 90, 255, 170, 255 }, m_auroraB = { 90, 130, 255, 255 };
};

/** @brief Northern lights over the clouds: slow curtains of faint light. */
class Aurora
{
public:
    /**
     * @brief Draws them (inside BeginMode3D, after the clouds).
     * @param[in] a       the air: colours and strength
     * @param[in] noise   the ground's noise picture (tileable)
     * @param[in] halfW   half the width to cover (world units)
     * @param[in] scroll  how far the ground has come
     * @param[in] time    seconds
     */
    void draw( const Air &a, const Texture2D &noise, float halfW, double scroll, float time );

private:
    Shader m_shader = {};
    int    m_locA = -1, m_locB = -1, m_locTime = -1, m_locScroll = -1, m_locPower = -1;
};

}   // namespace zenith
