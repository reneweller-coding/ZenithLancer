/**
 * @file AppHud.cpp
 * @brief The mission's instruments: two boards of gauges in the panels beside the field, the speaker of a radio call
 *        large in the left one, the boss with the mission in the right one, the glow at the field's edge when the
 *        armour is nearly gone; on a window as narrow as the field a thin strip over it.
 *
 *        Where what stands: the left upper corner holds the ship's gear, below it speaks the radio. The right upper
 *        corner holds the mission (or the boss), the right lower one, beside the ship, score, shield, armour and
 *        energy. For two pilots each has a panel of their own with all of theirs, the first the left, the second the
 *        right one; radio and mission lie below. The field itself stays free.
 * @author Rene Weller
 */
#include "App.h"

#include "Lang.h"
#include "Ui.h"

#include <raylib.h>

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

using ui::AlignE;
using ui::IconE;

const Color ShieldC = { 90, 170, 255, 255 };
const Color ArmourC = { 120, 230, 140, 255 };
const Color EnergyC = { 255, 220, 90, 255 };
const Color FrontC = { 120, 210, 255, 255 };
const Color RearC = { 255, 190, 90, 255 };
const Color SideC = { 150, 245, 225, 255 };
const Color SpecialC = { 200, 160, 255, 255 };
const Color ChainC = { 255, 120, 220, 255 };
const Color GhostC = { 150, 215, 255, 255 };
const Color BossC = { 255, 150, 130, 255 };

constexpr float LowArmour = 0.3f;      ///< below this share the board warns
constexpr float Typing = 70.0f;        ///< letters of a call a second
constexpr float CallTime = 6.5f;       ///< a call stays at least this long
constexpr float CallFade = 0.35f;      ///< ... of which it takes so long to leave

/** @return a colour with its opacity scaled */
Color faded( Color c, float a ) { return { c.r, c.g, c.b, (unsigned char)( c.a * clampf( a, 0, 1 ) ) }; }

/** @return the first n letters of a UTF-8 text */
std::string letters( const std::string &s, int n )
{
    size_t i = 0;
    while ( i < s.size() && n-- > 0 )
    {
        ++i;
        while ( i < s.size() && ( (unsigned char)s[i] & 0xc0 ) == 0x80 ) ++i;
    }
    return s.substr( 0, i );
}

/** @return how many letters a UTF-8 text has */
int countLetters( const std::string &s )
{
    return (int)std::count_if( s.begin(), s.end(), []( char c ) { return ( (unsigned char)c & 0xc0 ) != 0x80; } );
}

/**
 * @brief Text broken into lines that all fit: a word too long for the panel is divided, before a consonant that a
 *        vowel follows (where German and English words mostly part).
 * @param[in] s     the text
 * @param[in] w     the width (pixels)
 * @param[in] size  the size
 * @param[out] cut  whether a word had to be divided
 * @return the lines
 */
std::vector<std::string> linesOf( const std::string &s, float w, float size, bool &cut )
{
    std::vector<std::string> out;
    cut = false;
    for ( std::string l : ui::wrap( s, w, size ) )
    {
        while ( ui::width( l, size ) > w && countLetters( l ) > 4 )
        {
            int n = countLetters( l ) - 1;
            while ( n > 2 && ui::width( letters( l, n ) + "-", size ) > w ) --n;
            auto vowel = []( char c ) { return (unsigned char)c >= 0x80 || std::string( "aeiouyAEIOUY" ).find( c ) != std::string::npos; };
            for ( int m = n; m > n / 2; --m )
            {
                size_t at = letters( l, m ).size();
                if ( at + 1 < l.size() && !vowel( l[at] ) && vowel( l[at + 1] ) )
                {
                    n = m;
                    break;
                }
            }
            std::string head = letters( l, n );
            out.push_back( head + "-" );
            l = l.substr( head.size() );
            cut = true;
        }
        out.push_back( l );
    }
    return out;
}

/**
 * @brief A board being written from top to bottom: measured first, drawn then (the same code does both).
 */
struct Board
{
    float m_x = 0, m_y = 0, m_w = 0;   ///< where the next row goes, how wide it is (pixels)
    float m_k = 1.0f;                  ///< pixels a unit of the 1080 lines
    float m_shrink = 1.0f;             ///< the texts' size, made smaller where a board would not fit
    float m_alpha = 1.0f;
    bool  m_draw = false;
    bool  m_tight = false;             ///< everything of a pilot on one board (two pilots)

    /** @return a text size after shrinking, never too small to read */
    float size( float s ) const { return std::max( s * m_shrink, ui::smallest() ); }

    /** @return the height of a line of text in pixels */
    float line( float s ) const { return ui::height( size( s ) ) * 1.12f; }

    /** @brief A gap. @param[in] units  of the 1080 lines */
    void gap( float units ) { m_y += units * m_k; }

    /**
     * @brief A text no wider than its room: smaller if it must be, cut off at the last resort.
     * @return its width in pixels
     */
    float text( const std::string &s0, float x, float y, float w, float s, Color c, AlignE align = AlignE::LEFT ) const
    {
        std::string t = T( s0 );
        float       want = size( s ), have = ui::width( t, want );
        if ( have > w ) want = std::max( ui::smallest(), want * w / have * 0.995f );
        if ( ui::width( t, want ) > w )
        {
            int n = countLetters( t );
            while ( n > 1 && ui::width( letters( t, n ) + "…", want ) > w ) --n;
            t = letters( t, n ) + "…";
        }
        if ( m_draw ) ui::text( t, x, y + ( ui::height( size( s ) ) - ui::height( want ) ) * 0.6f, want, faded( c, m_alpha ), align );
        return ui::width( t, want );
    }

    /** @return the width of the signs' column */
    float column() const { return ( m_tight ? 32.0f : 38.0f ) * m_k; }

    /** @brief A sign in its column, in the middle of a row h pixels high. */
    void sign( IconE i, float h, Color c, float units = 24.0f ) const
    {
        float s = std::floor( units * m_k );
        if ( m_draw ) ui::icon( i, m_x + ( column() - 10 * m_k - s ) * 0.5f, m_y + ( h - s ) * 0.5f, s, faded( c, m_alpha ) );
    }

    /** @brief The line between two groups. */
    void rule()
    {
        gap( m_tight ? 8 : 10 );
        if ( m_draw ) ui::rule( m_x, m_y, m_w );
        gap( m_tight ? 12 : 13 );
    }
};

/** @brief A pilot's facts that the World does not know. */
struct Told
{
    int         m_idx = 0;             ///< which pilot
    bool        m_two = false;         ///< two pilots fly
    bool        m_money = false;       ///< the campaign: credits, not lives
    std::string m_score, m_credits, m_gain, m_ghost;   ///< written out ("" no ghost)
    float       m_chainTime = 1.0f;
    float       m_t = 0.0f;            ///< seconds, for what pulses
    Color       m_warn = RED;          ///< the warning's colour
    bool        m_soft = false;        ///< flashes dimmed
};

/** @return the share of the armour left */
float armour( const Player &p ) { return p.m_armor / std::max( 1.0f, p.m_armorMax ); }

/** @return whether a pilot's board warns: the armour nearly gone, the ship still flying */
bool inDanger( const Player &p ) { return p.m_active && p.m_alive && armour( p ) < LowArmour; }

/** @return the warning's pulse (0..1): once a second, quicker the less armour is left; a slow swell when flashes are dimmed */
float pulse( const Told &t, const Player &p )
{
    if ( t.m_soft ) return 0.75f + 0.25f * std::sin( t.m_t * 3.0f );
    float rate = armour( p ) < LowArmour * 0.5f ? 11.0f : 7.0f;
    return 0.6f + 0.4f * std::sin( t.m_t * rate );
}

// ------------------------------------------------------------------------------------------------ the groups

/** @brief A gun, a sidekick or the special: its sign, its name, below it whatever fills up. */
void gearRow( Board &b, IconE sign, Color c, const std::string &name, const std::string &mode, int level, float fill, int charges )
{
    const float top = b.m_y, x = b.m_x + b.column(), w = b.m_w - b.column();
    const bool  bar = level >= 0 || fill >= 0.0f || charges >= 0;
    float       h = b.line( 22 );
    // The rear gun's mode on the same line, or below when both are too long for it.
    const bool below = !mode.empty() && ui::width( name, b.size( 22 ) ) + ui::width( mode, b.size( 20 ) ) + 12 * b.m_k > w;
    if ( below ) h += b.line( 20 );
    b.sign( sign, h + ( bar ? 14 * b.m_k : 0 ), c );
    b.text( name, x, top, w, 22, ui::Ink );
    if ( !mode.empty() && !below ) b.text( mode, x + w, top + b.line( 22 ) - b.line( 20 ), w, 20, ui::Dim, AlignE::RIGHT );
    if ( below ) b.text( mode, x, top + b.line( 22 ), w, 20, ui::Dim );
    b.m_y = top + h;
    if ( bar )
    {
        b.gap( 2 );
        if ( b.m_draw && level >= 0 ) ui::segments( { x, std::floor( b.m_y ), w, std::floor( 9 * b.m_k ) }, level, 11, faded( c, b.m_alpha ) );
        if ( b.m_draw && level < 0 && fill >= 0.0f ) ui::bar( { x, std::floor( b.m_y ), w, std::floor( 7 * b.m_k ) }, fill, faded( c, b.m_alpha ) );
        if ( b.m_draw && charges >= 0 )
            for ( int i = 0; i < std::min( charges, 12 ); ++i )
                ui::icon( IconE::SPECIAL, x + i * 21 * b.m_k, b.m_y - 4 * b.m_k, std::floor( 18 * b.m_k ), faded( c, b.m_alpha ) );
        b.gap( 9 );
    }
    b.gap( b.m_tight ? 7 : 12 );
}

/** @brief What a ship carries. */
void gear( Board &b, const Player &p )
{
    if ( p.m_front ) gearRow( b, IconE::FRONT, FrontC, L( p.m_front->m_title, p.m_front->m_titleEn ), "", p.m_load.m_frontLv, -1.0f, -1 );
    if ( p.m_rear )
    {
        std::string mode;
        if ( p.m_rear->m_modes > 1 )
            mode = p.m_rearMode == 1 ? L( p.m_rear->m_mode1, p.m_rear->m_mode1En ) : L( p.m_rear->m_mode2, p.m_rear->m_mode2En );
        gearRow( b, IconE::REAR, RearC, L( p.m_rear->m_title, p.m_rear->m_titleEn ), mode, p.m_load.m_rearLv, -1.0f, -1 );
    }
    for ( int s = 0; s < 2; ++s )
    {
        const Sidekick &k = p.m_side[s];
        if ( !k.m_def ) continue;
        float fill = k.m_def->m_ammo > 0 ? k.m_ammo / (float)k.m_def->m_ammo : k.m_def->m_charge > 0 ? k.m_charge / k.m_def->m_charge : -1.0f;
        gearRow( b, s == 0 ? IconE::LEFT : IconE::RIGHT, SideC, L( k.m_def->m_title, k.m_def->m_titleEn ), "", -1, fill, -1 );
    }
    if ( p.m_special )
        gearRow( b, IconE::SPECIAL, SpecialC, L( p.m_special->m_title, p.m_special->m_titleEn ), "", -1, -1.0f, std::max( 0, p.m_charges ) );
}

/** @brief The ship's name (for two: whose it is). */
void shipName( Board &b, const Player &p, const Told &t )
{
    const float h = b.line( 26 );
    const Color c = t.m_two && t.m_idx == 1 ? ui::Gold : ui::Accent;
    float       x = b.m_x + b.column();
    b.sign( IconE::SHIP, h, c, 26 );
    if ( t.m_two ) x += b.text( tf( "PILOT %d", t.m_idx + 1 ), x, b.m_y + b.line( 26 ) - b.line( 22 ), b.m_w * 0.4f, 22, c ) + 14 * b.m_k;
    const std::string name = p.m_ship ? L( p.m_ship->m_title, p.m_ship->m_titleEn ) : "";
    // A long name takes a line of its own.
    if ( t.m_two && ui::width( name, ui::smallest() ) > b.m_x + b.m_w - x )
    {
        x = b.m_x + b.column();
        b.m_y += h;
    }
    b.text( name, x, b.m_y, b.m_x + b.m_w - x, 26, WHITE );
    b.m_y += h;
}

/** @brief Score, chain, the ghost's score, money or lives. */
void score( Board &b, const Player &p, const Told &t )
{
    const float right = b.m_x + b.m_w;
    float       h = b.line( b.m_tight ? 30 : 36 ), used = b.text( "PUNKTE", b.m_x, b.m_y + ( h - b.line( 20 ) ) * 0.7f, b.m_w * 0.45f, 20, ui::Dim );
    b.text( t.m_score, right, b.m_y, b.m_w - used - 12 * b.m_k, b.m_tight ? 30 : 36, WHITE, AlignE::RIGHT );
    b.m_y += h;
    if ( !t.m_ghost.empty() )
    {
        used = b.text( "GEIST", b.m_x, b.m_y, b.m_w * 0.45f, 20, GhostC );
        b.text( t.m_ghost, right, b.m_y, b.m_w - used - 12 * b.m_k, 22, GhostC, AlignE::RIGHT );
        b.m_y += b.line( 22 );
    }
    // The chain: its length, its multiplier, the time it still waits. The row stays when there is none.
    b.gap( 5 );
    const bool on = p.m_chain > 1;
    h = b.line( 22 );
    b.sign( IconE::CHAIN, h, on ? ChainC : Color{ 74, 88, 112, 255 }, 26 );
    const float x = b.m_x + b.column(), w = b.m_w - b.column();
    used = b.text( on ? tf( "KETTE %d", p.m_chain ) : std::string( "KETTE" ), x, b.m_y, w * 0.62f, 20, on ? ChainC : ui::Dim );
    if ( on ) b.text( tf( "x%.2f", chainMult( p.m_chain ) ), right, b.m_y - ( b.line( 26 ) - h ) * 0.7f, w - used - 8 * b.m_k, 26, ChainC, AlignE::RIGHT );
    b.m_y += h;
    b.gap( 2 );
    if ( b.m_draw ) ui::bar( { x, std::floor( b.m_y ), w, std::floor( 5 * b.m_k ) }, on ? p.m_chainT / t.m_chainTime : 0.0f, ChainC );
    b.gap( b.m_tight ? 12 : 16 );
    if ( t.m_money )
    {
        h = b.line( 26 );
        b.sign( IconE::COIN, h, ui::Gold, 26 );
        used = b.text( t.m_credits, x, b.m_y, w * 0.62f, 26, ui::Gold );
        b.text( t.m_gain, right, b.m_y + ( h - b.line( 20 ) ) * 0.7f, w - used - 8 * b.m_k, 20, ui::Gold, AlignE::RIGHT );
        b.m_y += h;
    }
    else
    {
        // The ship flown and those in reserve.
        h = std::floor( 28 * b.m_k );
        int n = p.m_lives + ( p.m_alive ? 1 : 0 );
        for ( int l = 0; b.m_draw && l < std::min( n, 9 ); ++l )
            ui::icon( IconE::SHIP, b.m_x + 2 * b.m_k + l * 31 * b.m_k, b.m_y + 2 * b.m_k, std::floor( 24 * b.m_k ), faded( FrontC, b.m_alpha ) );
        b.m_y += h;
    }
}

/** @brief Shield, armour, energy: what decides whether the pilot comes home, the largest gauges of all. */
void vitals( Board &b, const Player &p, const Told &t )
{
    const bool  low = inDanger( p );
    const float beat = low ? pulse( t, p ) : 0.0f;
    auto        row = [&]( IconE i, const char *name, float share, Color c, bool warns ) {
        const float x = b.m_x + b.column(), w = b.m_w - b.column(), g = std::floor( ( b.m_tight ? 17 : 22 ) * b.m_k );
        const float h = b.m_tight ? g : b.line( 20 ) + 2 * b.m_k + g;
        if ( warns && b.m_draw )
        {
            // The row in danger: lit from behind, its gauge in the warning's colour.
            DrawRectangleRec( { b.m_x - 8 * b.m_k, b.m_y - 5 * b.m_k, b.m_w + 16 * b.m_k, h + 10 * b.m_k }, faded( t.m_warn, 0.16f + 0.26f * beat ) );
            c = mixColor( t.m_warn, WHITE, 0.35f * beat );
        }
        b.sign( i, h, c, b.m_tight ? 21 : 28 );
        if ( !b.m_tight )
        {
            b.text( name, x, b.m_y, w, 20, warns ? c : ui::Dim );
            b.m_y += b.line( 20 ) + 2 * b.m_k;
        }
        if ( b.m_draw ) ui::gauge( { x, std::floor( b.m_y ), w, g }, share, c );
        b.m_y += g;
        b.gap( b.m_tight ? 9 : 14 );
    };
    row( IconE::SHIELD, "SCHILD", p.m_shield / std::max( 1.0f, p.m_shieldMax ), ShieldC, false );
    row( IconE::ARMOUR, "PANZERUNG", armour( p ), ArmourC, low );
    row( IconE::ENERGY, "GENERATOR", p.m_energy / std::max( 1.0f, p.m_energyMax ), EnergyC, false );
    b.gap( b.m_tight ? -9 : -14 );
}

/**
 * @brief Writes a board into its corner of a panel: measured, its texts shrunk until it fits, framed, drawn.
 * @param[in] x, w    the panel's left edge and width (pixels)
 * @param[in] top     the board's upper edge; or
 * @param[in] bottom  ... its lower one (the other is negative)
 * @param[in] most    the greatest height it may take
 * @param[in] tight   all of a pilot on one board
 * @param[in] edge    the frame's colour
 * @param[in] fill    writes the rows
 * @return the board's rectangle
 */
template <typename F>
Rectangle board( float x, float w, float top, float bottom, float most, bool tight, Color edge, F fill )
{
    const float k = ui::k(), pad = 16 * k;
    Board       b;
    b.m_k = k;
    b.m_tight = tight;
    float h = 0;
    for ( float s = 1.0f; s > 0.45f; s -= 0.04f )
    {
        b.m_shrink = s;
        b.m_x = x + pad;
        b.m_y = 0;
        b.m_w = w - 2 * pad;
        fill( b );
        h = b.m_y + 2 * pad;
        if ( h <= most || b.size( 20 ) <= ui::smallest() * 1.001f ) break;
    }
    Rectangle r = { std::floor( x ), std::floor( top >= 0 ? top : bottom - h ), std::floor( w ), std::ceil( h ) };
    ui::panel( r, 0.68f, edge );
    b.m_y = r.y + pad;
    b.m_draw = true;
    fill( b );
    return r;
}

/** @brief The glow of danger at the field's edge, outside it: seen without looking. */
void edgeGlow( float x, float dir, float width, Color c, float a )
{
    const int H = GetScreenHeight(), w = (int)width;
    Color     in = faded( c, a ), out = faded( c, 0 );
    if ( dir < 0 ) DrawRectangleGradientH( (int)x - w, 0, w, H, out, in );
    else DrawRectangleGradientH( (int)x, 0, w, H, in, out );
}

}   // namespace

float App::callTime() const
{
    // As long as it takes to read beside a fight (the voice, where there is one, holds it longer).
    return std::max( CallTime, 2.5f + countLetters( m_radio ) / 16.0f );
}

void App::radioPanel( Rectangle room )
{
    const float k = ui::k(), pad = 16 * k, w = room.width - 2 * pad;
    const Texture2D *face = portrait( m_radioFrom );
    // The largest text that leaves a face of some size above it; worked out once a call.
    std::string key = m_radio + "|" + std::to_string( (int)room.width ) + "x" + std::to_string( (int)room.height ) + "|" + std::to_string( ui::textSize() );
    if ( key != m_radioKey )
    {
        m_radioKey = key;
        const float least = face ? 120 * k : 0.0f, most = face ? std::min( w, 300 * k ) : 0.0f;
        // Smaller, too, when that spares a word its division; one too long at any size is divided anyway.
        bool never = false;
        linesOf( m_radio, w, ui::smallest(), never );
        for ( float s = 24.0f;; s -= 0.5f )
        {
            m_radioSize = std::max( s, ui::smallest() );
            bool cut = false;
            m_radioLines = linesOf( m_radio, w, m_radioSize, cut );
            float text = 12 * k + ui::height( 22 ) * 1.2f + m_radioLines.size() * ui::height( m_radioSize ) * 1.2f;
            float left = room.height - 2 * pad - text;
            m_radioFace = clampf( left, 0.0f, most );
            if ( ( left >= least && ( !cut || never ) ) || s <= ui::smallest() ) break;
        }
        if ( m_radioFace < 60 * k ) m_radioFace = 0.0f;
        // At least five lines of room: the face keeps its place from call to call.
        m_radioH = 2 * pad + m_radioFace + 12 * k + ui::height( 22 ) * 1.2f + std::max( m_radioLines.size(), (size_t)5 ) * ui::height( m_radioSize ) * 1.2f;
        m_radioH = std::min( m_radioH, room.height );
    }
    // In and out: the board slides from the screen's edge, the picture opens from its middle line.
    float in = clampf( std::min( m_radioT / 0.3f, ( callTime() - m_radioT ) / CallFade ), 0.0f, 1.0f );
    in = in * in * ( 3.0f - 2.0f * in );
    Rectangle r = { room.x - ( 1.0f - in ) * 60 * k, std::floor( room.y + room.height - m_radioH ), room.width, m_radioH };
    ui::panel( r, 0.72f * in, faded( { 90, 200, 255, 255 }, in ) );
    float x = r.x + pad, y = r.y + pad;
    if ( face && m_radioFace > 0 )
    {
        float     s = std::floor( m_radioFace ), open = std::max( 2.0f, s * in );
        float     px = std::floor( r.x + ( r.width - s ) * 0.5f ), py = std::floor( y + ( s - open ) * 0.5f );
        Rectangle src = { 0, face->height * ( 1.0f - in ) * 0.5f, (float)face->width, face->height * in };
        DrawTexturePro( *face, src, { px, py, s, open }, { 0, 0 }, 0, faded( WHITE, in ) );
        // Bars at the sides where the board is wider than the face, so that it reads as a screen.
        DrawRectangleLinesEx( { px, py, s, open }, std::max( 1.0f, 2 * k ), { 90, 200, 255, (unsigned char)( 170 * in ) } );
        if ( px - x > 8 * k )
            for ( float bx : { x, px + s + 8 * k } )
                DrawRectangleRec( { bx, py, px - x - 8 * k, open }, { 90, 200, 255, (unsigned char)( 22 * in ) } );
        y += s;
    }
    y += 12 * k;
    Board b;
    b.m_draw = true;
    b.m_k = k;
    b.m_alpha = in;
    b.text( m_radioFrom, x, y, w, 22, ui::Gold );
    y += ui::height( 22 ) * 1.2f;
    int typed = (int)( m_radioT * Typing );
    for ( const std::string &line : m_radioLines )
    {
        if ( typed <= 0 ) break;
        // Broken into lines as a whole and shown letter by letter: no word jumps to the next line while it is typed.
        ui::text( letters( line, typed ), x, y, m_radioSize, faded( ui::Ink, in ) );
        typed -= countLetters( line ) + 1;
        y += ui::height( m_radioSize ) * 1.2f;
    }
}

float App::radioStrip( Rectangle f, float y )
{
    // Over the field, where there is no room beside it: at its top, where the pilot rarely flies, and see-through.
    const float k = ui::k(), a = clampf( std::min( m_radioT * 4.0f, ( callTime() - m_radioT ) * 2.0f ), 0.0f, 1.0f );
    const Texture2D *face = portrait( m_radioFrom );
    const float ps = face ? 92 * k : 0.0f, x = f.x + 14 * k, w = f.width - 28 * k, tx = x + ps + ( face ? 22 : 14 ) * k;
    const float size = std::max( 22.0f, ui::smallest() ), lineH = ui::height( size ) * 1.15f;
    bool cut = false;
    std::vector<std::string> lines = linesOf( m_radio, x + w - 14 * k - tx, size, cut );
    float h = std::max( ps + 16 * k, ui::height( 20 ) * 1.2f + lines.size() * lineH + 24 * k );
    DrawRectangleRec( { x, y, w, h }, { 4, 10, 20, (unsigned char)( 135 * a ) } );
    DrawRectangleRec( { x, y, std::max( 2.0f, 3 * k ), h }, { 90, 200, 255, (unsigned char)( 200 * a ) } );
    if ( face )
        DrawTexturePro( *face, { 0, 0, (float)face->width, (float)face->height }, { x + 10 * k, y + 8 * k, ps, ps }, { 0, 0 }, 0,
                        { 255, 255, 255, (unsigned char)( 215 * a ) } );
    ui::text( m_radioFrom, tx, y + 8 * k, 20, faded( ui::Gold, a ) );
    int   typed = (int)( m_radioT * Typing );
    float ty = y + 8 * k + ui::height( 20 ) * 1.2f;
    for ( const std::string &line : lines )
    {
        if ( typed <= 0 ) break;
        ui::text( letters( line, typed ), tx, ty, size, faded( WHITE, a ) );
        typed -= countLetters( line ) + 1;
        ty += lineH;
    }
    return y + h;
}

void App::hud( const World &w )
{
    const float     k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    const Rectangle f = m_view.fieldRect();
    const float     side = f.x;
    const LevelDef *lv = w.m_level;
    const bool      two = m_players > 1 && w.m_players[1].m_active;
    const bool      call = !m_radio.empty() && m_radioT < callTime();
    const int       boss = w.boss();
    const bool      bossOn = boss >= 0 || w.m_bossShown > 0.01f;
    const std::string bossName = L( w.m_bossTitle, w.m_bossTitleEn );
    // The warning takes the colour the pilot chose for the enemies' bullets.
    const Color warn = m_set.m_bullets == 2 ? Color{ 255, 196, 40, 255 } : m_set.m_bullets == 3 ? Color{ 255, 50, 120, 255 } : ui::Warn;

    Told told[2];
    for ( int i = 0; i < 2; ++i )
    {
        const Player &p = w.m_players[i];
        Told         &t = told[i];
        t.m_idx = i;
        t.m_two = two;
        t.m_money = m_mode == ModeE::CAMPAIGN && !m_practice;
        t.m_score = fmt( p.m_score );
        t.m_credits = fmt( ( i == 1 ? m_camp.m_credits2 : m_camp.m_credits ) + p.m_credits );
        t.m_gain = "+" + fmt( p.m_credits );
        if ( m_mode == ModeE::EXPEDITION && i == 0 )
        {
            // The run has one purse for both pilots.
            const int taken = p.m_credits + ( two ? w.m_players[1].m_credits : 0 );
            t.m_money = true;
            t.m_credits = fmt( ( m_replaying ? 0 : m_exp.m_credits ) + taken );
            t.m_gain = "+" + fmt( taken );
        }
        if ( i == 0 && !m_ghost.empty() )
            t.m_ghost = fmt( m_ghostBase + m_ghost[std::min( m_ghost.size() - 1, (size_t)( m_ghostStep / 2 ) )].m_score );
        t.m_chainTime = w.chainTime();
        t.m_t = m_t;
        t.m_warn = warn;
        t.m_soft = m_set.m_softFlash;
    }
    // The mission: its title and how far along it is; while a boss holds it up, the boss and what is left of it.
    auto mission = [&]( Board &b ) {
        const float right = b.m_x + b.m_w;
        if ( bossOn )
        {
            std::vector<std::string> name = ui::wrap( bossName, b.m_w - b.column(), b.size( 24 ) );
            if ( name.size() > 2 ) name = { bossName };
            b.sign( IconE::TARGET, b.line( 24 ), BossC, 28 );
            for ( const std::string &s : name )
            {
                b.text( s, b.m_x + b.column(), b.m_y, b.m_w - b.column(), 24, BossC );
                b.m_y += b.line( 24 );
            }
            b.gap( 6 );
            if ( b.m_draw ) ui::gauge( { b.m_x, std::floor( b.m_y ), b.m_w, std::floor( 20 * k ) }, w.m_bossShown, { 255, 80, 70, 255 } );
            b.gap( 32 );
        }
        float used = 0;
        if ( m_survival )
        {
            int secs = (int)w.m_clock;
            used = b.text( std::to_string( secs / 60 ) + ":" + ( secs % 60 < 10 ? "0" : "" ) + std::to_string( secs % 60 ), right, b.m_y, b.m_w, 22,
                           ui::Gold, AlignE::RIGHT ) + 12 * k;
        }
        // Many a mission is named after its boss: once is enough.
        const std::string title = L( lv->m_title, lv->m_titleEn );
        const bool        twice = bossOn && title == bossName;
        if ( !twice ) b.text( title, b.m_x, b.m_y, b.m_w - used, 22, bossOn ? ui::Dim : ui::Ink );
        if ( !twice || m_survival ) b.m_y += b.line( 22 );
        if ( !m_survival && !bossOn )
        {
            b.gap( 5 );
            if ( b.m_draw )
                ui::bar( { b.m_x, std::floor( b.m_y ), b.m_w, std::floor( 7 * k ) }, clampf( w.m_time / std::max( 1.0f, lv->m_length ), 0, 1 ), { 140, 170, 215, 255 } );
            b.gap( 13 );
        }
        const DifficultyDef &d = m_cat.difficulty( w.m_diffIndex );
        b.text( L( d.m_title, d.m_titleEn ), b.m_x, b.m_y, b.m_w, 20, ui::Dim );
        b.m_y += b.line( 20 );
        if ( w.m_rules )
            for ( const std::string &s : ui::wrap( ruleNames( w.m_rules ), b.m_w, b.size( 20 ) ) )
            {
                b.text( s, b.m_x, b.m_y, b.m_w, 20, ui::Gold );
                b.m_y += b.line( 20 );
            }
    };
    auto edge = [&]( int i ) {
        const Player &p = w.m_players[i];
        return inDanger( p ) ? mixColor( { 90, 170, 230, 255 }, warn, 0.35f + 0.65f * pulse( told[i], p ) ) : Color{ 90, 170, 230, 255 };
    };

    const bool wide = side >= 200 * k;
    // The field's edges glow while the armour is nearly gone: both for one pilot, each its own for two.
    for ( int i = 0; i < ( two ? 2 : 1 ); ++i )
        if ( inDanger( w.m_players[i] ) )
        {
            float a = ( m_set.m_softFlash ? 0.55f : 0.85f ) * pulse( told[i], w.m_players[i] ), gw = ( wide ? 60 : 26 ) * k;
            if ( i == 0 ) edgeGlow( f.x, wide ? -1.0f : 1.0f, gw, warn, a );
            if ( i == 1 || !two ) edgeGlow( f.x + f.width, wide ? 1.0f : -1.0f, gw, warn, a );
        }
    bool strip = call;   // the call still has to be shown over the field
    if ( wide )
    {
        const float pw = std::min( side - 30 * k, 420 * k ), lx = side - pw - 15 * k, rx = f.x + f.width + 15 * k;
        const float top = std::floor( 24 * k ), low = H - top, gap = 14 * k;
        // A panel wide enough to read in takes the radio.
        const bool roomy = pw >= 300 * k;
        Rectangle  left;
        if ( two )
        {
            auto all = [&]( int i ) {
                return [&, i]( Board &b ) {
                    const Player &p = w.m_players[i];
                    b.m_alpha = p.m_alive ? 1.0f : 0.45f;
                    shipName( b, p, told[i] );
                    b.rule();
                    score( b, p, told[i] );
                    b.rule();
                    vitals( b, p, told[i] );
                    b.rule();
                    gear( b, p );
                    b.gap( -7 );
                };
            };
            const float most = ( low - top ) * 0.56f;
            left = board( lx, pw, top, -1, most, true, edge( 0 ), all( 0 ) );
            board( rx, pw, top, -1, most, true, edge( 1 ), all( 1 ) );
            if ( lv ) board( rx, pw, -1, low, ( low - top ) * 0.4f, false, bossOn ? Color{ 255, 110, 95, 255 } : Color{ 90, 170, 230, 255 }, mission );
        }
        else
        {
            const Player &p = w.m_players[0];
            left = board( lx, pw, top, -1, ( low - top ) * 0.56f, false, { 90, 170, 230, 255 }, [&]( Board &b ) {
                shipName( b, p, told[0] );
                b.rule();
                gear( b, p );
                b.gap( -12 );
            } );
            if ( lv ) board( rx, pw, top, -1, ( low - top ) * 0.35f, false, bossOn ? Color{ 255, 110, 95, 255 } : Color{ 90, 170, 230, 255 }, mission );
            board( rx, pw, -1, low, ( low - top ) * 0.62f, false, edge( 0 ), [&]( Board &b ) {
                score( b, p, told[0] );
                b.rule();
                vitals( b, p, told[0] );
            } );
        }
        if ( call && roomy )
        {
            float y = left.y + left.height + gap;
            radioPanel( { lx, y, pw, low - y } );
            strip = false;
        }
    }
    float y = f.y + 8 * k;
    if ( !wide )
    {
        // A window as narrow as the field: a thin strip over it, score left, gauges right; for two each their own side.
        auto gauges = [&]( const Player &p, float x, float gy ) {
            bool low = inDanger( p );
            ui::bar( { x, gy, 200 * k, 8 * k }, p.m_shield / std::max( 1.0f, p.m_shieldMax ), ShieldC );
            ui::bar( { x, gy + 12 * k, 200 * k, 8 * k }, armour( p ), low ? warn : ArmourC );
            ui::bar( { x, gy + 24 * k, 200 * k, 5 * k }, p.m_energy / std::max( 1.0f, p.m_energyMax ), EnergyC );
        };
        const float right = f.x + f.width - 12 * k;
        for ( int i = 0; i < ( two ? 2 : 1 ); ++i )
        {
            const Player &p = w.m_players[i];
            std::string   chain = p.m_chain > 1 ? tf( "x%.2f", chainMult( p.m_chain ) ) : "";
            AlignE        al = i == 0 ? AlignE::LEFT : AlignE::RIGHT;
            float         sx = i == 0 ? f.x + 12 * k : right, sw = ui::text( told[i].m_score, sx, y, 26, WHITE, al );
            ui::text( chain, sx + ( i == 0 ? 1 : -1 ) * ( sw + 12 * k ), y + 2 * k, 22, ChainC, al );
            if ( two ) gauges( p, i == 0 ? f.x + 12 * k : right - 200 * k, y + ui::height( 26 ) + 4 * k );
            else gauges( p, right - 200 * k, y + 4 * k );
        }
        y += two ? ui::height( 26 ) + 44 * k : std::max( ui::height( 26 ), 36 * k ) + 8 * k;
        if ( bossOn )
        {
            float bw = f.width * 0.7f, bh = ui::height( 22 );
            ui::text( bossName, f.x + f.width * 0.5f, y, 22, BossC, AlignE::CENTER );
            ui::bar( { f.x + ( f.width - bw ) * 0.5f, y + bh * 1.2f, bw, 10 * k }, w.m_bossShown, { 255, 80, 70, 255 } );
            y += bh * 1.2f + 20 * k;
        }
    }
    if ( strip ) radioStrip( f, y );
    // The warning.
    if ( m_warnT > 0 )
    {
        float a = std::fabs( std::sin( m_warnT * 5.0f ) );
        float wy = f.y + f.height * 0.38f;
        DrawRectangle( (int)f.x, (int)wy, (int)f.width, (int)( 90 * k ), { 120, 0, 0, (unsigned char)( 110 * a ) } );
        ui::text( "WARNUNG", f.x + f.width * 0.5f, wy + 8 * k, 64, { 255, 90, 80, (unsigned char)( 255 * a ) }, AlignE::CENTER );
    }
    // The mission's title at its start.
    if ( lv && m_introT < 4.0f && m_screen == ScreenE::PLAY )
    {
        float a = std::min( 1.0f, std::min( m_introT * 2.0f, ( 4.0f - m_introT ) * 1.5f ) );
        float ty = f.y + f.height * 0.3f;
        ui::text( m_mode == ModeE::EXPEDITION && !m_replaying ? tf( "Station %d von %d", m_exp.column() + 1, ExpColumns )
                  : ( m_mode == ModeE::CAMPAIGN || lv->m_episode > 0 ) && !m_survival && !m_school && lv->m_name != "bossrush" ? tf( "Episode %d", lv->m_episode ) : "",
                  f.x + f.width * 0.5f, ty, 26,
                  { 110, 200, 255, (unsigned char)( 255 * a ) }, AlignE::CENTER );
        ui::text( L( lv->m_title, lv->m_titleEn ), f.x + f.width * 0.5f, ty + 40 * k, 58, { 255, 255, 255, (unsigned char)( 255 * a ) }, AlignE::CENTER );
    }
    if ( m_outroT > 0.2f && m_won && !m_replaying )
        ui::text( m_mode == ModeE::ARCADE || m_mode == ModeE::EXPEDITION ? "ABSCHNITT GESCHAFFT" : "EINSATZ ERFÜLLT", f.x + f.width * 0.5f, f.y + f.height * 0.4f, 52, ui::Good, AlignE::CENTER );
    drawSchool();
    if ( m_replaying )
    {
        float a = 0.6f + 0.4f * std::sin( m_t * 3.0f );
        ui::text( tf( "WIEDERHOLUNG  ·  %dx", m_replaySpeed ), f.x + f.width * 0.5f, f.y + f.height - 50 * k, 26,
                  { 255, 220, 140, (unsigned char)( 255 * a ) }, AlignE::CENTER );
    }
    (void)W;
}

}   // namespace zenith
