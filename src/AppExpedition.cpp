/**
 * @file AppExpedition.cpp
 * @brief The expedition's screens: its menu (the day's run, a free one, the one put down), the map with the ways on,
 *        the three cards after a stretch, the supply stop, the incidents, the end; and what ties them to the mission
 *        screen. The run itself is in Expedition.cpp.
 * @author Rene Weller
 */
#include "App.h"

#include "Files.h"
#include "Lang.h"
#include "Survival.h"
#include "Ui.h"

#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <filesystem>

namespace zenith
{

namespace fs = std::filesystem;

namespace
{

const Color RarityColors[3] = { { 140, 190, 225, 255 }, { 255, 190, 90, 255 }, { 255, 110, 220, 255 } };
const char *const RarityNames[3] = { "Serie", "Sonderbau", "Prototyp" };
const char *const GoodNames[] = { "Umbau", "Frontkanone", "Heckwaffe", "Linker Begleiter", "Rechter Begleiter",
                                  "Generator", "Schild", "Spezialwaffe", "Rumpf", "Reparatur" };
const Color NodeColors[] = { { 110, 200, 255, 255 }, { 255, 140, 90, 255 }, { 120, 230, 140, 255 },
                             { 205, 160, 255, 255 }, { 255, 90, 80, 255 },  { 255, 205, 100, 255 } };
const char *const NodeNames[] = { "Flug", "Heikler Flug", "Versorgung", "Zwischenfall", "Boss", "Das Ende der Strecke" };
const char *const NodeTexts[] = {
    "Etwas mehr als eine Minute durch die Wellen. Danach wählst du eine von drei Karten.",
    "Dichtere und zähere Wellen. Dafür gibt es bessere Karten und ein Kopfgeld.",
    "Anlegen, flicken, einkaufen. Beim Andocken flickt die Crew 15 % der Panzerung umsonst.",
    "Etwas liegt am Weg. Was es ist, siehst du erst dort, und dann entscheidest du.",
    "Ein kurzer Anflug, dann wartet er. Danach gibt es die besten Karten.",
    "Dahinter kommt nichts mehr. Wer hier gewinnt, ist angekommen.",
};

/** @return a colour with another alpha */
Color faded( Color c, float a ) { return { c.r, c.g, c.b, (unsigned char)( 255 * clampf( a, 0.0f, 1.0f ) ) }; }

/** @brief The sign of a card's kind in a round field. */
void emblem( Vector2 c, float r, const Card &card, Color col )
{
    DrawCircleV( c, r, { 8, 14, 26, 255 } );
    DrawRing( c, r * 0.93f, r, 0, 360, 48, faded( col, 0.9f ) );
    float t = std::max( 2.0f, r * 0.11f );
    auto  line = [&]( float x0, float y0, float x1, float y1 ) { DrawLineEx( { c.x + x0 * r, c.y + y0 * r }, { c.x + x1 * r, c.y + y1 * r }, t, col ); };
    switch ( card.m_kind )
    {
    case GoodE::FRONT:
        for ( float x : { -0.32f, 0.0f, 0.32f } ) line( x, 0.35f, x, x == 0.0f ? -0.6f : -0.3f );
        break;
    case GoodE::REAR:
        for ( float x : { -0.32f, 0.0f, 0.32f } ) line( x, -0.35f, x, x == 0.0f ? 0.6f : 0.3f );
        break;
    case GoodE::SIDEL:
    case GoodE::SIDER:
        DrawTriangle( { c.x, c.y - r * 0.4f }, { c.x - r * 0.24f, c.y + r * 0.3f }, { c.x + r * 0.24f, c.y + r * 0.3f }, faded( col, 0.45f ) );
        DrawCircleV( { c.x + ( card.m_kind == GoodE::SIDEL ? -0.52f : 0.52f ) * r, c.y + r * 0.05f }, r * 0.16f, col );
        break;
    case GoodE::GEN:
        line( 0.14f, -0.58f, -0.26f, 0.08f );
        line( -0.26f, 0.08f, 0.2f, 0.0f );
        line( 0.2f, 0.0f, -0.12f, 0.6f );
        break;
    case GoodE::SHIELD: DrawRing( { c.x, c.y + r * 0.2f }, r * 0.48f, r * 0.62f, 195, 345, 32, col ); DrawCircleV( { c.x, c.y + r * 0.18f }, r * 0.13f, col ); break;
    case GoodE::SPECIAL:
        for ( int i = 0; i < 8; ++i )
        {
            float a = i * Pi / 4.0f, l = i % 2 ? 0.38f : 0.62f;
            line( 0.0f, 0.0f, std::cos( a ) * l, std::sin( a ) * l );
        }
        break;
    case GoodE::SHIP:
        DrawTriangle( { c.x, c.y - r * 0.6f }, { c.x - r * 0.5f, c.y + r * 0.42f }, { c.x + r * 0.5f, c.y + r * 0.42f }, col );
        DrawTriangle( { c.x, c.y + r * 0.1f }, { c.x - r * 0.2f, c.y + r * 0.44f }, { c.x + r * 0.2f, c.y + r * 0.44f }, { 8, 14, 26, 255 } );
        break;
    case GoodE::REPAIR:
        line( -0.45f, 0.0f, 0.45f, 0.0f );
        line( 0.0f, -0.45f, 0.0f, 0.45f );
        break;
    case GoodE::PERK:
        DrawPolyLinesEx( c, 6, r * 0.62f, 30.0f, t, col );
        for ( int i = 0; i <= card.m_rarity; ++i )
            DrawCircleV( { c.x + ( i - card.m_rarity * 0.5f ) * r * 0.32f, c.y }, r * 0.11f, col );
        break;
    }
}

/** @brief The sign of a place on the map. */
void nodeSign( Vector2 c, float r, NodeE kind, Color col, bool known )
{
    float t = std::max( 2.0f, r * 0.16f );
    auto  tri = [&]( float dy, float s ) {
        DrawTriangle( { c.x, c.y + ( dy - 0.5f * s ) * r }, { c.x - 0.45f * s * r, c.y + ( dy + 0.35f * s ) * r },
                      { c.x + 0.45f * s * r, c.y + ( dy + 0.35f * s ) * r }, col );
    };
    switch ( kind )
    {
    case NodeE::FLIGHT: tri( 0.0f, 1.0f ); break;
    case NodeE::HARD:
        tri( -0.24f, 0.8f );
        tri( 0.3f, 0.8f );
        break;
    case NodeE::SUPPLY:
        DrawLineEx( { c.x - r * 0.45f, c.y }, { c.x + r * 0.45f, c.y }, t * 1.3f, col );
        DrawLineEx( { c.x, c.y - r * 0.45f }, { c.x, c.y + r * 0.45f }, t * 1.3f, col );
        break;
    case NodeE::INCIDENT:
    {
        float size = r * 1.25f / ui::k();
        ui::text( "?", c.x, c.y - ui::height( size ) * 0.52f, size, col, ui::AlignE::CENTER );
        break;
    }
    case NodeE::BOSS:
    case NodeE::GREAT:
        DrawPoly( c, 6, r * 0.52f, 0.0f, col );
        DrawCircleV( c, r * 0.2f, { 8, 12, 22, 255 } );
        break;
    }
    (void)known;
}

}   // namespace

// ---------------------------------------------------------------------------------------------------- the flow

void App::saveExpedition()
{
    if ( m_exp.m_phase != ExpPhaseE::OVER ) m_exp.save( expeditionPath() );
}

void App::expeditionGo()
{
    // The screen the run waits at.
    switch ( m_exp.m_phase )
    {
    case ExpPhaseE::ROUTE: go( ScreenE::ROUTE ); break;
    case ExpPhaseE::CARDS:
        m_cards = expeditionCards( m_cat, m_expMap, m_exp, m_exp.m_turn );
        go( ScreenE::CARDS );
        break;
    case ExpPhaseE::SUPPLY:
        m_shopPilot = 0;
        go( ScreenE::SUPPLY );
        break;
    case ExpPhaseE::INCIDENT: go( ScreenE::INCIDENT ); break;
    case ExpPhaseE::OVER: go( ScreenE::RUNEND ); break;
    }
}

void App::startExpedition()
{
    m_exp = beginExpedition( m_cat, m_expSeed, m_diff, m_players, m_pilot );
    if ( m_expDaily ) m_exp.m_day = today();
    m_expMap = expeditionMap( m_cat, m_exp.m_seed );
    saveExpedition();
    expeditionGo();
}

bool App::resumeExpedition()
{
    if ( !m_exp.load( expeditionPath(), m_cat ) ) return false;
    m_expMap = expeditionMap( m_cat, m_exp.m_seed );
    m_mode = ModeE::EXPEDITION;
    m_expDaily = !m_exp.m_day.empty();
    m_diff = m_exp.m_difficulty;
    m_players = m_exp.m_pilots;
    for ( int i = 0; i < 2; ++i ) m_pilot[i] = m_exp.m_pilot[i].m_ship;
    expeditionGo();
    return true;
}

void App::endStretch( bool won )
{
    landExpedition( m_cat, m_expMap, m_exp, m_world, won );
    if ( m_exp.m_phase != ExpPhaseE::OVER )
    {
        // How far the run came counts at once: the stations cleared.
        m_feats.max( "expedition_place", m_exp.column() + 1 );
        checkFeats();
        saveExpedition();
        expeditionGo();
        return;
    }
    finishExpedition();
}

void App::finishExpedition()
{
    // The run is over: nothing to go on with, its score and its place are kept.
    m_exp.m_phase = ExpPhaseE::OVER;
    std::error_code e;
    fs::remove( expeditionPath(), e );
    fs::remove( expeditionPath() + ".bak", e );
    m_expBest = false;
    if ( m_opt.m_test.empty() )
    {
        m_feats.max( "expedition_place", m_exp.column() + ( m_exp.m_won ? 1 : 0 ) );
        if ( m_exp.m_won )
        {
            m_feats.add( "expeditions" );
            m_feats.max( "expedition_diff", m_exp.m_difficulty );
        }
        if ( !m_exp.m_day.empty() ) m_feats.add( "expedition_days" );
        checkFeats();
    }
    if ( !m_exp.m_day.empty() && m_exp.m_pilots == 1 )
    {
        long long &best = m_prof.m_expDays[m_exp.m_day];
        m_expBest = m_exp.score() > best;
        best = std::max( best, m_exp.score() );
    }
    m_prof.save( userDir() + "profile.txt" );
    newDemo();
    go( ScreenE::RUNEND );
}

// ---------------------------------------------------------------------------------------------------- the menu

void App::expeditionMenu( float dt )
{
    drawBackdrop( dt, true );
    float k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    heading( "Expedition", "Ein Schiff, ein Weg, und nach jedem Abschnitt ein Umbau." );
    static Expedition waiting;
    static bool       there = false;
    if ( m_enter )
    {
        there = waiting.load( expeditionPath(), m_cat );
        m_sel = there ? 0 : 1;
        m_sel2 = 0;
    }
    std::string day = today();
    std::vector<std::string> items = { T( "Fortsetzen" ), tf( "Expedition des Tages vom %s", day.c_str() ), T( "Freie Expedition" ),
                                       std::string( T( "Piloten" ) ) + ":  " + T( m_expPilots > 1 ? "zwei" : "einer" ), T( "Zurück" ) };
    std::vector<bool> en( items.size(), true );
    en[0] = there;
    float pw = 1100 * k, top = H * 0.3f;
    ui::panel( { W * 0.5f - pw * 0.5f, top - 30 * k, pw, 540 * k } );
    if ( m_sel2 == 1 )
    {
        // A new run over one that still waits: asked once.
        ui::text( "Eine Expedition wartet noch. Eine neue ersetzt sie.", W * 0.5f, top + 30 * k, 30, ui::Warn, ui::AlignE::CENTER );
        int c = menu( { "Neu beginnen", "Zurück" }, W * 0.5f, top + 110 * k, pw - 80 * k, m_expAsk, 36, nullptr, true );
        hints( "Eingabe / A: wählen    Esc / B: zurück" );
        if ( c == 1 || m_in.back() ) m_sel2 = 0;
        if ( c != 0 ) return;
    }
    else
    {
        int c = menu( items, W * 0.5f, top, pw - 80 * k, m_sel, 36, &en, true );
        int dir = m_in.right() ? 1 : m_in.left() ? -1 : 0;
        std::string about;
        if ( m_sel == 0 && there )
        {
            const DifficultyDef &d = m_cat.difficulty( waiting.m_difficulty );
            about = tf( "Station %d von %d", waiting.column() + 1, ExpColumns ) + "  ·  " + L( d.m_title, d.m_titleEn ) + "  ·  " +
                    ( waiting.m_day.empty() ? std::string( T( "Freie Expedition" ) ) : tf( "Expedition des Tages vom %s", waiting.m_day.c_str() ) ) +
                    ( waiting.m_pilots > 1 ? "  ·  " + std::string( T( "zu zweit" ) ) : std::string() );
        }
        else if ( m_sel == 1 ) about = T( "Heute für alle dieselbe Karte, dieselben Wellen und dieselben Angebote, auf Normal." );
        else if ( m_sel == 2 ) about = T( "Jedes Mal eine neue Karte, die Schwierigkeit nach Wahl." );
        else if ( m_sel == 3 ) about = T( "Zu zweit wählt jeder seine Karten selbst, die Kasse ist gemeinsam, und die Gegner halten mehr aus." );
        float ay = top + 300 * k;
        for ( const std::string &l : ui::wrap( about, pw - 100 * k, 24 ) )
        {
            ui::text( l, W * 0.5f, ay, 24, ui::Ink, ui::AlignE::CENTER );
            ay += 32 * k;
        }
        auto best = m_prof.m_expDays.find( day );
        if ( m_sel == 1 && best != m_prof.m_expDays.end() )
            ui::text( tf( "Heute beste Expedition: %s Punkte", fmt( best->second ).c_str() ), W * 0.5f, ay, 24, ui::Gold, ui::AlignE::CENTER );
        int place = (int)m_feats.get( "expedition_place" ), done = (int)m_feats.get( "expeditions" );
        if ( done > 0 )
            ui::text( tf( "Angekommen: %d-mal", done ), W * 0.5f, top + 440 * k, 24, ui::Dim, ui::AlignE::CENTER );
        else if ( place > 0 )
            ui::text( tf( "Am weitesten bisher: Station %d von %d", place, ExpColumns ), W * 0.5f, top + 440 * k, 24, ui::Dim,
                      ui::AlignE::CENTER );
        hints( m_sel == 3 ? "Links/Rechts: ändern    Esc / B: zurück" : "Eingabe / A: wählen    Esc / B: zurück" );
        if ( c == 3 || ( m_sel == 3 && dir ) )
        {
            m_expPilots = 3 - std::clamp( m_expPilots, 1, 2 );
            if ( c != 3 ) m_audio.play( SfxE::MOVE );
            return;
        }
        if ( c == 4 || m_in.back() )
        {
            go( ScreenE::MAIN );
            return;
        }
        if ( c == 0 )
        {
            if ( !resumeExpedition() ) there = false;
            return;
        }
        if ( c < 0 ) return;
        m_expDaily = c == 1;
        if ( there )
        {
            m_sel2 = 1;
            m_expAsk = 1;
            return;
        }
    }
    // A new run: its seed, then the difficulty (the day's is Normal) and the ships.
    m_sel2 = 0;
    m_mode = ModeE::EXPEDITION;
    m_players = m_expPilots;
    // The day's map is its own, not the waves of the day's survival flight.
    m_expSeed = m_expDaily ? dailySeed() ^ 0xe4bed17u : ( (uint32_t)( GetTime() * 1000.0 ) * 2654435761u ) ^ 0x3c6ef372u;
    m_pilotStep = 0;
    if ( m_expDaily )
    {
        m_diff = std::min( 2, (int)m_cat.m_difficulties.size() - 1 );
        go( ScreenE::PILOTS );
    }
    else
        go( ScreenE::DIFFICULTY );
}

// ---------------------------------------------------------------------------------------------------- the map

Vector2 App::nodePlace( Rectangle r, int column, int node ) const
{
    float k = ui::k(), pad = 56 * k;
    const ExpNode &n = m_expMap.m_cols[(size_t)column][(size_t)node];
    // The columns stand a little uneven, so the way reads as a way and not as a table.
    float x = r.x + pad + ( r.width - 2 * pad ) * (float)column / (float)( ExpColumns - 1 );
    float y = r.y + 0.08f * r.height + 0.84f * r.height * n.m_y;
    return { x, y };
}

void App::drawExpMap( Rectangle r, int chosen )
{
    // The places and the ways between them: behind the ship bright, open ones pulsing, the rest dim.
    float k = ui::k();
    ui::panel( r, 0.72f );
    int              now = m_exp.column();
    std::vector<int> open = chosen >= 0 ? m_exp.open( m_expMap ) : std::vector<int>();
    auto taken = [&]( int c, int i ) { return c >= 0 && c < (int)m_exp.m_path.size() && m_exp.m_path[(size_t)c] == i; };
    for ( int c = 0; c + 1 < (int)m_expMap.m_cols.size(); ++c )
        for ( int i = 0; i < (int)m_expMap.m_cols[(size_t)c].size(); ++i )
            for ( int j : m_expMap.m_cols[(size_t)c][(size_t)i].m_next )
            {
                bool    flown = taken( c, i ) && taken( c + 1, j );
                bool    way = chosen >= 0 && c == now && taken( c, i );
                bool    past = c < now && !flown;
                Vector2 a = nodePlace( r, c, i ), b = nodePlace( r, c + 1, j );
                Vector2 d = norm( sub( b, a ) );
                a = add( a, mul( d, 22 * k ) );
                b = sub( b, mul( d, 22 * k ) );
                if ( flown ) DrawLineEx( a, b, 5 * k, { 255, 205, 100, 220 } );
                else if ( way ) DrawLineEx( a, b, 3.5f * k, { 150, 220, 255, 230 } );
                else DrawLineEx( a, b, 2 * k, { 90, 150, 200, (unsigned char)( past ? 35 : 95 ) } );
            }
    for ( int c = 0; c < (int)m_expMap.m_cols.size(); ++c )
        for ( int i = 0; i < (int)m_expMap.m_cols[(size_t)c].size(); ++i )
        {
            const ExpNode &n = m_expMap.m_cols[(size_t)c][(size_t)i];
            Vector2        p = nodePlace( r, c, i );
            Color          col = NodeColors[(int)n.m_kind];
            int            at = -1;
            if ( c == now + 1 )
                for ( size_t o = 0; o < open.size(); ++o )
                    if ( open[o] == i ) at = (int)o;
            bool  sel = at >= 0 && at == chosen;
            bool  past = !taken( c, i ) && c <= now;
            float rad = ( n.m_kind == NodeE::GREAT ? 27 : n.m_kind == NodeE::BOSS ? 23 : 18 ) * k;
            if ( at >= 0 ) rad *= sel ? 1.18f + 0.05f * std::sin( m_t * 6.0f ) : 1.05f;
            DrawCircleV( p, rad, taken( c, i ) ? Color{ 58, 46, 18, 255 } : Color{ 10, 18, 32, 255 } );
            Color edge = taken( c, i ) ? ui::Gold : past ? faded( col, 0.22f ) : faded( col, at >= 0 ? 1.0f : 0.6f );
            DrawRing( p, rad - ( sel ? 4.5f : 2.5f ) * k, rad, 0, 360, 40, edge );
            if ( sel ) DrawRing( p, rad + 5 * k, rad + 8 * k, 0, 360, 40, faded( WHITE, 0.55f + 0.35f * std::sin( m_t * 6.0f ) ) );
            nodeSign( p, rad, n.m_kind, taken( c, i ) ? ui::Gold : past ? faded( col, 0.25f ) : faded( col, at >= 0 ? 1.0f : 0.7f ), true );
        }
}

void App::drawExpPilot( int i, Rectangle r )
{
    // A pilot's state between two stretches: the armour, the gear, the refits.
    const ExpPilot &p = m_exp.m_pilot[i];
    float           k = ui::k(), x = r.x + 24 * k, y = r.y + 16 * k, w = r.width - 48 * k;
    ui::panel( r, 0.72f );
    const Loadout &o = p.m_load;
    const ShipDef *s = m_cat.ship( o.m_ship );
    std::string    name = s ? L( s->m_title, s->m_titleEn ) : o.m_ship;
    ui::text( m_exp.m_pilots > 1 ? tf( "Pilot %d", i + 1 ) + "  ·  " + name : name, x, y, 28, i == 0 ? ui::Accent : ui::Gold );
    int most = (int)std::lround( ( s ? s->m_armor : 20.0f ) * ( 1.0f + 0.2f * (float)p.m_perks[(size_t)PerkE::PLATING] ) );
    ui::text( tf( "Panzerung %d / %d", std::max( 1, (int)std::lround( p.m_armor * (float)most ) ), most ), x + w, y + 4 * k, 22,
              p.m_armor < 0.4f ? ui::Warn : ui::Ink, ui::AlignE::RIGHT );
    ui::bar( { x, y + 38 * k, w, 12 * k }, p.m_armor, p.m_armor < 0.4f ? ui::Warn : Color{ 120, 230, 140, 255 } );
    y += 62 * k;
    auto gun = [&]( const std::string &n, int lv ) {
        const WeaponDef *g = n.empty() ? nullptr : m_cat.weapon( n );
        return g ? L( g->m_title, g->m_titleEn ) + " " + std::to_string( lv ) : std::string( "–" );
    };
    auto side = [&]( const std::string &n ) {
        const SidekickDef *g = n.empty() ? nullptr : m_cat.sidekick( n );
        return g ? L( g->m_title, g->m_titleEn ) : std::string( "–" );
    };
    const GeneratorDef *g = m_cat.generator( o.m_gen );
    const ShieldDef    *d = m_cat.shield( o.m_shield );
    const SpecialDef   *z = o.m_special.empty() ? nullptr : m_cat.special( o.m_special );
    std::string gear = gun( o.m_front, o.m_frontLv ) + "  ·  " + gun( o.m_rear, o.m_rearLv ) + "  ·  " + side( o.m_sideL ) + " / " + side( o.m_sideR ) + "  ·  " +
                       ( g ? L( g->m_title, g->m_titleEn ) : o.m_gen ) + "  ·  " + ( d ? L( d->m_title, d->m_titleEn ) : o.m_shield ) + "  ·  " +
                       ( z ? L( z->m_title, z->m_titleEn ) : std::string( "–" ) );
    for ( const std::string &l : ui::wrap( gear, w, 21 ) )
    {
        ui::text( l, x, y, 21, ui::Ink );
        y += 27 * k;
    }
    y += 4 * k;
    drawRefits( p.m_perks, { x, y, w, r.y + r.height - y - 8 * k } );
}

void App::drawRefits( const PerkSet &perks, Rectangle r )
{
    // The refits by name, each in its rarity's colour: a line each with what it does where there is room for that, else
    // the names one after the other.
    float k = ui::k(), x = r.x, y = r.y;
    if ( perkTotal( perks ) == 0 )
    {
        ui::text( "Noch kein Umbau.", x, y, 21, ui::Dim );
        return;
    }
    // What it does stands beside a name, a column of its own as wide as the longest name leaves.
    float names = 0.0f;
    for ( int i = 0; i < PerkCount; ++i )
        if ( int n = perks[(size_t)i] ) names = std::max( names, ui::width( std::string( T( perkDef( (PerkE)i ).m_title ) ) + ( n > 1 ? " x2" : "" ), 21 ) );
    names += 18 * k;
    size_t lines = 0;
    for ( int i = 0; i < PerkCount; ++i )
        if ( perks[(size_t)i] ) lines += ui::wrap( T( perkDef( (PerkE)i ).m_desc ), std::max( 100 * k, r.width - names ), 21 ).size();
    bool each = names < r.width * 0.5f && (float)lines * 27 * k <= r.height;
    for ( int i = 0; i < PerkCount; ++i )
    {
        int n = perks[(size_t)i];
        if ( n == 0 ) continue;
        const PerkDef &d = perkDef( (PerkE)i );
        std::string    s = std::string( T( d.m_title ) ) + ( n > 1 ? " x" + std::to_string( n ) : "" );
        if ( each )
        {
            ui::text( s, x, y, 21, RarityColors[std::clamp( d.m_rarity, 0, 2 )] );
            for ( const std::string &l : ui::wrap( T( d.m_desc ), r.width - names, 21 ) )
            {
                ui::text( l, x + names, y, 21, ui::Dim );
                y += 27 * k;
            }
            continue;
        }
        float          w = ui::width( s, 21 );
        if ( x > r.x && x + w > r.x + r.width )
        {
            x = r.x;
            y += 27 * k;
        }
        if ( y + 24 * k > r.y + r.height ) return;
        ui::text( s, x, y, 21, RarityColors[std::clamp( d.m_rarity, 0, 2 )] );
        x += w + 22 * k;
    }
}

void App::route( float dt )
{
    drawBackdrop( dt, true );
    float            k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    std::vector<int> open = m_exp.open( m_expMap );
    int              c = m_exp.column() + 1;
    if ( open.empty() || c >= ExpColumns )
    {
        go( ScreenE::MAIN );
        return;
    }
    const DifficultyDef &d = m_cat.difficulty( m_exp.m_difficulty );
    heading( "Expedition", tf( "Station %d von %d", c + 1, ExpColumns ) + "  ·  " + L( d.m_title, d.m_titleEn ) +
                               ( m_exp.m_day.empty() ? std::string() : "  ·  " + tf( "Expedition des Tages vom %s", m_exp.m_day.c_str() ) ) );
    float     mx = 40 * k;
    Rectangle map = { mx, H * 0.18f, W - 2 * mx, H * 0.42f };
    int       n = (int)open.size();
    m_sel = std::clamp( m_sel, 0, n - 1 );
    if ( m_enter ) m_sel = n / 2;
    if ( m_in.up() || m_in.left() )
    {
        m_sel = ( m_sel + n - 1 ) % n;
        m_audio.play( SfxE::MOVE );
    }
    if ( m_in.down() || m_in.right() )
    {
        m_sel = ( m_sel + 1 ) % n;
        m_audio.play( SfxE::MOVE );
    }
    bool chosen = m_in.accept();
    for ( int i = 0; i < n; ++i )
        if ( dist2( GetMousePosition(), nodePlace( map, c, open[(size_t)i] ) ) < 30 * k * 30 * k )
        {
            if ( m_in.mouseMoved() ) m_sel = i;
            if ( IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) ) m_sel = i, chosen = true;
        }
    drawExpMap( map, m_sel );

    // The place looked at, and how the pilots stand.
    const ExpNode &nd = m_expMap.m_cols[(size_t)c][(size_t)open[(size_t)m_sel]];
    float          y = map.y + map.height + 16 * k, h = H - 62 * k - y, w1 = ( W - 2 * mx ) * 0.4f;
    Rectangle      info = { mx, y, w1, h };
    ui::panel( info, 0.72f );
    float x = info.x + 24 * k, ty = info.y + 16 * k;
    nodeSign( { x + 16 * k, ty + 20 * k }, 24 * k, nd.m_kind, NodeColors[(int)nd.m_kind], true );
    ui::text( NodeNames[(int)nd.m_kind], x + 48 * k, ty, 34, NodeColors[(int)nd.m_kind] );
    ty += 52 * k;
    for ( const std::string &l : ui::wrap( T( NodeTexts[(int)nd.m_kind] ), w1 - 48 * k, 23 ) )
    {
        ui::text( l, x, ty, 23, ui::Ink );
        ty += 30 * k;
    }
    ty += 6 * k;
    if ( isFlight( nd.m_kind ) )
    {
        if ( const LevelDef *lv = m_cat.level( nd.m_spec.m_stage ) )
            ui::text( std::string( T( "Boden" ) ) + ":  " + L( lv->m_title, lv->m_titleEn ), x, ty, 22, ui::Dim ), ty += 30 * k;
        if ( const EnemyDef *b = nd.m_spec.m_enemy.empty() ? nullptr : m_cat.enemy( nd.m_spec.m_enemy ) )
            ui::text( std::string( T( "Es wartet" ) ) + ":  " + L( b->m_title, b->m_titleEn ), x, ty, 22, ui::Warn ), ty += 30 * k;
        if ( m_exp.m_alert ) ui::text( "Der Schwarm ist dir auf der Spur: Der nächste Flug wird heikler.", x, ty, 22, ui::Warn );
    }
    float     px = info.x + info.width + 16 * k, pw = W - mx - px, half = m_exp.m_pilots > 1 ? ( pw - 16 * k ) * 0.5f : pw;
    for ( int i = 0; i < m_exp.m_pilots; ++i ) drawExpPilot( i, { px + i * ( half + 16 * k ), y, half, h } );
    ui::text( tf( "Kredite: %s", fmt( m_exp.m_credits ).c_str() ), W - mx, 128 * k, 30, ui::Gold, ui::AlignE::RIGHT );
    ui::text( tf( "%s Punkte", fmt( m_exp.score() ).c_str() ), mx, 128 * k, 30, ui::Ink );
    hints( "Hoch/Runter: Weg wählen    Eingabe / A: weiter    Esc / B: beiseitelegen und zum Hauptmenü" );
    if ( m_in.back() )
    {
        saveExpedition();
        newDemo();
        go( ScreenE::MAIN );
        return;
    }
    if ( !chosen ) return;
    m_audio.play( SfxE::OK );
    enterNode( m_expMap, m_exp, open[(size_t)m_sel] );
    if ( isFlight( nd.m_kind ) )
    {
        // Not written down before it is landed: a run cut off in flight goes on from the map.
        m_cat.m_levels["expedition"] = expeditionLevel( m_cat, expeditionHeader( m_expMap, m_exp ).m_stretch );
        startMission( "expedition" );
        return;
    }
    saveExpedition();
    expeditionGo();
}

// ---------------------------------------------------------------------------------------------------- cards

void App::drawGood( const Card &c, const ExpPilot &p, Rectangle r, bool chosen )
{
    // A card: its rarity and kind, a sign, its name and level, its numbers, what it does, what it replaces.
    float k = ui::k(), t = chosen ? 1.0f : 0.72f;
    Color col = RarityColors[std::clamp( c.m_rarity, 0, 2 )];
    bool  gear = c.m_kind != GoodE::REPAIR;
    DrawRectangleGradientV( (int)r.x, (int)r.y, (int)r.width, (int)r.height, chosen ? Color{ 22, 34, 58, 245 } : Color{ 12, 18, 32, 235 },
                            { 5, 9, 18, 240 } );
    DrawRectangleLinesEx( r, ( chosen ? 4 : 2 ) * k, faded( col, chosen ? 1.0f : 0.5f ) );
    if ( chosen ) DrawRectangleLinesEx( { r.x - 5 * k, r.y - 5 * k, r.width + 10 * k, r.height + 10 * k }, 2 * k, faded( col, 0.35f + 0.2f * std::sin( m_t * 6.0f ) ) );
    float x = r.x + 22 * k, y = r.y + 16 * k, w = r.width - 44 * k;
    ui::text( GoodNames[(int)c.m_kind], x, y, 21, ui::Dim );
    if ( gear ) ui::text( RarityNames[std::clamp( c.m_rarity, 0, 2 )], x + w, y, 21, faded( col, t + 0.2f ), ui::AlignE::RIGHT );
    float er = std::min( 60 * k, r.height * 0.13f );
    emblem( { r.x + r.width * 0.5f, y + 38 * k + er }, er, c, faded( col, t + 0.25f ) );
    y += 52 * k + 2 * er;

    std::string              title, desc, instead;
    std::vector<std::string> facts;
    int                      level = 0, before = 0;
    char                     buf[200];
    const Loadout           &o = p.m_load;
    auto gunFacts = [&]( const WeaponDef &g, int lv, const WeaponDef *old, int oldLv ) {
        float energy = g.m_energy.at( ( lv - 1 ) / 10.0f ) * g.m_rate.at( ( lv - 1 ) / 10.0f );
        int   dps = (int)std::lround( weaponDps( g, lv ) ), was = old ? (int)std::lround( weaponDps( *old, oldLv ) ) : 0;
        facts.push_back( tf( "~%d Schaden/s (%+d)", dps, dps - was ) );
        facts.push_back( tf( "Energie %.0f/s", energy ) );
        level = lv;
    };
    switch ( c.m_kind )
    {
    case GoodE::PERK:
    {
        const PerkDef &d = perkDef( c.m_perk );
        int            have = p.m_perks[(size_t)c.m_perk];
        title = T( d.m_title );
        desc = T( d.m_desc );
        if ( d.m_max > 1 ) facts.push_back( tf( "Stufe %d von %d", std::min( d.m_max, have + 1 ), d.m_max ) );
        break;
    }
    case GoodE::FRONT:
    case GoodE::REAR:
    {
        bool             front = c.m_kind == GoodE::FRONT;
        const WeaponDef *g = m_cat.weapon( c.m_item ), *old = m_cat.weapon( front ? o.m_front : o.m_rear );
        int              oldLv = front ? o.m_frontLv : o.m_rearLv;
        if ( !g ) break;
        title = L( g->m_title, g->m_titleEn );
        desc = L( g->m_desc, g->m_descEn );
        gunFacts( *g, c.m_level, old, oldLv );
        if ( c.m_up ) before = oldLv;
        else if ( old ) instead = L( old->m_title, old->m_titleEn ) + " " + std::to_string( oldLv );
        break;
    }
    case GoodE::SIDEL:
    case GoodE::SIDER:
    {
        const std::string &was = c.m_kind == GoodE::SIDEL ? o.m_sideL : o.m_sideR;
        const SidekickDef *g = m_cat.sidekick( c.m_item ), *old = was.empty() ? nullptr : m_cat.sidekick( was );
        if ( !g ) break;
        title = L( g->m_title, g->m_titleEn );
        desc = L( g->m_desc, g->m_descEn );
        snprintf( buf, sizeof( buf ), "%.1f %s", g->m_rate, T( "Schuss/s" ) );
        facts.push_back( buf );
        facts.push_back( T( g->m_aim == "nearest" ? "zielt selbst" : "feuert nach vorn" ) );
        if ( old ) instead = L( old->m_title, old->m_titleEn );
        break;
    }
    case GoodE::GEN:
    {
        const GeneratorDef *g = m_cat.generator( c.m_item ), *old = m_cat.generator( o.m_gen );
        if ( !g ) break;
        title = L( g->m_title, g->m_titleEn );
        desc = L( g->m_desc, g->m_descEn );
        facts.push_back( tf( "Leistung %d je Sekunde (%+d)", (int)g->m_power, (int)( g->m_power - ( old ? old->m_power : 0.0f ) ) ) );
        if ( old ) instead = L( old->m_title, old->m_titleEn );
        break;
    }
    case GoodE::SHIELD:
    {
        const ShieldDef *g = m_cat.shield( c.m_item ), *old = m_cat.shield( o.m_shield );
        if ( !g ) break;
        title = L( g->m_title, g->m_titleEn );
        desc = L( g->m_desc, g->m_descEn );
        facts.push_back( tf( "Stärke %d (%+d)", (int)g->m_max, (int)( g->m_max - ( old ? old->m_max : 0.0f ) ) ) );
        facts.push_back( tf( "lädt %.1f/s", g->m_regen ) );
        if ( old ) instead = L( old->m_title, old->m_titleEn );
        break;
    }
    case GoodE::SPECIAL:
    {
        const SpecialDef *g = m_cat.special( c.m_item ), *old = o.m_special.empty() ? nullptr : m_cat.special( o.m_special );
        if ( !g ) break;
        title = L( g->m_title, g->m_titleEn );
        desc = L( g->m_desc, g->m_descEn );
        facts.push_back( tf( "%d Ladungen je Abschnitt", g->m_charges ) );
        if ( old ) instead = L( old->m_title, old->m_titleEn );
        break;
    }
    case GoodE::SHIP:
    {
        const ShipDef *g = m_cat.ship( c.m_item ), *old = m_cat.ship( o.m_ship );
        if ( !g ) break;
        title = L( g->m_title, g->m_titleEn );
        desc = L( g->m_desc, g->m_descEn );
        facts.push_back( tf( "Panzerung %d (%+d)", (int)g->m_armor, (int)( g->m_armor - ( old ? old->m_armor : 0.0f ) ) ) );
        facts.push_back( tf( "Tempo %d (%+d)", (int)g->m_speed, (int)( g->m_speed - ( old ? old->m_speed : 0.0f ) ) ) );
        if ( old ) instead = L( old->m_title, old->m_titleEn );
        break;
    }
    case GoodE::REPAIR:
        title = T( "Rumpf flicken" );
        desc = T( "Neue Platten über alte Löcher. Hält besser, als es aussieht." );
        facts.push_back( tf( "Panzerung +%d %%", (int)std::lround( c.m_amount * 100 ) ) );
        break;
    }
    float ts = 34;
    while ( ts > 22 && ui::width( title, ts ) > w ) ts -= 1;
    ui::text( title, r.x + r.width * 0.5f, y, ts, faded( WHITE, t + 0.2f ), ui::AlignE::CENTER );
    y += 50 * k;
    if ( level > 0 )
    {
        // The level it comes with; an upgrade's new pips in the card's colour.
        float ps = 13, step = ps * 1.3f * k, px = r.x + r.width * 0.5f - 5.5f * step;
        ui::pips( px, y, level, 11, ps, col );
        if ( before > 0 ) ui::pips( px, y, before, 11, ps, { 120, 200, 240, 255 }, { 0, 0, 0, 0 } );
        y += 32 * k;
    }
    for ( const std::string &f : facts )
        for ( const std::string &l : ui::wrap( f, w, 22 ) )
        {
            ui::text( l, r.x + r.width * 0.5f, y, 22, faded( ui::Accent, t + 0.2f ), ui::AlignE::CENTER );
            y += 27 * k;
        }
    y += 10 * k;
    float bottom = r.y + r.height - ( instead.empty() ? 14 : 44 ) * k;
    // As large as it fits: a long description in a low card gets smaller letters, not fewer.
    float ds = 25;
    while ( ds > 20 && (float)ui::wrap( desc, w, ds ).size() * ds * 1.3f * k > bottom - y ) ds -= 1;
    for ( const std::string &l : ui::wrap( desc, w, ds ) )
    {
        if ( y + ds * k > bottom ) break;
        ui::text( l, x, y, ds, faded( ui::Ink, t + 0.1f ) );
        y += ds * 1.3f * k;
    }
    if ( !instead.empty() ) ui::text( tf( "statt: %s", instead.c_str() ), r.x + r.width * 0.5f, r.y + r.height - 36 * k, 21, ui::Dim, ui::AlignE::CENTER );
}

void App::cards( float dt )
{
    drawBackdrop( dt, true );
    float k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    int   turn = m_exp.m_turn;
    heading( m_exp.m_pilots > 1 ? tf( "Pilot %d wählt eine Karte", turn + 1 ) : std::string( T( "Wähle eine Karte" ) ),
             tf( "Station %d von %d geschafft", m_exp.column() + 1, ExpColumns ) );
    int   n = (int)m_cards.size();
    float cw = std::min( 430 * k, ( W - 80 * k - 2 * 30 * k ) / 3.0f ), ch = H * 0.5f, gap = 30 * k;
    float x0 = W * 0.5f - ( n * cw + ( n - 1 ) * gap ) * 0.5f, y0 = H * 0.185f;
    // 0 .. n - 1 the cards, n none of them.
    if ( m_in.left() ) m_sel = m_sel >= n ? 0 : ( m_sel + n - 1 ) % n, m_audio.play( SfxE::MOVE );
    if ( m_in.right() ) m_sel = m_sel >= n ? n - 1 : ( m_sel + 1 ) % n, m_audio.play( SfxE::MOVE );
    if ( m_in.down() && m_sel < n ) m_sel2 = m_sel, m_sel = n, m_audio.play( SfxE::MOVE );
    if ( m_in.up() && m_sel >= n ) m_sel = std::clamp( m_sel2, 0, n - 1 ), m_audio.play( SfxE::MOVE );
    bool chosen = m_t > 0.3f && m_in.accept();
    for ( int i = 0; i < n; ++i )
    {
        Rectangle r = { x0 + i * ( cw + gap ), y0 + ( i == m_sel ? -8 * k : 0 ), cw, ch };
        if ( CheckCollisionPointRec( GetMousePosition(), r ) )
        {
            if ( m_in.mouseMoved() ) m_sel = i;
            if ( IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) ) m_sel = i, chosen = true;
        }
        drawGood( m_cards[(size_t)i], m_exp.m_pilot[turn], r, i == m_sel );
    }
    float     by = y0 + ch + 14 * k;
    Rectangle none = { W * 0.5f - 330 * k, by, 660 * k, 44 * k };
    if ( CheckCollisionPointRec( GetMousePosition(), none ) )
    {
        if ( m_in.mouseMoved() ) m_sel = n;
        if ( IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) ) m_sel = n, chosen = true;
    }
    if ( m_sel == n ) ui::highlight( none, m_t );
    ui::text( tf( "Keine davon:  +%s Kr", fmt( passBonus( m_cat, m_exp ) ).c_str() ), W * 0.5f, by + 8 * k, 26, m_sel == n ? WHITE : ui::Gold, ui::AlignE::CENTER );
    drawExpPilot( turn, { 40 * k, by + 56 * k, W - 80 * k, H - 62 * k - by - 56 * k } );
    ui::text( tf( "Kredite: %s", fmt( m_exp.m_credits ).c_str() ), W - 40 * k, 128 * k, 30, ui::Gold, ui::AlignE::RIGHT );
    hints( "Links/Rechts: Karte    Runter: keine davon    Eingabe / A: nehmen    Esc / B: beiseitelegen" );
    if ( m_in.back() )
    {
        saveExpedition();
        newDemo();
        go( ScreenE::MAIN );
        return;
    }
    if ( !chosen ) return;
    m_audio.play( m_sel < n ? SfxE::BUY : SfxE::CREDITS );
    takeCard( m_cat, m_exp, m_sel < n ? &m_cards[(size_t)m_sel] : nullptr );
    m_sel = m_sel2 = 0;
    saveExpedition();
    expeditionGo();
}

// ---------------------------------------------------------------------------------------------------- the supply stop

void App::supplyStop( float dt )
{
    drawBackdrop( dt, true );
    float k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    m_shopPilot = std::clamp( m_shopPilot, 0, m_exp.m_pilots - 1 );
    heading( "Versorgung", m_exp.m_pilots > 1 ? tf( "Station %d von %d", m_exp.column() + 1, ExpColumns ) + "  ·  " + tf( "Für Pilot %d", m_shopPilot + 1 )
                                              : tf( "Station %d von %d", m_exp.column() + 1, ExpColumns ) );
    if ( m_exp.m_pilots > 1 && m_in.other() )
    {
        m_shopPilot = 1 - m_shopPilot;
        m_audio.play( SfxE::MOVE );
    }
    ExpPilot         &p = m_exp.m_pilot[m_shopPilot];
    std::vector<Card> goods = supplyGoods( m_cat, m_expMap, m_exp, m_shopPilot );
    // The lines there are: a good, or what a sold one leaves; empty ones are left out.
    std::vector<int>         line;
    std::vector<std::string> items;
    std::vector<bool>        dull;
    auto title = [&]( const Card &c ) -> std::string {
        switch ( c.m_kind )
        {
        case GoodE::PERK: return std::string( T( "Umbau" ) ) + ":  " + T( perkDef( c.m_perk ).m_title );
        case GoodE::FRONT:
        case GoodE::REAR:
        {
            const WeaponDef *g = m_cat.weapon( c.m_item );
            return g ? L( g->m_title, g->m_titleEn ) + "  " + tf( "Stufe %d", c.m_level ) : c.m_item;
        }
        case GoodE::SIDEL:
        case GoodE::SIDER:
        {
            const SidekickDef *g = m_cat.sidekick( c.m_item );
            return std::string( T( c.m_kind == GoodE::SIDEL ? "Linker Begleiter" : "Rechter Begleiter" ) ) + ":  " + ( g ? L( g->m_title, g->m_titleEn ) : c.m_item );
        }
        case GoodE::GEN:
        {
            const GeneratorDef *g = m_cat.generator( c.m_item );
            return std::string( T( "Generator" ) ) + ":  " + ( g ? L( g->m_title, g->m_titleEn ) : c.m_item );
        }
        case GoodE::SHIELD:
        {
            const ShieldDef *g = m_cat.shield( c.m_item );
            return std::string( T( "Schild" ) ) + ":  " + ( g ? L( g->m_title, g->m_titleEn ) : c.m_item );
        }
        default: return std::string( T( "Rumpf flicken" ) ) + "  +" + std::to_string( (int)std::lround( c.m_amount * 100 ) ) + " %";
        }
    };
    for ( int i = 0; i < (int)goods.size(); ++i )
    {
        const Card &c = goods[(size_t)i];
        bool        gone = sold( m_exp, m_shopPilot, i );
        if ( !gone && c.m_kind == GoodE::REPAIR && c.m_amount <= 0 ) continue;
        bool whole = c.m_kind == GoodE::REPAIR && p.m_armor >= 0.999f;
        line.push_back( i );
        items.push_back( gone ? std::string( T( "verkauft" ) ) : title( c ) );
        dull.push_back( gone || whole || c.m_price > m_exp.m_credits );
    }
    items.push_back( T( "Weiterfliegen" ) );
    dull.push_back( false );
    float     size = 28, rowH = ui::height( size ) * 1.45f, mx = 40 * k;
    Rectangle list = { mx, H * 0.18f, W * 0.56f, H * 0.52f };
    ui::panel( list, 0.72f );
    m_sel = std::clamp( m_sel, 0, (int)items.size() - 1 );
    int c = menu( items, list.x + 36 * k, list.y + 24 * k, list.width - 40 * k, m_sel, size, nullptr, false, &dull );
    for ( size_t i = 0; i < line.size(); ++i )
        if ( !sold( m_exp, m_shopPilot, line[i] ) )
            ui::text( tf( "%s Kr", fmt( goods[(size_t)line[i]].m_price ).c_str() ), list.x + list.width - 30 * k, list.y + 24 * k + i * rowH, size - 2,
                      dull[i] ? Color{ 150, 90, 90, 255 } : ui::Gold, ui::AlignE::RIGHT );
    // The good looked at as a card, the pilot under both.
    float dx = list.x + list.width + 20 * k, dw = W - mx - dx;
    if ( m_sel < (int)line.size() && !sold( m_exp, m_shopPilot, line[(size_t)m_sel] ) )
        drawGood( goods[(size_t)line[(size_t)m_sel]], p, { dx, list.y, dw, list.height }, true );
    else
    {
        ui::panel( { dx, list.y, dw, list.height }, 0.5f );
        const char *say = m_sel < (int)line.size() ? "Schon an Bord." : "Leinen los. Was nicht gekauft ist, bleibt hier.";
        float       y = list.y + list.height * 0.42f;
        for ( const std::string &l : ui::wrap( T( say ), dw - 60 * k, 26 ) ) ui::text( l, dx + dw * 0.5f, y, 26, ui::Dim, ui::AlignE::CENTER ), y += 34 * k;
    }
    float by = list.y + list.height + 16 * k;
    drawExpPilot( m_shopPilot, { mx, by, W - 2 * mx, H - 62 * k - by } );
    ui::text( tf( "Kredite: %s", fmt( m_exp.m_credits ).c_str() ), W - mx, 128 * k, 30, ui::Gold, ui::AlignE::RIGHT );
    if ( m_shopMsgT > 0 )
    {
        m_shopMsgT -= dt;
        ui::text( m_shopMsg, list.x + list.width * 0.5f, list.y + list.height - 38 * k, 24, ui::Gold, ui::AlignE::CENTER );
    }
    hints( m_exp.m_pilots > 1 ? "Eingabe / A: kaufen    Tab / Y: anderer Pilot    Esc / B: weiterfliegen" : "Eingabe / A: kaufen    Esc / B: weiterfliegen" );
    if ( c == (int)line.size() || m_in.back() )
    {
        leavePlace( m_exp );
        m_shopMsgT = 0;
        saveExpedition();
        expeditionGo();
        return;
    }
    if ( c < 0 ) return;
    int         g = line[(size_t)c];
    const Card &good = goods[(size_t)g];
    bool        gone = sold( m_exp, m_shopPilot, g );
    if ( buyGood( m_cat, m_exp, m_shopPilot, g, good ) )
    {
        m_audio.play( SfxE::BUY );
        saveExpedition();
        return;
    }
    m_audio.play( SfxE::DENY );
    m_shopMsg = T( gone ? "Schon an Bord." : good.m_kind == GoodE::REPAIR && p.m_armor >= 0.999f ? "Der Rumpf ist heil." : "Nicht genug Kredite." );
    m_shopMsgT = 2.0f;
}

// ---------------------------------------------------------------------------------------------------- incidents

std::string App::effectText( const Effect &e ) const
{
    auto pct = []( float v ) { return std::to_string( (int)std::lround( std::fabs( v ) * 100 ) ) + " %"; };
    switch ( e.m_what )
    {
    case EffectE::ARMOR: return tf( "Panzerung %s", ( ( e.m_a < 0 ? "-" : "+" ) + pct( e.m_a ) ).c_str() );
    case EffectE::CREDITS:
    {
        long long v = (long long)( (double)e.m_a * (double)stopPrice( m_cat, m_exp ) / 10.0 ) * 10;
        return ( v < 0 ? "-" : "+" ) + tf( "%s Kr", fmt( v < 0 ? -v : v ).c_str() );
    }
    case EffectE::PERK: return tf( "ein Umbau (%s)", T( RarityNames[std::clamp( (int)e.m_a, 0, 2 )] ) );
    case EffectE::FRONTUP: return tf( "Frontkanone +%d", (int)e.m_a );
    case EffectE::REARUP: return tf( "Heckwaffe +%d", (int)e.m_a );
    case EffectE::SHIELD: return T( "ein besserer Schild" );
    case EffectE::GEN: return T( "ein besserer Generator" );
    case EffectE::ALERT: return T( "der nächste Flug wird heikler" );
    case EffectE::NONE: break;
    }
    return "";
}

void App::incident( float dt )
{
    drawBackdrop( dt, true );
    float          k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    const ExpNode *nd = m_exp.at( m_expMap );
    if ( !nd )
    {
        go( ScreenE::MAIN );
        return;
    }
    const IncidentDef &d = incidents()[(size_t)nd->m_incident % incidents().size()];
    heading( "Zwischenfall", tf( "Station %d von %d", m_exp.column() + 1, ExpColumns ) );
    float     pw = std::min( W - 80 * k, 1300 * k );
    Rectangle r = { W * 0.5f - pw * 0.5f, H * 0.18f, pw, H * 0.5f };
    ui::panel( r, 0.85f, NodeColors[(int)NodeE::INCIDENT] );
    float x = r.x + 44 * k, y = r.y + 26 * k, w = pw - 88 * k;
    ui::text( d.m_title, x, y, 42, WHITE );
    y += 64 * k;
    for ( const std::string &l : ui::wrap( T( d.m_text ), w, 29 ) )
    {
        ui::text( l, x, y, 29, ui::Ink );
        y += 38 * k;
    }
    y += 26 * k;
    if ( m_exp.m_option >= 0 )
    {
        // The choice made: how it went, and what came of it.
        const IncidentOption &o = d.m_options[std::clamp( m_exp.m_option, 0, d.m_n - 1 )];
        ui::text( o.m_text, x, y, 25, ui::Dim );
        y += 42 * k;
        for ( const std::string &l : ui::wrap( T( m_exp.m_luck ? o.m_then : o.m_else ), w, 29 ) )
        {
            ui::text( l, x, y, 29, m_exp.m_luck ? WHITE : ui::Warn );
            y += 38 * k;
        }
        y += 12 * k;
        std::string what;
        auto        tell = [&]( const std::string &s ) { what += s.empty() ? "" : ( what.empty() ? "" : "   ·   " ) + s; };
        if ( m_exp.m_luck )
        {
            for ( const Effect &e : o.m_do )
                if ( e.m_what != EffectE::PERK ) tell( effectText( e ) );
            for ( int i = 0; i < m_exp.m_pilots; ++i )
                for ( int j = 0; j < PerkCount; ++j )
                    if ( m_exp.m_gained[i][(size_t)j] )
                        tell( ( m_exp.m_pilots > 1 ? tf( "Pilot %d", i + 1 ) + ": " : std::string() ) + T( perkDef( (PerkE)j ).m_title ) );
        }
        else
            tell( effectText( o.m_bad ) );
        ui::text( what, x, y, 26, m_exp.m_luck ? ui::Gold : ui::Warn );
        // What a refit does is said where it is won.
        y += 38 * k;
        for ( int j = 0; j < PerkCount && m_exp.m_luck; ++j )
            if ( m_exp.m_gained[0][(size_t)j] || m_exp.m_gained[1][(size_t)j] )
                for ( const std::string &l : ui::wrap( T( perkDef( (PerkE)j ).m_desc ), w, 22 ) )
                {
                    if ( y + 28 * k > r.y + r.height ) break;
                    ui::text( l, x, y, 22, ui::Dim );
                    y += 28 * k;
                }
    }
    bool chosen = m_t > 0.25f && m_in.accept();
    if ( m_exp.m_option < 0 )
    {
        // The choices, each with what it brings under it.
        if ( m_in.up() ) m_sel = ( m_sel + d.m_n - 1 ) % d.m_n, m_audio.play( SfxE::MOVE );
        if ( m_in.down() ) m_sel = ( m_sel + 1 ) % d.m_n, m_audio.play( SfxE::MOVE );
        m_sel = std::clamp( m_sel, 0, d.m_n - 1 );
        float rowH = 76 * k;
        for ( int i = 0; i < d.m_n; ++i )
        {
            const IncidentOption &o = d.m_options[i];
            bool                  can = canChoose( m_cat, m_exp, o );
            Rectangle             row = { x - 16 * k, y, w + 32 * k, rowH - 8 * k };
            if ( CheckCollisionPointRec( GetMousePosition(), row ) )
            {
                if ( m_in.mouseMoved() ) m_sel = i;
                if ( IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) ) m_sel = i, chosen = true;
            }
            if ( i == m_sel ) ui::highlight( row, m_t );
            std::string what;
            for ( const Effect &e : o.m_do )
                if ( e.m_what != EffectE::NONE ) what += ( what.empty() ? "" : "   ·   " ) + effectText( e );
            if ( what.empty() ) what = T( "nichts geschieht" );
            if ( o.m_risk > 0 ) what += "   ·   " + tf( "Risiko %d %%: %s", (int)std::lround( o.m_risk * 100 ), effectText( o.m_bad ).c_str() );
            if ( !can ) what += "   ·   " + std::string( T( "Nicht genug Kredite." ) );
            ui::text( o.m_text, x, y + 6 * k, 28, !can ? Color{ 110, 118, 132, 255 } : i == m_sel ? WHITE : ui::Ink );
            ui::text( what, x, y + 40 * k, 21, can ? ui::Accent : Color{ 150, 90, 90, 255 } );
            y += rowH;
        }
        hints( "Hoch/Runter: wählen    Eingabe / A: entscheiden    Esc / B: beiseitelegen" );
    }
    else
        hints( "Eingabe / A: weiter    Esc / B: beiseitelegen" );
    float by = r.y + r.height + 16 * k, half = m_exp.m_pilots > 1 ? ( W - 96 * k ) * 0.5f : W - 80 * k;
    for ( int i = 0; i < m_exp.m_pilots; ++i ) drawExpPilot( i, { 40 * k + i * ( half + 16 * k ), by, half, H - 62 * k - by } );
    ui::text( tf( "Kredite: %s", fmt( m_exp.m_credits ).c_str() ), W - 40 * k, 128 * k, 30, ui::Gold, ui::AlignE::RIGHT );
    if ( m_in.back() )
    {
        saveExpedition();
        newDemo();
        go( ScreenE::MAIN );
        return;
    }
    if ( !chosen ) return;
    if ( m_exp.m_option >= 0 )
    {
        m_audio.play( SfxE::OK );
        leavePlace( m_exp );
        saveExpedition();
        expeditionGo();
        return;
    }
    if ( !canChoose( m_cat, m_exp, d.m_options[m_sel] ) )
    {
        m_audio.play( SfxE::DENY );
        return;
    }
    chooseOption( m_cat, m_expMap, m_exp, m_sel );
    m_audio.play( !m_exp.m_luck ? SfxE::HIT : perkTotal( m_exp.m_gained[0] ) > 0 ? SfxE::BUY : SfxE::OK );
    m_t = 0;
    saveExpedition();
}

// ---------------------------------------------------------------------------------------------------- the end

void App::runEnd( float dt )
{
    drawBackdrop( dt, true );
    float k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    const DifficultyDef &d = m_cat.difficulty( m_exp.m_difficulty );
    heading( m_exp.m_won ? "Angekommen" : "Die Expedition ist zu Ende",
             ( m_exp.m_day.empty() ? std::string( T( "Freie Expedition" ) ) : tf( "Expedition des Tages vom %s", m_exp.m_day.c_str() ) ) + "  ·  " +
                 L( d.m_title, d.m_titleEn ) );
    float     mx = 40 * k;
    Rectangle map = { mx, H * 0.18f, W - 2 * mx, H * 0.34f };
    drawExpMap( map, -1 );
    float     y = map.y + map.height + 16 * k, h = H - 62 * k - y, w1 = ( W - 2 * mx ) * 0.42f;
    Rectangle r = { mx, y, w1, h };
    ui::panel( r, 0.72f );
    float ty = r.y + 18 * k;
    auto  row = [&]( const std::string &a, const std::string &b, Color c = ui::Ink ) {
        ui::text( a, r.x + 26 * k, ty, 25, ui::Dim );
        ui::text( b, r.x + r.width - 26 * k, ty, 25, c, ui::AlignE::RIGHT );
        ty += 36 * k;
    };
    int secs = (int)m_exp.m_seconds;
    row( T( "Strecke" ), tf( "Station %d von %d", std::max( 0, m_exp.column() ) + 1, ExpColumns ), m_exp.m_won ? ui::Good : ui::Ink );
    row( T( "Abschnitte geflogen" ), std::to_string( m_exp.m_stretches ) );
    row( T( "Bosse besiegt" ), std::to_string( m_exp.m_bosses ) );
    row( T( "Abschüsse" ), fmt( m_exp.m_kills ) );
    row( T( "Flugzeit" ), std::to_string( secs / 60 ) + ":" + ( secs % 60 < 10 ? "0" : "" ) + std::to_string( secs % 60 ) );
    row( T( "Punkte" ), fmt( m_exp.score() ) + ( m_expBest ? "  ·  " + std::string( T( "Tagesbestwert" ) ) : std::string() ), ui::Gold );
    if ( m_exp.m_won ) row( T( "Restkredite und ein Fünftel obendrauf" ), T( "schon dabei" ), ui::Good );
    float px = r.x + r.width + 16 * k, pw = W - mx - px, half = m_exp.m_pilots > 1 ? ( pw - 16 * k ) * 0.5f : pw;
    for ( int i = 0; i < m_exp.m_pilots; ++i ) drawExpPilot( i, { px + i * ( half + 16 * k ), y, half, h } );
    hints( "Eingabe / A: weiter" );
    if ( m_t > 0.6f && ( m_in.accept() || m_in.back() || IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) ) )
    {
        m_audio.play( SfxE::OK );
        // The name for the list, as in the arcade.
        m_score[0] = m_exp.m_pilot[0].m_score;
        m_score[1] = m_exp.m_pilots > 1 ? m_exp.m_pilot[1].m_score : 0;
        m_players = m_exp.m_pilots;
        m_episode = std::max( 0, m_exp.column() ) + 1;
        m_recPath.clear();
        m_scoreKey = diffKey();
        m_name = "PILOT";
        m_nameCursor = 0;
        go( m_prof.place( m_scoreKey, m_score[0] + m_score[1] ) >= 0 ? ScreenE::NAME : ScreenE::EXPEDITION );
    }
}

// ---------------------------------------------------------------------------------------------------- pictures

ScreenE App::showExpedition( const std::string &what )
{
    // A run some way in, for a picture: "route", "cards", "supply", "incident", "runend" and their ":seed"; "2" at the
    // end of the name for two pilots. The stretches are not flown, the cards taken as they come.
    std::string kind = what.substr( 0, what.find( ':' ) );
    uint32_t    seed = what.find( ':' ) == std::string::npos ? 7u : (uint32_t)strtoul( what.c_str() + what.find( ':' ) + 1, nullptr, 10 );
    bool        two = !kind.empty() && kind.back() == '2';
    if ( two ) kind.pop_back();
    m_mode = ModeE::EXPEDITION;
    m_players = two ? 2 : 1;
    int ship[2] = { 0, 1 };
    m_exp = beginExpedition( m_cat, seed, 2, m_players, ship );
    m_expMap = expeditionMap( m_cat, seed );
    m_exp.m_credits = 5200;
    ExpPhaseE want = kind == "cards" ? ExpPhaseE::CARDS : kind == "supply" ? ExpPhaseE::SUPPLY : kind == "incident" || kind == "outcome" ? ExpPhaseE::INCIDENT
                                                                                                                                     : ExpPhaseE::ROUTE;
    for ( int guard = 0; guard < 60; ++guard )
    {
        int c = m_exp.column();
        if ( c >= 5 && m_exp.m_phase == want ) break;
        if ( c >= ExpColumns - 2 && m_exp.m_phase == ExpPhaseE::ROUTE ) break;
        if ( m_exp.m_phase == ExpPhaseE::ROUTE )
        {
            std::vector<int> open = m_exp.open( m_expMap );
            int              best = open[(size_t)c % open.size()];
            for ( int i : open )
            {
                NodeE k = m_expMap.m_cols[(size_t)c + 1][(size_t)i].m_kind;
                if ( c >= 4 && ( ( want == ExpPhaseE::SUPPLY && k == NodeE::SUPPLY ) || ( want == ExpPhaseE::INCIDENT && k == NodeE::INCIDENT ) ) ) best = i;
            }
            enterNode( m_expMap, m_exp, best );
            if ( isFlight( m_exp.at( m_expMap )->m_kind ) )
            {
                ++m_exp.m_stretches;
                m_exp.m_kills += 140;
                m_exp.m_seconds += 74;
                m_exp.m_phase = ExpPhaseE::CARDS;
                for ( ExpPilot &p : m_exp.m_pilot ) p.m_armor = 0.35f + 0.5f * p.m_armor, p.m_score += 31240;
            }
        }
        else if ( m_exp.m_phase == ExpPhaseE::CARDS )
        {
            std::vector<Card> cards = expeditionCards( m_cat, m_expMap, m_exp, m_exp.m_turn );
            takeCard( m_cat, m_exp, &cards[(size_t)( c + guard ) % cards.size()] );
        }
        else
            leavePlace( m_exp );
    }
    if ( kind == "outcome" ) chooseOption( m_cat, m_expMap, m_exp, 0 );
    if ( kind == "runend" )
    {
        m_exp.m_phase = ExpPhaseE::OVER;
        m_exp.m_bosses = 2;
    }
    if ( kind == "expause" )
    {
        // A stretch in flight, paused: the refits beside the pause menu.
        std::vector<int> open = m_exp.open( m_expMap );
        enterNode( m_expMap, m_exp, open[0] );
        m_cat.m_levels["expedition"] = expeditionLevel( m_cat, expeditionHeader( m_expMap, m_exp ).m_stretch );
        startMission( "expedition" );
        for ( int i = 0; i < 60 * 14; ++i )
        {
            PlayerInput in[2] = { autopilot( m_world, 0 ), two ? autopilot( m_world, 1 ) : PlayerInput() };
            m_world.step( in );
            m_view.events( m_world );
        }
        m_introT = 10.0f;
        m_paused = true;
        return ScreenE::PLAY;
    }
    expeditionGo();
    return m_screen;
}

}   // namespace zenith
