/**
 * @file Ui.h
 * @brief Drawing the interface: the font (Barlow) at any size, panels, bars, power pips, wrapped text, menu
 *        lists. Sizes are given for a 1080-line picture and scaled to the window (and the chosen text size).
 * @author Rene Weller
 */
#pragma once

#include <raylib.h>

#include <string>
#include <vector>

namespace zenith
{
namespace ui
{

/** @brief Loads the font and makes the signs (the window must be open). */
void init( const std::string &assets );

/** @brief Lets go of it. */
void shutdown();

/** @brief Sets the chosen text size (1 as made). */
void setTextSize( float s );

/** @return the chosen text size (1 as made) */
float textSize();

/** @return the scale of 1080-line sizes to the window */
float k();

/**
 * @brief The smallest size a text on the instrument boards may shrink to: 15 pixels on the Steam Deck's 800 lines,
 *        whatever text size is chosen.
 * @return the size, as text() takes it
 */
float smallest();

/** @brief Where text is anchored. */
enum class AlignE : int
{
    LEFT, CENTER, RIGHT
};

/**
 * @brief Draws text.
 * @param[in] s      the text (UTF-8)
 * @param[in] x, y   where (pixels)
 * @param[in] size   its size at 1080 lines
 * @param[in] c      the colour
 * @param[in] align  anchored left, centre or right
 * @return its width in pixels
 */
float text( const std::string &s, float x, float y, float size, Color c, AlignE align = AlignE::LEFT );

/** @brief Starts measuring the smallest text drawn (the Steam Deck check). */
void resetTextStats();

/**
 * @brief The smallest text drawn since resetTextStats().
 * @param[out] what  that text
 * @return its size in pixels (0 if nothing was drawn)
 */
float smallestText( std::string &what );

/** @return the width of a text in pixels */
float width( const std::string &s, float size );

/** @return a text's height in pixels */
float height( float size );

/**
 * @brief Breaks text into lines that fit.
 * @param[in] s      the text
 * @param[in] w      the width in pixels
 * @param[in] size   the size
 * @return the lines
 */
std::vector<std::string> wrap( const std::string &s, float w, float size );

/** @brief A glassy panel. */
void panel( Rectangle r, float alpha = 0.78f, Color edge = { 90, 170, 230, 255 } );

/** @brief A bar filled to a share. */
void bar( Rectangle r, float share, Color c, Color back = { 20, 26, 40, 220 } );

/** @brief Power pips: n of max filled. */
void pips( float x, float y, int n, int max, float size, Color on, Color off = { 40, 50, 70, 255 } );

/** @brief The signs on the instrument boards; what lies on the field as a pickup has its token's sign here too. */
enum class IconE : int
{
    SHIELD, ARMOUR, ENERGY, FRONT, REAR, LEFT, RIGHT, SPECIAL, SHIP, COIN, CHAIN, TARGET, COUNT
};

/**
 * @brief A sign.
 * @param[in] i     which
 * @param[in] x, y  its upper left corner (pixels)
 * @param[in] size  its width and height (pixels)
 * @param[in] c     the colour
 */
void icon( IconE i, float x, float y, float size, Color c );

/**
 * @brief A gauge: a bar with marks at its quarters and a bright edge where it ends.
 * @param[in] r      where
 * @param[in] share  how full (0..1)
 * @param[in] c      the colour
 */
void gauge( Rectangle r, float share, Color c );

/**
 * @brief A bar in equal parts: n of max lit (power levels).
 * @param[in] r       where
 * @param[in] n, max  lit, all
 * @param[in] on      the lit ones' colour
 */
void segments( Rectangle r, int n, int max, Color on );

/** @brief A fine line between two groups of a board, fading to the right. */
void rule( float x, float y, float w, Color c = { 90, 170, 230, 255 } );

/** @brief A selection highlight across a row. */
void highlight( Rectangle r, float t );

/** @brief The interface's colours. */
extern const Color Ink, Dim, Accent, Gold, Warn, Good;

}   // namespace ui
}   // namespace zenith
