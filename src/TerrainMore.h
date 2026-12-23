/**
 * @file TerrainMore.h
 * @brief The further surfaces of the ground (data/themes*.txt "style"): each is one SurfaceKind with its shape, its
 *        shader text and what stands on it. Wild ones are in TerrainWild.cpp, grown ones in TerrainGrown.cpp,
 *        built ones in TerrainTown.cpp and TerrainWorks.cpp; the scenes of deep space in TerrainSky.cpp.
 * @author Rene Weller
 */
#pragma once

#include "TerrainBuild.h"

#include <functional>
#include <string>

namespace zenith
{

/** @brief What a surface's shape is made from. */
struct SurfaceShape
{
    float    m_relief = 40.0f;                    ///< the theme's relief
    uint32_t m_seed = 1;                          ///< the mission's seed
    float    m_form[4] = { 0.5f, 0.5f, 0.5f, 0.5f };   ///< the theme's "form": what the kind makes of it is its own
};

/** @brief A chunk's place while a surface puts its props on it. */
struct PropPlace
{
    ground::Builder                       &m_b;
    Rng                                   &m_rng;
    const SurfaceShape                    &m_shape;
    float                                  m_g0 = 0.0f;   ///< the chunk's lower end along the ground
    float                                  m_x0 = 0.0f, m_x1 = 0.0f;   ///< its sides (world x)
    Color                                  m_prop, m_low, m_mid, m_high, m_peak, m_glow, m_tree;
    float                                  m_turn = 0.0f, m_size = 1.0f;   ///< how the pattern lies ("turn", "size")
    float                                  m_wet = -1e9f;                  ///< the water's level (-1e9 none)
    float                                  m_windows = 0.0f;
    std::function<float( float, float )>   m_height;   ///< the ground's height at a world x and g

    /** @return a pattern's point in the world (x, g) */
    Vector2 world( Vector2 p ) const;
    /** @return a world point in the pattern */
    Vector2 pattern( Vector2 w ) const;
    /** @return a height above the ground as a point of the chunk */
    Vector3 at( Vector2 w, float h ) const { return { w.x, h, -( w.y - m_g0 ) }; }
    /**
     * @brief Calls f for every cell of the pattern whose middle lies in this chunk.
     * @param[in] sx,sy  a cell's sides (pattern units)
     * @param[in] f      f( ix, iy, middle in the world )
     */
    void cells( float sx, float sy, const std::function<void( int, int, Vector2 )> &f ) const;
    /** @return the middle of a cell is inside the chunk */
    bool inside( Vector2 w ) const { return w.x >= m_x0 && w.x < m_x1 && w.y >= m_g0 && w.y < m_g0 + ChunkLen; }
};

/** @brief One surface: its shape, its shader and its props. */
struct SurfaceKind
{
    const char *m_name;                                                        ///< the theme's "style"
    float ( *m_height )( float x, float g, const SurfaceShape &s );            ///< the shape in the pattern's coordinates
    const char *m_glsl;                                                        ///< land(), and fine() where it uses relief()
    void ( *m_props )( PropPlace &p );                                         ///< what stands on it (nullptr: nothing)
    bool        m_water = false;                                               ///< it paints its water itself
    bool        m_wild = false;                                                ///< among the built ones, but no one built it
    bool        m_flows = false;                                               ///< gas or plasma: no fire leaves a mark on it
};

/** @return the surface of that name (nullptr: none of these) */
const SurfaceKind *surfaceKind( const std::string &name );

/** @return whether a surface was built (Town, Works): its border is a wall */
bool isBuilt( const SurfaceKind *k );

/** @brief What all of them share in the shader: their layout, exact noises, small relief with shadows, clear water. */
extern const char *SurfaceCommonFs;
/** @brief After a surface's own text: it is laid out as the theme says and painted. */
extern const char *SurfaceGroundFs;

/** @brief The border between two grounds in the ground's shader (TerrainShift.cpp). */
extern const char *BorderFs;

/** @brief The scenes of deep space (the space themes' "scene"). */
struct SkyScene
{
    const char *m_name;
    const char *m_glsl;   ///< void scene( inout vec3 col, inout vec3 stars ): what lies before the nebula
};

/** @brief What the scenes share in the shader. */
extern const char *SkySceneFs;

/** @return the scene of that name (nullptr: none) */
const SkyScene *skyScene( const std::string &name );

// The lists of the files.
extern const SurfaceKind WildKinds[], GrownKinds[], TownKinds[], WorksKinds[];
extern const int         WildCount, GrownCount, TownCount, WorksCount;

}   // namespace zenith
