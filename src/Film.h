/**
 * @file Film.h
 * @brief The films of a part (assets/film/<name>.ivf and .ogg, tools/make_films.py): AV1 frames in an IVF file,
 *        decoded with dav1d (cmake/dav1d.cmake), the picture kept in step with the sound beside it.
 * @author Rene Weller
 */
#pragma once

#include "raylib.h"

#if ZENITH_FILM
#include <dav1d/dav1d.h>
#endif

#include <string>
#include <vector>

namespace zenith
{

/** @brief One film playing: open it, update and draw it each frame until it is over (or skipped). */
class Film
{
public:
    Film() = default;
    ~Film();
    Film( const Film & ) = delete;
    Film &operator=( const Film & ) = delete;

    /**
     * @brief Opens a film and starts it.
     * @param[in] base    the path without extension (<base>.ivf, the sound <base>.ogg, which may be missing)
     * @param[in] volume  the sound's volume 0..1
     * @return false if there is no film or it cannot be decoded (nothing to play)
     */
    bool open( const std::string &base, float volume );

    /** @brief Stops and frees everything. */
    void close();

    /**
     * @brief Moves the film on: the sound plays, the picture follows it.
     * @param[in] dt  seconds since the last call
     * @return false when the film is over
     */
    bool update( float dt );

    /**
     * @brief Draws the current picture as large as the window allows, black bars around it.
     * @param[in] w  the window's width
     * @param[in] h  the window's height
     */
    void draw( int w, int h ) const;

    /** @return whether a film is open */
    bool playing() const { return m_ctx != nullptr; }

    /** @return the pictures shown (decoded) so far */
    int frames() const { return m_shown + 1; }

    /** @return the film's pictures a second */
    float fps() const { return m_fps; }

    /**
     * @brief Whether a film exists.
     * @param[in] base  the path without extension
     * @return true if <base>.ivf is there
     */
    static bool exists( const std::string &base );

private:
    bool nextPicture();

#if ZENITH_FILM
    Dav1dContext              *m_ctx = nullptr;
    Dav1dData                  m_pending = {};    ///< a frame the decoder had no room for yet
#else
    void                      *m_ctx = nullptr;   ///< no decoder in this part: no film opens
#endif
    std::vector<unsigned char> m_file;            ///< the IVF file
    size_t                     m_pos = 32;        ///< the next frame's header in it
    int                        m_w = 0, m_h = 0;
    float                      m_fps = 25.0f;
    int                        m_shown = -1;      ///< frames shown so far - 1
    float                      m_t = 0.0f;
    bool                       m_ended = false;   ///< no more pictures
    Texture2D                  m_tex = {};
    std::vector<unsigned char> m_rgba;
    Music                      m_sound = {};
    bool                       m_hasSound = false;
};

}   // namespace zenith
