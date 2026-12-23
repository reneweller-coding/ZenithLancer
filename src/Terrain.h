/**
 * @file Terrain.h
 * @brief The world under the field: a ground scrolling by (relief, water or lava, cities, forests, plating, craters)
 *        or, out in space, layers of stars, nebulae, a distant planet and drifting rocks. Its look comes from a theme
 *        block in data/themes.txt (docs/DATA.md, "Themes"). The ground lies GroundDepth below the field; it is a
 *        smooth heightfield in chunks whose surface (rock, sand, ice, canopy, hull plating, lattice, plasma, water,
 *        lava) is painted by a shader of its own, built for the theme's style when the theme is set up. Chunks are
 *        built on a worker thread ahead of the view, so scrolling never waits for them.
 * @author Rene Weller
 */
#pragma once

#include "Data.h"
#include "Mood.h"
#include "TerrainShift.h"

#include <raylib.h>

#include <functional>
#include <future>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace zenith
{

/** @brief What the renderer hands the ground every frame: the lights it lights the ships with, the shadows. */
struct GroundFrame
{
    Vector3        m_camPos = { 0, 0, 0 };         ///< the camera (world)
    int            m_lightCount = 0;               ///< short-lived lights (explosions, muzzles, engines)
    const Vector4 *m_lightPos = nullptr;           ///< per light: world position and radius
    const Vector4 *m_lightCol = nullptr;           ///< per light: colour and power
    unsigned int   m_shadowTex = 0;                ///< what flies, cast along the sun onto a plane (0: none)
    Vector4        m_shadowRect = { 0, 0, 1, 1 };  ///< the world rectangle of that picture: x, z, width, depth
    float          m_shadowY = 0.0f;               ///< the plane's world height
    unsigned int   m_marksTex = 0;                 ///< the ground's marks (Renderer::drawMarks), 0: none
    Vector4        m_marksRect = { 0, 0, 1, 1 };   ///< their world rectangle: x, z, width, depth
};

/** @brief A place kept free and level on the ground: the mission's landmark stands there (TerrainSite.cpp). */
struct GroundSite
{
    bool  m_on = false;
    float m_x = 0.0f, m_g = 0.0f;   ///< its middle: world x, and how far along the ground
    float m_r = 0.0f;               ///< its radius (world units)
    float m_level = 0.0f;           ///< the height it is levelled to
};
struct SurfaceKind;
struct SkyScene;
namespace ground
{
class Builder;
}

/** @brief The ground or the starfield. */
class Terrain
{
public:
    /**
     * @brief Sets a theme up.
     * @param[in] cat    the catalog (themes)
     * @param[in] theme  the theme's name
     * @param[in] seed   the mission's seed (the same mission looks the same)
     * @param[in] halfW  half the width the camera sees at the field (world units)
     */
    void setup( const Catalog &cat, const std::string &theme, uint32_t seed, float halfW );

    /**
     * @brief Only the ground's shape, without meshes, shaders or textures (needs no window: the World asks it).
     * @param[in] cat    the catalog (themes)
     * @param[in] theme  the theme's name
     * @param[in] seed   the mission's seed
     * @param[in] halfW  half the width the camera sees at the field (world units)
     */
    void shape( const Catalog &cat, const std::string &theme, uint32_t seed, float halfW );

    /**
     * @brief How deep a place of the field lies under water, lava or ooze.
     * @param[in] field   field units
     * @param[in] scroll  how far the ground has come
     * @return the depth (world units), negative on dry land
     */
    float depthAt( Vector2 field, double scroll ) const;

    /**
     * @brief Whether a ground of ring bands or open decks (styles "arcs" and "decks") has nothing but space below a place.
     * @param[in] field   field units, the middle of what is to stand there
     * @param[in] r       its radius (field units)
     * @param[in] scroll  how far the ground has come
     * @return true: a building would float there
     */
    bool openAt( Vector2 field, float r, double scroll ) const;

    /**
     * @brief Looks for a place for a landmark near a stretch of the ground (after shape()).
     * @param[in] g       how far along the ground it should lie
     * @param[in] r       the radius it needs (world units)
     * @param[in] afloat  it swims: water, else dry land
     * @return the place
     */
    GroundSite findSite( float g, float r, bool afloat ) const;

    /**
     * @brief Levels the ground at a place and keeps it free (the World's and the Renderer's ground get the same one).
     * @param[in] s  the place (m_on false: none)
     */
    void setSite( const GroundSite &s );

    /** @return whether a surface of that name exists (the themes' "style") */
    static bool knowsStyle( const std::string &name );
    /** @return whether a scene of space of that name exists (the themes' "scene") */
    static bool knowsScene( const std::string &name );

    /** @brief Lets go of the meshes (programs and pictures stay for the next ground, TerrainShift.cpp). */
    void unload();

    /**
     * @brief This ground ends, or begins, at a border; near it its height meets the other's (TerrainShift.cpp).
     * @param[in] b      the border
     * @param[in] side   -1 it lies before the border, 1 beyond it, 0 there is none
     * @param[in] other  the ground on the other side (must live as long as this one asks for heights)
     */
    void setBorder( const GroundBorder &b, int side, const Terrain *other );

    /**
     * @param[in] from  a ground
     * @param[in] to    the one that follows it
     * @return what lies between the two when the data does not say
     */
    static GroundBorder::KindE borderBetween( const Terrain &from, const Terrain &to );

    /**
     * @brief Follows the World's changes of ground: sets the next one up when its border is far ahead, lets the old one
     *        go when the border has left the view. Every frame before draw.
     * @param[in] cat  the catalog (themes)
     * @param[in] s    the World's change (World::m_shift)
     */
    void follow( const Catalog &cat, const GroundShift &s );

    /**
     * @brief Builds a ground's programs and pictures ahead of time (they stay): so nothing stops when it comes.
     * @param[in] cat    the catalog (themes)
     * @param[in] theme  the theme's name
     * @param[in] seed   its seed
     * @param[in] halfW  half the width the camera sees at the field (world units)
     * @param[in] mood   the mood it will have ("" none)
     */
    static void warm( const Catalog &cat, const std::string &theme, uint32_t seed, float halfW, const std::string &mood );

    /**
     * @brief Hands over this frame's lights and shadows (before draw).
     * @param[in] f  the frame
     */
    void setFrame( const GroundFrame &f ) { m_frame = f; }

    /**
     * @brief Draws it (inside BeginMode3D). The ground, its props and the rocks use the ground's own shader with
     *        the lights from setFrame.
     * @param[in] mat     the ships' lit material (not needed by the ground any more; kept for the callers)
     * @param[in] scroll  how far the ground has come
     * @param[in] time    seconds (water, lava, plasma, blinking lights)
     */
    void draw( Material &mat, double scroll, float time );

    /**
     * @brief Draws what lies above the ground and below the field (clouds, smoke) with alpha.
     * @param[in] scroll  how far the ground has come
     * @param[in] time    seconds
     */
    void drawOver( double scroll, float time );

    /** @brief What the foreground needs of a frame. */
    struct ForeFrame
    {
        Vector2 m_center = { 0, 0 };              ///< where the camera looks (field units, the shake included)
        float   m_halfW = 0.0f, m_halfH = 0.0f;   ///< half the view at the field
        Vector2 m_pilots[2] = {};                 ///< the pilots' ships (field units)
        int     m_pilotN = 0;
        float   m_amount = 1.0f;                  ///< the options' foreground: 1 full, 0.5 weak, 0 off
        bool    m_light = false;                  ///< fewer specks (the performance graphics)
    };

    /**
     * @brief Draws what passes between the camera and the field (data/themes.txt "fore": clouds, smoke, mist,
     *        girders, rocks, dust, rain, snow) with alpha, last of the world: over the ships, under every bullet and
     *        sprite. A layer h above the field passes CamHeight / (CamHeight - h) times as fast as the field and
     *        looks that much larger; what passes over a pilot's ship thins out there.
     * @param[in] scroll  how far the ground has come
     * @param[in] time    seconds
     * @param[in] f       the camera, the pilots and the options
     */
    void drawFore( double scroll, float time, const ForeFrame &f );

    /**
     * @brief The ground's height (world y) under a world point.
     * @param[in] x       world x
     * @param[in] z       world z
     * @param[in] scroll  how far the ground has come
     * @return world y
     */
    float heightAt( float x, float z, double scroll ) const;

    /**
     * @brief The change of light and weather over this ground (after setup()).
     * @param[in] cat   the catalog
     * @param[in] name  the mood ("" none)
     * @param[in] from  the timeline now (moodFrom())
     */
    void setMood( const Catalog &cat, const std::string &name, float from = 0.0f );

    /** @return no mood has been chosen since setup() */
    bool moodless() const { return m_moodless; }

    /** @return the timeline when its mood was chosen */
    float moodFrom() const { return m_moodFrom; }

    /** @return the ground beyond the border while one is in view (nullptr: none) */
    Terrain *next() const { return m_next.get(); }

    /**
     * @brief How far the mission has come: the light and the weather follow its mood.
     * @param[in] p  0..1
     */
    void setProgress( float p );

    /** @return the light and air */
    const Look &look() const { return m_next ? m_shown : m_look; }

    /** @return the light for what flies: the mood's colours, but hardly darker than the theme's own (ships stay seen) */
    const Look &shipLook() const { return m_next ? m_shownShip : m_shipLook; }

    /** @return how much darker than for what flies it is on the ground now (1: as the theme) */
    float dusk() const { return m_next ? m_shownDusk : m_dusk; }

    /** @return the theme's name */
    const std::string &name() const { return m_name; }

    /** @return how pale the ground is of itself (the brightness of its middle colour, 0..1) */
    float tone() const { return ( m_mid.r * 0.3f + m_mid.g * 0.59f + m_mid.b * 0.11f ) / 255.0f; }

    /** @return the vertices of the meshes drawn in the last frame (for measuring) */
    int drawnVertices() const { return m_drawnVerts; }

    /** @return the meshes drawn in the last frame (for measuring) */
    int drawnMeshes() const { return m_drawnMeshes; }

    /** @brief The geometry of one chunk as indexed parts of at most 65535 vertices (built off the main thread). */
    struct Geometry
    {
        /** @brief One part (one mesh). */
        struct Part
        {
            std::vector<float>          m_pos, m_nrm, m_uv, m_uv2, m_tan;
            std::vector<unsigned char>  m_col;
            std::vector<unsigned short> m_idx;
        };
        std::vector<Part> m_parts;   ///< never more than MaxParts
    };

    static constexpr int MaxParts = 4;   ///< meshes a chunk may hold

private:
    /** @brief The surface the ground shader paints. */
    enum class StyleE : int
    {
        ROCK, SAND, ISLAND, ICE, JUNGLE, PLATING, LATTICE, CORONA, CITY, FOUNDRY, HIVE,
        // Built grounds, each with a shape of its own (TerrainMade.cpp).
        HULL, DECKS, COURT, STACKS, VAULTS, MIRRORS, WRECKS, CORE, WEAVE, SLIPS, SCRAP, CRUCIBLE,
        MORE   ///< one of the further surfaces (TerrainMore.h): m_kind says which
    };
    /** @brief What fills the ground below the water level. */
    enum class FluidE : int
    {
        NONE, WATER, LAVA, BIO
    };
    /** @brief A chunk on the GPU. */
    struct Chunk
    {
        Mesh m_mesh[MaxParts] = {};
        int  m_parts = 0;
        int  m_verts = 0;
    };

    float    rawHeight( float x, float g ) const;          ///< with the border to another ground (TerrainShift.cpp)
    float    ownHeight( float x, float g ) const;          ///< this ground's alone, with the landmark's place levelled (TerrainSite.cpp)
    float    wildHeight( float x, float g ) const;         ///< ... as the theme makes it
    float    siteMask( float x, float g ) const;           ///< 1 in the landmark's place .. 0 outside
    float    borderShare( float x, float g ) const;        ///< how much the border has of a place: 1 on it, 0 far off
    float    sideOf( float x, float g ) const;             ///< the distance to the border, positive on this ground's side
    void     setBorderUniforms( bool mask );
    void     beginShift( const Catalog &cat, const GroundShift &s );
    void     endShift();
    void     blendLight( double scroll );
    void     drawGround( double scroll, float time, bool mask );
    void     drawClouds( double scroll, float time );
    void     drawNear( double scroll, float time, const ForeFrame &f );
    void     makePictures();
    static Shader program( const std::string &key, const std::function<Shader()> &make );   ///< built once in a run
    static bool sharedPicture( int which, Texture2D &tex );
    static void sharePicture( int which, const Texture2D &tex );
    bool     claim( unsigned int program ) const;          ///< takes a shared program; true: another ground set its values
    void     disclaim() const;
    float    groundHeight( float x, float g ) const;
    float    forest( float x, float g, float raw ) const;
    float    built( float x, float g ) const;
    float    mesa( float x, float g ) const;
    float    madeHeight( float x, float g ) const;
    bool     layoutLine( const Line &l );                  ///< reads "turn", "size", "form", "scene" (TerrainLayout.cpp)
    float    laidHeight( float x, float g ) const;         ///< the made and the further shapes, turned and sized
    void     kindProps( ground::Builder &b, int k, float x0, float x1 ) const;
    void     setLayoutUniforms();
    void     setSceneUniforms( float share );              ///< the sky's, share: how much of it is there
    Geometry buildChunk( int k ) const;
    void     buildProps( Geometry &geo, int k, float x0, float x1 ) const;
    void     buildRocks( Geometry &geo, int k ) const;
    void     upload( int k, Geometry &&geo );
    void     ensureChunks( int kNeed0, int kNeed1, int kAhead );
    void     releaseChunks();
    void     makeShaders();
    void     setStaticUniforms();
    void     setFrameUniforms( float time );
    void     drawSky( float time );

    std::string           m_name;
    Look                  m_look;
    Block                 m_theme;
    uint32_t              m_seed = 1;
    float                 m_halfW = 1200.0f;   ///< half the ground's width a chunk covers
    float                 m_viewHalfW = 640.0f;   ///< half the view's width at the field
    float                 m_relief = 60.0f;
    float                 m_scale = 0.004f;
    float                 m_water = -1e9f;      ///< water / lava level (relative height), -1e9 none
    Color                 m_waterColor = { 30, 70, 110, 255 };
    float                 m_waterGlow = 0.0f;
    Color                 m_low = { 70, 60, 50, 255 }, m_mid = { 110, 96, 70, 255 }, m_high = { 150, 140, 120, 255 },
                          m_peak = { 220, 220, 225, 255 };
    Color                 m_glow = { 255, 120, 40, 255 };
    Color                 m_glow2 = { 64, 220, 255, 255 };   ///< a second glow colour (lattice circuits)
    float                 m_glowAmount = 0.0f;
    float                 m_city = 0.0f, m_trees = 0.0f, m_craters = 0.0f, m_plates = 0.0f, m_rocks = 0.0f;
    float                 m_ridge = 0.0f;
    float                 m_rivers = 0.0f, m_dunes = 0.0f, m_mesas = 0.0f, m_channels = 0.0f, m_paint = 0.0f;
    float                 m_leads = 0.0f;
    float                 m_riverWidth = 1.0f, m_riverCanyon = 0.0f;   ///< rivers: width factor, cliffs beside them
    float                 m_walls = 0.0f, m_wallWidth = 820.0f;        ///< a cave: walls' height, the corridor's width
    float                 m_crystals = 0.0f;                           ///< glowing crystals and fungi (caves)
    Color                 m_crystalA = { 64, 200, 224, 255 }, m_crystalB = { 112, 255, 144, 255 };
    float                 m_waves = 0.5f, m_windows = 0.0f, m_stars = 1.0f, m_lightning = 0.0f, m_detail = 1.0f;
    Color                 m_propColor = { 120, 120, 130, 255 };
    Color                 m_treeColor = { 40, 90, 50, 255 };
    Color                 m_paveColor = { 0, 0, 0, 0 };   ///< roads and yards (alpha 0: made from the ground's own)
    Color                 m_cloudColor = { 255, 255, 255, 255 };
    float                 m_clouds = 0.0f;
    Color                 m_mistColor = { 200, 220, 200, 255 };
    float                 m_mist = 0.0f, m_mistTop = -0.2f;
    Color                 m_planetColor = { 180, 140, 100, 255 };
    float                 m_planet[4] = { 0, 0, 0, 0 };   ///< a distant disc: radius, x and y (0..1 of the view), rings
    Color                 m_nebulaA = { 60, 30, 120, 255 }, m_nebulaB = { 20, 80, 140, 255 };
    float                 m_nebula = 1.0f;
    /** @brief What a foreground layer is made of. */
    enum class ForeE : int
    {
        CLOUD, SMOKE, MIST, GIRDER, ROCK, DUST, RAIN, SNOW
    };
    /** @brief One layer of the foreground (data/themes.txt "fore KIND AMOUNT COLOUR HEIGHT"). */
    struct Fore
    {
        ForeE m_kind = ForeE::CLOUD;
        float m_amount = 0.5f;                  ///< how much of it (0..1)
        Color m_color = { 255, 255, 255, 255 };
        float m_height = 500.0f;                ///< above the field (world units)
        bool  m_mood = false;                   ///< it comes and goes with the mood
    };
    /**
     * @param[in]  l  a "fore" line
     * @param[out] f  its layer
     * @return false when its kind is unknown
     */
    static bool readFore( const Line &l, Fore &f );
    std::vector<Fore>     m_fore;               ///< the nearest last
    Texture2D             m_puffTex = {}, m_dotTex = {}, m_rockTex = {};
    bool                  m_hasForeTex = false;
    double                m_foreScroll = 0.0;   ///< the last frame's scroll and time: the speed the streaks show
    float                 m_foreTime = -1.0f, m_foreSpeed = 0.0f;
    /** @brief The pictures of the foreground: a soft puff, a dot, a rock. */
    void makeForeTextures( uint32_t seed );
    /** @brief The clouds' and the foreground's shader. */
    void makeCloudShader();
    /** @return the theme's values a mood may change */
    Air  air() const;
    /** @brief Takes them over. */
    void setAir( const Air &a );
    Mood                  m_mood;               ///< the change of light and weather
    bool                  m_moodless = true;    ///< the Renderer has not chosen one yet
    float                 m_moodFrom = 0.0f;    ///< the timeline when it was chosen
    Air                   m_own;                ///< the theme's own light and air
    float                 m_moodShare = 0.0f;   ///< how much of the mood is there now
    Look                  m_shipLook;
    float                 m_dusk = 1.0f;
    Air                   m_now;                ///< what is there now
    /**
     * @param[in] time  seconds
     * @return the lightning in the clouds at this moment: x, z, radius, strength (0: none)
     */
    Vector4 lightningFlash( float time ) const;
    StyleE                m_style = StyleE::ROCK;
    FluidE                m_fluid = FluidE::NONE;
    GroundSite            m_site;              ///< the landmark's place
    const SurfaceKind    *m_kind = nullptr;    ///< with StyleE::MORE: the surface
    const SkyScene       *m_scene = nullptr;   ///< in space: what lies out there (nullptr: a nebula and stars)
    float                 m_turn = 0.0f, m_size = 1.0f;   ///< how the pattern lies: turned (radians), larger
    float                 m_form[4] = { 0.5f, 0.5f, 0.5f, 0.5f };   ///< what makes this one differ from the others of its kind
    std::map<int, Chunk>  m_chunks;
    std::future<Geometry> m_pending;           ///< the chunk being built off the main thread
    int                   m_pendingK = 0;
    GroundFrame           m_frame;
    Shader                m_ground = {}, m_sky = {}, m_cloud = {};
    Material              m_groundMat = {};
    bool                  m_hasShaders = false;
    Texture2D             m_noiseTex = {};
    Texture2D             m_cloudTex = {};
    bool                  m_hasCloudTex = false;
    double                m_scroll = 0.0;
    int                   m_drawnVerts = 0, m_drawnMeshes = 0;
    int                   m_loc[48] = {};       ///< the ground shader's uniforms (Terrain.cpp, GroundLocE)
    int                   m_skyLoc[16] = {};    ///< the sky's (SkyLocE)
    int                   m_cloudLoc[16] = {};  ///< the clouds' (CloudLocE)
    // A change of ground under way (TerrainShift.cpp).
    GroundBorder          m_border;
    int                   m_borderSide = 0;    ///< -1 this ground lies before the border, 1 beyond it, 0 there is none
    const Terrain        *m_other = nullptr;   ///< the ground on the border's other side
    Vector4               m_borderColor = { 0.4f, 0.4f, 0.4f, 0.0f };
    std::unique_ptr<Terrain> m_next;           ///< the ground that is coming
    int                   m_shiftN = 0;        ///< the change this one has followed (GroundShift::m_n)
    float                 m_air = 1.0f;        ///< how much of its air (clouds, foreground, sky) is there
    Look                  m_shown, m_shownShip;   ///< the light of both while a border is in view (on the ground, for what flies)
    float                 m_shownDusk = 1.0f;
};

/** @brief The length of a ground chunk (world units). */
constexpr float ChunkLen = 200.0f;

}   // namespace zenith
