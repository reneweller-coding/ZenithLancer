/**
 * @file Audio.h
 * @brief The sound: effects synthesised at the start (no sample files: the guns, hits, explosions, pickups, the
 *        boss siren, the menus), panned by where they happen on the field; the music, streamed from
 *        assets/music/<name>.ogg (or .mp3, .wav) with a crossfade between pieces and, where a piece has a quiet
 *        layer (<name>_low.ogg, the piece through a low pass), a fade between the two by how much happens (a filter
 *        opening as the field fills); and the voices of the story
 *        (assets/voice/<language>/<key>.ogg), with the music ducking under them. Without an audio device (--mute)
 *        every call does nothing.
 * @author Rene Weller
 */
#pragma once

#include "Sim.h"

#include <raylib.h>

#include <string>

namespace zenith
{

/** @brief The sound effects. */
enum class SfxE : int
{
    PULSE, LASER, MISSILE, PLASMA, FLAME, BEAM, SPREAD, RAIL, CHAIN,
    ENEMYSHOT, ENEMYLASER, HIT, SPARK,
    BOOM0, BOOM1, BOOM2, BOOM3,
    CREDITS, POWER, ITEM, CUBE, LIFE,
    SHIELDHIT, ARMORHIT, DIE,
    SIREN, NOVA, MODE, EMPTY,
    MOVE, OK, BACK, BUY, DENY, BLIP,
    COUNT
};

/** @brief The sound. */
class Audio
{
public:
    /**
     * @brief Synthesises the effects (the device must be open).
     * @param[in] on      false: stay silent
     * @param[in] assets  the assets folder (music)
     */
    void init( bool on, const std::string &assets );

    /** @brief Lets go of everything. */
    void shutdown();

    /**
     * @brief Plays an effect.
     * @param[in] s       the effect
     * @param[in] x       where across the field (pans it), -1 the middle
     * @param[in] volume  0..1
     * @param[in] pitch   1 as made
     */
    void play( SfxE s, float x = -1.0f, float volume = 1.0f, float pitch = 1.0f );

    /**
     * @brief Plays what the World's last step made heard.
     * @param[in] w  the field
     */
    void events( const World &w );

    /**
     * @brief Changes the music (with a crossfade); "" fades it out.
     * @param[in] name  a file in assets/music without its ending
     */
    void music( const std::string &name );
    /** @return whether there is a piece of this name in assets/music */
    bool has( const std::string &name ) const;

    /** @return the piece asked for last (music()'s name: "e1_a", "title" ...) */
    const std::string &piece() const { return m_name; }

    /** @brief Keeps the music running (every frame). */
    void update( float dt );

    /**
     * @brief How much happens: the music fades from its quiet layer (0) to the full piece (1).
     * @param[in] x  0..1 (pieces without a quiet layer always play full)
     */
    void intensity( float x ) { m_mixGoal = x < 0 ? 0 : x > 1 ? 1 : x; }

    /**
     * @brief Speaks a story text, if it has a voice; the one speaking stops.
     * @param[in] key   the story entry ("" only stops)
     * @param[in] lang  the language's folder (de, en)
     * @return whether it speaks
     */
    bool voice( const std::string &key, const std::string &lang );

    /** @return whether a voice speaks */
    bool speaking() const { return m_hasVoice; }

    /**
     * @brief Writes every effect as a WAV (to listen to them, to level them).
     * @param[in] dir  the folder
     */
    static void dump( const std::string &dir );

    float m_musicVolume = 0.7f;
    float m_effectVolume = 0.8f;
    float m_voiceVolume = 0.9f;
    bool  m_on = false;

private:
    static constexpr int Voices = 8;
    Sound       m_sounds[(int)SfxE::COUNT][Voices] = {};
    int         m_next[(int)SfxE::COUNT] = {};
    double      m_last[(int)SfxE::COUNT] = {};
    std::string m_assets;
    Music       m_music[2] = {};
    bool        m_has[2] = { false, false };
    Music       m_low[2] = {};               ///< each piece's quiet layer, running in step with it
    bool        m_hasLow[2] = { false, false };
    float       m_gain[2] = { 0, 0 };
    float       m_mix = 1.0f, m_mixGoal = 1.0f;
    int         m_cur = 0;
    std::string m_name;
    Music       m_voice = {};
    bool        m_hasVoice = false;
    float       m_duck = 1.0f;               ///< the music under a voice

    void drop( int i );
};

}   // namespace zenith
