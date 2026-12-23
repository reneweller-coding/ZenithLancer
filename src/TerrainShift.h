/**
 * @file TerrainShift.h
 * @brief A ground that gives way to another one under way, without a flash: where the border between them lies, and
 *        what the World tells the Renderer of it. The Terrain keeps both grounds while the border is in view, each
 *        drawn on its side; the World asks the same border what stands where.
 * @author Rene Weller
 */
#pragma once

#include <cstdint>
#include <string>

namespace zenith
{

/** @brief The line between two grounds, across the flight. */
struct GroundBorder
{
    /** @brief What it is made of. */
    enum class KindE : int
    {
        NONE,
        RAGGED,   ///< the one lies over the other with a torn edge
        COAST,    ///< a shore: wide bays, sand, foam
        RIVER,    ///< a river (water, or melt) winds between them
        WALL,     ///< a built edge: straight runs and corners, a wall with lamps
        MELT      ///< the one dissolves into the other over a long stretch
    };
    KindE    m_kind = KindE::NONE;
    float    m_g = 0.0f;       ///< how far along the ground its middle line lies
    uint32_t m_seed = 1;

    /** @return a kind by its name in the data (NONE: unknown) */
    static KindE kindOf( const std::string &name );

    /**
     * @param[in] x  world x
     * @param[in] g  how far along the ground
     * @return the distance to the border: negative on the old ground, positive on the new one
     */
    float distance( float x, float g ) const;

    /** @return how far it strays from its middle line */
    float reach() const;
};

/** @brief How far to both sides of a border the heights of the two grounds are drawn together (world units). */
constexpr float BorderBlend = 80.0f;

/** @brief A change of ground under way (World::m_shift): the Renderer follows it. */
struct GroundShift
{
    int          m_n = 0;           ///< counts the changes of this mission (0: none yet)
    bool         m_on = false;      ///< the border has not left the view yet
    std::string  m_from, m_to;      ///< the themes
    uint32_t     m_fromSeed = 1, m_toSeed = 1;
    GroundBorder m_border;

    /** @return the seed of a ground that comes later in a mission: the World's and the Renderer's are the same one */
    static uint32_t seedOf( uint32_t level, const std::string &theme );
};

}   // namespace zenith
