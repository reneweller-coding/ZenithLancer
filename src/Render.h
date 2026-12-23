/**
 * @file Render.h
 * @brief Draws a World: the ground or the stars, shadows, the ships (lit facets, glowing parts, hit flashes,
 *        turning turrets, leaning into turns, scarred and smoking when hurt), the pilots' gear on their hulls, exhaust, bullets and beams as glowing sprites, explosions with
 *        sparks, smoke, debris, shock rings and their light, then bloom and the tone curve. It keeps its own
 *        particles and lights, fed from the World's events after every step.
 * @author Rene Weller
 */
#pragma once

#include "Deep.h"
#include "Fleet.h"
#include "Forge.h"
#include "Sights.h"
#include "Sim.h"
#include "Terrain.h"

#include <raylib.h>

#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace zenith
{

/** @brief A bit of light or smoke (field coordinates). */
struct Particle
{
    Vector2 m_pos = { 0, 0 }, m_vel = { 0, 0 };
    float   m_age = 0.0f, m_life = 0.5f;
    float   m_size0 = 8.0f, m_size1 = 2.0f;
    Color   m_c0 = WHITE, m_c1 = { 255, 80, 20, 0 };
    int     m_tex = 0;          ///< the sprite (Renderer's table)
    bool    m_add = true;       ///< added light; else blended (smoke)
    float   m_drag = 0.0f;
    float   m_rot = 0.0f, m_spin = 0.0f;
    float   m_stretch = 0.0f;   ///< drawn longer along its way
    bool    m_ground = false;   ///< moves with the ground
    float   m_boost = 2.0f;     ///< brightness (for the bloom)
    bool    m_fire = false;     ///< burning gas (drawFire): m_c0 holds its seed (g), its hue (b, 0 fire) and opacity (a)
};

/** @brief A pressure wave of a great blast: it bends the picture as it runs outwards. */
struct Wave
{
    Vector2 m_pos = { 0, 0 };
    float   m_age = 0.0f, m_life = 0.5f, m_size = 200.0f, m_power = 1.0f;
};

/** @brief A burning piece of what was shot down, on its way to the ground. */
struct Falling
{
    Vector2 m_pos = { 0, 0 }, m_vel = { 0, 0 };
    float   m_age = 0.0f, m_life = 0.8f, m_next = 0.0f, m_size = 1.0f;
};

/** @brief A short-lived light (explosions, muzzles). */
struct GlowLight
{
    Vector3 m_pos = { 0, 0, 0 };
    Color   m_color = WHITE;
    float   m_radius = 200.0f;
    float   m_power = 2.0f;
    float   m_age = 0.0f, m_life = 0.3f;
};

/** @brief A piece of a wreck tumbling down (3D). */
struct Debris
{
    Vector3 m_pos = { 0, 0, 0 }, m_vel = { 0, 0, 0 }, m_axis = { 0, 1, 0 };
    float   m_rot = 0.0f, m_spin = 0.0f, m_age = 0.0f, m_life = 1.0f, m_size = 3.0f;
    Color   m_color = GRAY;
};

/** @brief A hull's scars as the lit shader draws them (Hull.cpp). */
struct Harm
{
    Vector4 m_scars = { 0, 0, 8, 0 };   ///< how badly (0..1), its own number, the scars' size, 1: a burnt-out stump
    float   m_lamps = 1.0f;             ///< its lamps, flickering
    int     m_woundN = 0;
    Vector4 m_wounds[6] = {};           ///< burning places: x, z in the model's frame, radius, strength
};

/** @brief The picture of a World. */
class Renderer
{
public:
    /**
     * @brief Makes the targets for a picture size (the shaders and sprites are shared and made once).
     * @param[in] w      width in pixels
     * @param[in] h      height
     * @param[in] scale  the share of that size actually drawn (the graphics setting; present() scales it up)
     */
    void init( int w, int h, float scale = 1.0f );

    /**
     * @brief Looks at a part of the field only (the workshop's test range): a field point in the middle of the
     *        picture and half the height shown, in field units. init() shows the whole field.
     * @param[in] center  the field point in the middle
     * @param[in] halfH   half the height shown
     */
    void setView( Vector2 center, float halfH );

    /** @brief Lets go of the targets (and, for the last renderer, the shared things). */
    void shutdown();

    /**
     * @brief Sets the look for a mission (its theme's ground and light).
     * @param[in] cat    the catalog
     * @param[in] theme  the theme
     * @param[in] seed   the mission's seed
     */
    void setTheme( const Catalog &cat, const std::string &theme, uint32_t seed );

    /**
     * @brief Takes the World's events of the last step (particles, lights, shakes).
     * @param[in] w  the field
     */
    void events( const World &w );

    /**
     * @brief Moves the particles, lights and debris on (once a frame).
     * @param[in] w   the field
     * @param[in] dt  seconds since the last frame
     */
    void update( const World &w, float dt );

    /**
     * @brief Draws the World into the HDR target and through the bloom into the output target.
     * @param[in] w     the field
     * @param[in] cat   the catalog
     */
    void draw( const World &w, const Catalog &cat );

    /** @return the finished picture (draw it flipped: render textures are upside down) */
    const RenderTexture2D &output() const { return m_out; }

    /**
     * @brief Draws the finished picture to the screen.
     * @param[in] dst  where
     */
    void present( Rectangle dst ) const;

    /** @return a field point in the output picture's pixels */
    Vector2 toPixels( Vector2 field ) const;

    /** @return the field point in the picture's middle (setView) */
    Vector2 viewCenter() const { return m_center; }

    /** @return half the height shown, in field units (setView) */
    float viewHalfH() const { return m_halfH; }

    /** @return pixels per field unit (in the size given to init) */
    float pixelScale() const { return m_scale * m_up; }

    /** @return the field's rectangle in the output picture's pixels */
    Rectangle fieldRect() const;

    /** @return the picture's size (as given to init) */
    int width() const { return (int)std::lround( m_w * m_up ); }
    int height() const { return (int)std::lround( m_h * m_up ); }

    /** @brief Clears particles and lights (a new mission). */
    void reset();

    float m_shakeAmount = 1.0f;   ///< the options' screen shake (0 off)
    float m_hurt = 0.0f;          ///< the red of a hit, fading
    bool  m_showHitbox = false;   ///< draw the pilot's hit circle
    float m_time = 0.0f;
    float m_fade = 0.0f;          ///< 0 clear .. 1 black (mission start and end)
    int   m_quality = 2;          ///< 0 performance, 1 balanced, 2 quality (bloom passes, particles; the size is init's)
    int   m_bulletStyle = 0;      ///< enemy bullets: 0 as made, 1 strong, 2 for red-green, 3 for blue-yellow colour blindness
    bool  m_softFlash = false;    ///< flashes, the hit's red and explosions' light dimmed
    float m_foreAmount = 1.0f;    ///< the foreground passing over the field: 1 full, 0.5 weak, 0 off
    Color m_paint[2] = { WHITE, WHITE };      ///< each pilot's paint (the hull and sidekicks in its colour)
    float m_paintAmount[2] = { 0.0f, 0.0f };  ///< ... how much of it (0: the hull's own colours)
    /** @brief Where the ghost (the best flight of the same seed) flies: drawn when m_ghostOn. */
    Vector2 m_ghost = { 0, 0 };
    bool    m_ghostOn = false;

    static Forge s_forge;         ///< the models, shared by every renderer
    /** @brief A picture being drawn around the renderer (pictures of screens): drawn into again after draw(). */
    static RenderTexture2D *s_outer;

private:
    static constexpr int MaxGlowLights = 16;   ///< the lights a frame hands the shaders

    Matrix modelMatrix( Vector3 at, float face, float bank, float scale, float pitch ) const;
    void   drawMeshes( const ModelMesh &m, const Matrix &rest, float face, float head, Material &mat );
    void   drawModel( const ModelMesh &m, Vector3 at, float face, float bank, float scale, float flash, float head,
                      Color tint, float pitch = 0.0f );
    void   drawShadows( const World &w, const Catalog &cat );

    /** @return a pilot's hull with the gear carried on it (built when the gear changes) */
    const ModelMesh &dressed( const Player &p, const Catalog &cat ) const;

    /** @return an enemy's scars at its strength of now */
    Harm harmOf( const Enemy &e, const ModelMesh &m ) const;

    /** @return a pilot's scars: the armour's, less than an enemy's */
    Harm harmOf( const Player &p, int i ) const;

    /** @brief Draws what is left of the parts an enemy has lost: burnt stumps in their places. */
    void drawStumps( const World &w, const Catalog &cat, size_t enemy, Vector3 at );

    /** @brief The hurt ones' smoke, sparks and flames, and the plates that fly when a hull gives way. */
    void smoulder( const World &w, float dt );

    /** @brief Builds the models a mission will need at its start, so none is built in the middle of a fight. */
    void warm( const World &w );

    /** @brief One puff of smoke, a tongue of flame or a spark at a place that burns. */
    void burn( Vector2 at, Vector2 vel, float size, bool ground, int kind );

    /**
     * @brief The ground's marks into a picture the ground's shader reads: roads and yards, scorched places and the
     *        shadows of what stands on the ground.
     * @param[in] w    the world
     * @param[in] cat  the catalog (models)
     */
    void drawMarks( const World &w, const Catalog &cat );
    void   drawSprites( const World &w, const Catalog &cat );

    /** @brief The mission's mood, its landmark and the capital ships move on (once a frame). */
    void moveScene( const World &w, float dt );

    /** @brief What lives between the ground and the field: the landmark's acts, the capital ships. */
    void drawScene( const World &w );
    void sprite( int tex, Vector2 field, float size, Color c, float rot = 0.0f, float stretch = 0.0f,
                 Vector2 dir = { 0, 1 } );
    void beam( Vector2 a, Vector2 b, float width, Color c );
    void explode( Vector2 at, int size, bool ground, Color tint );

    /** @brief The burning gas of explosions, under every bullet. */
    void drawFire();

    /** @return the colour of burning gas's smoke in the light of the place */
    Vector3 smokeLight() const;

    /**
     * @brief A puff of fire that burns out into smoke.
     * @param[in] at      where (field units)
     * @param[in] vel     its way
     * @param[in] size0   its size at first
     * @param[in] size1   ... and at last
     * @param[in] life    seconds
     * @param[in] wait    seconds until it starts
     * @param[in] hue     0 fire, else the colour it burns in (0..1 round the colour wheel)
     * @param[in] ground  it stays with the ground
     */
    void puff( Vector2 at, Vector2 vel, float size0, float size1, float life, float wait, float hue, bool ground );
    void post();
    Vector3 groundPoint( Vector2 field, double scroll ) const;
    void setLights( const World &w );

    int               m_w = 0, m_h = 0;     ///< the targets' size
    float             m_up = 1.0f;        ///< init's size over the targets'
    float             m_scale = 1.0f;     ///< pixels per field unit (in the targets)
    float             m_halfH = FieldH * 0.5f;
    Vector2           m_center = { FieldW * 0.5f, FieldH * 0.5f };   ///< the field point in the picture's middle
    RenderTexture2D   m_hdr = {};
    RenderTexture2D   m_out = {};
    RenderTexture2D   m_shadow = {};          ///< what flies, cast along the sun onto the ground's plane
    Vector4           m_shadowRect = { 0, 0, 1, 1 };
    RenderTexture2D   m_marks = {};           ///< the ground's marks (drawMarks)
    Vector4           m_marksRect = { 0, 0, 1, 1 };
    /** @brief A place an explosion burned into the ground (it rides with it). */
    struct Scorch
    {
        Vector2 m_pos = { 0, 0 };   ///< field units
        float   m_r = 20.0f, m_rot = 0.0f, m_age = 0.0f;
    };
    std::vector<Scorch> m_scorch;
    Vector4           m_lightPos[MaxGlowLights] = {}, m_lightCol[MaxGlowLights] = {};
    int               m_lightN = 0;
    std::vector<std::pair<float, int>> m_lightOrder;   ///< scratch for picking the lights (kept: no allocations)
    std::vector<RenderTexture2D> m_bloom;
    Camera3D          m_cam = {};
    Terrain           m_terrain;
    /**
     * @brief The grounds of a mission: all that will come are built ahead when it begins, then each change is followed
     *        (TerrainShift.cpp).
     * @param[in] w    the World
     * @param[in] cat  the catalog
     */
    void              followGround( const World &w, const Catalog &cat );
    std::string       m_groundsOf;        ///< the mission whose grounds are ready
    bool              m_follow = true;    ///< the grounds follow the World (not: one was chosen by hand)
    std::vector<Particle>  m_parts;
    std::vector<GlowLight> m_lights;
    std::vector<Debris>    m_debris;
    std::vector<Wave>      m_waves;
    std::vector<Falling>   m_falling;
    float             m_shake = 0.0f;
    float             m_puff = 0.0f;      ///< puffs of exhaust due (sixty a second at any frame rate)
    Vector2           m_shakeOff = { 0, 0 };
    Rng               m_rng;
    double            m_scroll = 0.0;
    float             m_groundV = 0.0f;
    DeepFx            m_deep;                 ///< fire, steam and lights between the ground and the field
    Fleet             m_fleet;                ///< the capital ships there
    Sights            m_sights;               ///< what the landmark does
    bool              m_freshTheme = true;    ///< a new ground: its mood is still to be chosen
    int               m_sightShift = 0;       ///< the change of ground whose landmark is built (GroundShift::m_n)
    Vector4           m_paintNow = { 0, 0, 0, 0 };   ///< the paint of the model drawn now (the shader's "paint")
    Harm              m_harmNow;                     ///< the scars of the model drawn now
    Vector2           m_recoilNow = { 0, 0 };        ///< how far its guns are thrown back
    Vector2           m_kick[2] = {};                ///< each pilot's front and rear gun just fired (1, fading)
    std::vector<std::pair<int, int>> m_hurtBefore, m_hurtNow;   ///< the hurt enemies and how badly (by id, rising)
    size_t            m_burnTurn = 0;                ///< which of them smokes first this frame
    const LevelDef   *m_warmed = nullptr;            ///< the mission whose models are built
};

}   // namespace zenith
