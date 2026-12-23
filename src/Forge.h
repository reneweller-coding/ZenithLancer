/**
 * @file Forge.h
 * @brief Builds the ships, enemies and pickups from their model lines (data/models): hulls lofted along their
 *        length, wings with a profile and flaps, fins, engines with glowing nozzles, canopies, guns, rings, crystals,
 *        greebles. Round things are smooth, what bends sharply keeps its edge; every vertex also tells the lit shader
 *        (Hull.cpp) what the surface is made of, where on its part it lies and how far the next edge is, so plates,
 *        seams, worn edges and soot need no picture files. A colour's alpha carries how much it glows. A model has up
 *        to three meshes: the base, a head that turns to aim, and a part that spins.
 *
 *        Model space: x to the right, y up towards the camera, -z is the nose (a pilot's ship flies up the screen).
 *        One unit is one field unit.
 * @author Rene Weller
 */
#pragma once

#include "Data.h"

#include <raylib.h>

#include <map>
#include <string>
#include <vector>

namespace zenith
{

/** @brief What a surface is made of (the lit shader's materials, in this order). */
enum class SurfE : int
{
    PLAIN,     ///< nothing known: colour and light only
    PAINT,     ///< painted plates: seams, worn edges
    METAL,     ///< bare metal: mirrors the sky
    GLASS,     ///< a canopy
    DARK,      ///< rubber, vents, soot-black things
    GROWN,     ///< chitin and flesh: segments, veins
    CRYSTAL,   ///< facets lit from within
    ROCK,      ///< stone, ice
    LAMP,      ///< pure light
    LATTICE    ///< the hulls and plates of crystal things: small facets, glowing seams
};

/** @brief A built model. */
struct ModelMesh
{
    Mesh                 m_base = {};
    Mesh                 m_head = {};
    Mesh                 m_spin = {};
    bool                 m_hasBase = false;
    bool                 m_hasHead = false;
    bool                 m_hasSpin = false;
    Vector3              m_pivot = { 0, 0, 0 };   ///< where the head turns
    float                m_spinSpeed = 90.0f;     ///< degrees a second
    float                m_radius = 20.0f;        ///< how far it reaches from its middle
    std::vector<Vector3> m_engines;               ///< nozzles (for the exhaust)
    std::vector<Color>   m_engineColors;
    std::vector<Vector3> m_spots;                 ///< places on its upper side, well apart: where it burns when hurt
};

/** @brief The workshop of meshes: builds a model when it is first asked for and keeps it. */
class Forge
{
public:
    /** @brief Lets go of every mesh. */
    void clear();

    /**
     * @brief A model, built on first use.
     * @param[in] cat   the catalog with the model lines
     * @param[in] name  the model's name (an unknown name gets a plain stand-in)
     * @return the meshes
     */
    const ModelMesh &get( const Catalog &cat, const std::string &name );

    /**
     * @brief A model of its own making (a hull with its guns on), kept under a key.
     * @param[in] key  its key; the last few are kept
     * @return the meshes, nullptr when it has to be built (keep())
     */
    const ModelMesh *kept( const std::string &key );

    /**
     * @brief Builds a model of its own making and keeps it under a key.
     * @param[in] key  its key
     * @param[in] def  the model
     * @return the meshes
     */
    const ModelMesh &keep( const std::string &key, const ModelDef &def );

    /**
     * @brief Builds a model's meshes (without uploading them: for counting and tests).
     * @param[in] def     the model
     * @param[in] upload  send to the graphics card
     * @return the meshes
     */
    static ModelMesh build( const ModelDef &def, bool upload = true );

    /**
     * @brief How high a model's upper side is at a place.
     * @param[in]  m  the model (its base)
     * @param[in]  x  across
     * @param[in]  z  along
     * @param[out] y  the height
     * @return false where there is nothing
     */
    static bool topAt( const ModelMesh &m, float x, float z, float &y );

    /** @brief The same for bare triangles (nine numbers each). */
    static bool topAt( const float *corners, int triangles, float x, float z, float &y );

private:
    /** @brief A model kept under a key and when it was last asked for. */
    struct Kept
    {
        ModelMesh m_mesh;
        long long m_used = 0;
    };

    static void let( ModelMesh &m );

    std::map<std::string, ModelMesh> m_cache;
    std::map<std::string, Kept>      m_kept;
    long long                        m_clock = 0;
};

}   // namespace zenith
