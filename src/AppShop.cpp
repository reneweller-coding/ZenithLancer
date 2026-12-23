/**
 * @file AppShop.cpp
 * @brief The workshop between the campaign's missions: hulls, front and rear guns (with their eleven power
 *        levels), the two sidekicks, generators, shields and specials. What is fitted is traded in at its full
 *        value. A test range beside it shows the chosen piece firing.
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

const char *TabNames[] = { "Rumpf", "Frontkanone", "Heckkanone", "Begleiter links", "Begleiter rechts", "Generator", "Schild", "Spezial" };
constexpr int Tabs = 8;

/** @brief One line of the workshop's list. */
struct Row
{
    std::string m_name;      ///< the good ("" none, "#power" the power level)
    std::string m_title;
    int         m_price = 0;
    bool        m_fitted = false;
};

float dps( const WeaponDef &w, int lv, int mode ) { return weaponDps( w, lv, mode ); }

}   // namespace

Loadout App::previewLoad() const
{
    return m_camp.m_load;
}

void App::previewSetup()
{
    m_shopWorld.begin( &m_cat, nullptr, ModeE::PREVIEW, 2, 7 );
    m_preview.setTheme( m_cat, "range", 3 );
    m_preview.setView( { FieldW * 0.5f, 470.0f }, 250.0f );
    m_preview.reset();
}

void App::shop( float dt )
{
    float k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    DrawRectangleGradientV( 0, 0, (int)W, (int)H, { 10, 16, 30, 255 }, { 2, 4, 10, 255 } );
    // The campaign for two: each pilot has gear and money of their own; Tab or Y serves the other one.
    bool two = m_camp.m_coop;
    if ( !two ) m_shopPilot = 0;
    if ( two && m_in.other() )
    {
        m_shopPilot = 1 - m_shopPilot;
        m_item = 0;
        m_previewKey.clear();
        m_audio.play( SfxE::MOVE );
    }
    heading( "Werkstatt", two ? tf( "Quills fliegender Basar  ·  Pilot %d", m_shopPilot + 1 ) : std::string( T( "Quills fliegender Basar" ) ) );
    Loadout   &o = m_shopPilot ? m_camp.m_load2 : m_camp.m_load;
    long long &money = m_shopPilot ? m_camp.m_credits2 : m_camp.m_credits;
    // The tabs.
    if ( m_in.prevTab() )
    {
        m_tab = ( m_tab + Tabs - 1 ) % Tabs;
        m_item = 0;
        m_audio.play( SfxE::MOVE );
    }
    if ( m_in.nextTab() )
    {
        m_tab = ( m_tab + 1 ) % Tabs;
        m_item = 0;
        m_audio.play( SfxE::MOVE );
    }
    float tx = 60 * k, ty = 200 * k;
    for ( int t = 0; t < Tabs; ++t )
    {
        Rectangle r = { tx, ty + t * 56 * k, 300 * k, 48 * k };
        if ( CheckCollisionPointRec( GetMousePosition(), r ) && IsMouseButtonPressed( MOUSE_BUTTON_LEFT ) )
        {
            m_tab = t;
            m_item = 0;
        }
        if ( t == m_tab ) ui::highlight( r, m_t );
        ui::text( TabNames[t], r.x + 16 * k, r.y + 8 * k, 28, t == m_tab ? WHITE : ui::Dim );
    }
    ui::text( "Q / E oder LB / RB", tx + 16 * k, ty + Tabs * 56 * k + 10 * k, 20, ui::Dim );

    // The list of the tab's goods.
    std::vector<Row> rows;
    auto value = [&]( const std::string &n ) -> int {
        if ( const WeaponDef *w = m_cat.weapon( n ) ) return weaponValue( *w, n == o.m_front ? o.m_frontLv : n == o.m_rear ? o.m_rearLv : 1 );
        if ( const ShipDef *s = m_cat.ship( n ) ) return s->m_price;
        if ( const SidekickDef *s = m_cat.sidekick( n ) ) return s->m_price;
        if ( const GeneratorDef *g = m_cat.generator( n ) ) return g->m_price;
        if ( const ShieldDef *s = m_cat.shield( n ) ) return s->m_price;
        if ( const SpecialDef *s = m_cat.special( n ) ) return s->m_price;
        return 0;
    };
    std::string *slot = nullptr;
    switch ( m_tab )
    {
    case 0:
        slot = &o.m_ship;
        for ( const auto &[n, s] : m_cat.m_ships )
            if ( available( n, s.m_tier, s.m_hidden ) ) rows.push_back( { n, L( s.m_title, s.m_titleEn ), s.m_price, n == o.m_ship } );
        break;
    case 1:
    case 2:
    {
        slot = m_tab == 1 ? &o.m_front : &o.m_rear;
        const WeaponDef *cur = slot->empty() ? nullptr : m_cat.weapon( *slot );
        if ( cur ) rows.push_back( { "#power", "Leistung", 0, false } );
        if ( m_tab == 2 ) rows.push_back( { "", "– keine –", 0, o.m_rear.empty() } );
        for ( const auto &[n, w] : m_cat.m_weapons )
            if ( w.m_slot == ( m_tab == 1 ? "front" : "rear" ) && available( n, w.m_tier, w.m_hidden ) )
                rows.push_back( { n, L( w.m_title, w.m_titleEn ), w.m_price, n == *slot } );
        break;
    }
    case 3:
    case 4:
        slot = m_tab == 3 ? &o.m_sideL : &o.m_sideR;
        rows.push_back( { "", "– keiner –", 0, slot->empty() } );
        for ( const auto &[n, s] : m_cat.m_sidekicks )
            if ( available( n, s.m_tier, s.m_hidden ) ) rows.push_back( { n, L( s.m_title, s.m_titleEn ), s.m_price, n == *slot } );
        break;
    case 5:
        slot = &o.m_gen;
        for ( const auto &[n, g] : m_cat.m_generators )
            if ( available( n, g.m_tier, g.m_hidden ) ) rows.push_back( { n, L( g.m_title, g.m_titleEn ), g.m_price, n == o.m_gen } );
        break;
    case 6:
        slot = &o.m_shield;
        for ( const auto &[n, s] : m_cat.m_shields )
            if ( available( n, s.m_tier, s.m_hidden ) ) rows.push_back( { n, L( s.m_title, s.m_titleEn ), s.m_price, n == o.m_shield } );
        break;
    case 7:
        slot = &o.m_special;
        rows.push_back( { "", "– keines –", 0, o.m_special.empty() } );
        for ( const auto &[n, s] : m_cat.m_specials )
            if ( available( n, s.m_tier, s.m_hidden ) ) rows.push_back( { n, L( s.m_title, s.m_titleEn ), s.m_price, n == o.m_special } );
        break;
    }
    std::stable_sort( rows.begin(), rows.end(), []( const Row &a, const Row &b ) {
        bool fa = a.m_name.empty() || a.m_name[0] == '#', fb = b.m_name.empty() || b.m_name[0] == '#';
        if ( fa != fb ) return fa;
        return a.m_price < b.m_price;
    } );
    int n = (int)rows.size();
    m_item = std::clamp( m_item, 0, std::max( 0, n - 1 ) );
    if ( m_in.up() && n > 0 )
    {
        m_item = ( m_item + n - 1 ) % n;
        m_audio.play( SfxE::MOVE );
    }
    if ( m_in.down() && n > 0 )
    {
        m_item = ( m_item + 1 ) % n;
        m_audio.play( SfxE::MOVE );
    }
    Rectangle list = { 400 * k, 190 * k, 760 * k, H - 330 * k };
    ui::panel( list, 0.7f );
    float rowH = 50 * k;
    int   rowsFit = std::max( 1, (int)( ( list.height - 20 * k ) / rowH ) );
    int   first = std::clamp( m_item - rowsFit / 2, 0, std::max( 0, n - rowsFit ) );
    long long credits = money;
    int curValue = slot && !slot->empty() ? value( *slot ) : 0;
    for ( int i = first; i < std::min( n, first + rowsFit ); ++i )
    {
        const Row &rw = rows[(size_t)i];
        float     y = list.y + 12 * k + ( i - first ) * rowH;
        Rectangle r = { list.x + 10 * k, y, list.width - 20 * k, rowH - 6 * k };
        if ( CheckCollisionPointRec( GetMousePosition(), r ) && m_in.mouseMoved() ) m_item = i;
        if ( i == m_item ) ui::highlight( r, m_t );
        if ( rw.m_name == "#power" )
        {
            const WeaponDef *w = m_cat.weapon( *slot );
            int &lv = m_tab == 1 ? o.m_frontLv : o.m_rearLv;
            ui::text( "Leistung", r.x + 16 * k, y + 8 * k, 26, ui::Ink );
            ui::pips( r.x + 170 * k, y + 10 * k, lv, 11, 14, m_tab == 1 ? Color{ 120, 210, 255, 255 } : Color{ 255, 190, 90, 255 } );
            if ( w && lv < 11 ) ui::text( tf( "+%s Kr", fmt( upgradePrice( *w, lv ) ).c_str() ), r.x + r.width - 16 * k, y + 8 * k, 24, ui::Gold, ui::AlignE::RIGHT );
            continue;
        }
        int   cost = rw.m_price - curValue;
        Color c = rw.m_fitted ? ui::Good : ( !rw.m_name.empty() && cost > credits ) ? Color{ 150, 90, 90, 255 } : ui::Ink;
        ui::text( rw.m_title, r.x + 16 * k, y + 8 * k, 26, c );
        if ( rw.m_fitted )
            ui::text( "eingebaut", r.x + r.width - 16 * k, y + 8 * k, 24, ui::Good, ui::AlignE::RIGHT );
        else if ( !rw.m_name.empty() )
            ui::text( tf( "%s Kr", fmt( rw.m_price ).c_str() ), r.x + r.width - 16 * k, y + 8 * k, 24, cost > credits ? Color{ 150, 90, 90, 255 } : ui::Gold, ui::AlignE::RIGHT );
    }

    // The selected good: its numbers and what it does.
    const Row *sel = n > 0 ? &rows[(size_t)m_item] : nullptr;
    Rectangle info = { 1180 * k, 190 * k, W - 1240 * k, 300 * k };
    Rectangle prev = { 1180 * k, 500 * k, W - 1240 * k, H - 640 * k };
    bool wide = info.width > 300 * k;
    if ( !wide )
    {
        info = { list.x, list.y + list.height - 200 * k, list.width, 0 };
        prev = { 0, 0, 0, 0 };
    }
    ui::text( tf( "Kredite: %s", fmt( credits ).c_str() ), W - 60 * k, 140 * k, 34, ui::Gold, ui::AlignE::RIGHT );
    Loadout test = o;
    if ( sel && wide )
    {
        ui::panel( info, 0.7f );
        float x = info.x + 24 * k, y = info.y + 18 * k;
        std::vector<std::string> lines;
        std::string desc;
        std::string name = sel->m_name == "#power" ? *slot : sel->m_name;
        if ( m_tab == 0 )
        {
            if ( const ShipDef *s = m_cat.ship( name ) )
            {
                desc = L( s->m_desc, s->m_descEn );
                lines.push_back( tf( "Panzerung %d    Tempo %d", (int)s->m_armor, (int)s->m_speed ) );
                lines.push_back( s->m_genBonus > 0 ? tf( "Trefferzone %d    Generator +%d %%", (int)s->m_radius, (int)( s->m_genBonus * 100 ) )
                                                   : tf( "Trefferzone %d", (int)s->m_radius ) );
                test.m_ship = name;
            }
        }
        else if ( m_tab == 1 || m_tab == 2 )
        {
            if ( const WeaponDef *w = m_cat.weapon( name ) )
            {
                desc = L( w->m_desc, w->m_descEn );
                int lv = name == *slot ? ( m_tab == 1 ? o.m_frontLv : o.m_rearLv ) : 1;
                char buf[160];
                float energy = w->m_energy.at( ( lv - 1 ) / 10.0f ) * w->m_rate.at( ( lv - 1 ) / 10.0f );
                if ( w->m_modes > 1 )
                {
                    snprintf( buf, sizeof( buf ), T( "Stufe %d:  ~%d / ~%d Schaden/s (%s / %s)    Energie %.0f/s" ), lv, (int)dps( *w, lv, 1 ),
                              (int)dps( *w, lv, 2 ), L( w->m_mode1, w->m_mode1En ).c_str(), L( w->m_mode2, w->m_mode2En ).c_str(), energy );
                    lines.push_back( buf );
                    snprintf( buf, sizeof( buf ), T( "Stufe 11: ~%d / ~%d Schaden/s" ), (int)dps( *w, 11, 1 ), (int)dps( *w, 11, 2 ) );
                }
                else
                {
                    snprintf( buf, sizeof( buf ), T( "Stufe %d:  ~%d Schaden/s    Energie %.0f/s" ), lv, (int)dps( *w, lv, 1 ), energy );
                    lines.push_back( buf );
                    snprintf( buf, sizeof( buf ), T( "Stufe 11: ~%d Schaden/s" ), (int)dps( *w, 11, 1 ) );
                }
                lines.push_back( buf );
                if ( m_tab == 1 ) test.m_front = name, test.m_frontLv = lv;
                else test.m_rear = name, test.m_rearLv = lv;
            }
        }
        else if ( m_tab == 3 || m_tab == 4 )
        {
            if ( const SidekickDef *s = m_cat.sidekick( name ) )
            {
                desc = L( s->m_desc, s->m_descEn );
                char buf[160];
                std::string ammo = s->m_ammo > 0 ? tf( "%d Schuss", s->m_ammo ) : std::string( T( s->m_charge > 0 ? "lädt auf" : "ohne Munitionsgrenze" ) );
                snprintf( buf, sizeof( buf ), T( "%.1f Schuss/s    %s    %s" ), s->m_rate, T( s->m_aim == "nearest" ? "zielt selbst" : "feuert nach vorn" ),
                          ammo.c_str() );
                lines.push_back( buf );
                ( m_tab == 3 ? test.m_sideL : test.m_sideR ) = name;
            }
            else
                ( m_tab == 3 ? test.m_sideL : test.m_sideR ) = "";
        }
        else if ( m_tab == 5 )
        {
            if ( const GeneratorDef *g = m_cat.generator( name ) )
            {
                desc = L( g->m_desc, g->m_descEn );
                lines.push_back( tf( "Leistung %d je Sekunde    Speicher %d", (int)g->m_power, (int)g->m_capacity ) );
                test.m_gen = name;
            }
        }
        else if ( m_tab == 6 )
        {
            if ( const ShieldDef *s = m_cat.shield( name ) )
            {
                desc = L( s->m_desc, s->m_descEn );
                char buf[160];
                snprintf( buf, sizeof( buf ), T( "Stärke %d    lädt %.1f/s    kostet %.1f Energie je Punkt" ), (int)s->m_max, s->m_regen, s->m_cost );
                lines.push_back( buf );
                test.m_shield = name;
            }
        }
        else if ( m_tab == 7 )
        {
            if ( const SpecialDef *s = m_cat.special( name ) )
            {
                desc = L( s->m_desc, s->m_descEn );
                lines.push_back( tf( "%d Ladungen je Einsatz", s->m_charges ) );
                test.m_special = name;
            }
        }
        ui::text( sel->m_title, x, y, 32, WHITE );
        y += 46 * k;
        for ( const std::string &l : lines )
        {
            ui::text( l, x, y, 22, ui::Accent );
            y += 30 * k;
        }
        for ( const std::string &l : ui::wrap( desc, info.width - 48 * k, 22 ) )
        {
            if ( y > info.y + info.height - 30 * k ) break;
            ui::text( l, x, y, 22, ui::Ink );
            y += 28 * k;
        }
    }

    // The test range: the loadout with the selected good, firing at targets.
    if ( wide && prev.height > 100 * k )
    {
        std::string key = test.m_ship + test.m_front + std::to_string( test.m_frontLv ) + test.m_rear + std::to_string( test.m_rearLv ) +
                          test.m_sideL + test.m_sideR + test.m_gen + test.m_shield;
        if ( key != m_previewKey )
        {
            m_previewKey = key;
            previewSetup();
            m_shopWorld.addPlayer( 0, test, 0 );
            m_shopWorld.m_players[0].m_pos.y = 640.0f;
            m_shopWorld.m_players[0].m_invuln = 0.0f;   // no blinking on the test range
            m_shopMotion.reset();
            m_previewT = 0;
        }
        static EnemyDef target;
        if ( target.m_name.empty() )
        {
            target.m_name = "target";
            target.m_model = m_cat.model( "target" ) ? "target" : "drone";
            target.m_hp = 60;
            target.m_radius = 18;
            target.m_score = 0;
            target.m_face = "down";
            target.m_path.m_key = "still";
        }
        // Keep five targets standing across the upper field.
        int alive = 0;
        for ( const Enemy &e : m_shopWorld.m_enemies )
            if ( !e.m_dead && !e.m_gone ) ++alive;
        if ( alive < 5 && (int)( m_previewT * 60 ) % 20 == 0 )
        {
            Line still;
            still.m_kv["path"] = "still";
            int i = m_shopWorld.spawn( &target, { 160.0f + ( m_shopWorld.m_nextId % 5 ) * 100.0f, 260.0f + ( m_shopWorld.m_nextId % 3 ) * 60.0f }, &still );
            if ( i >= 0 ) m_shopWorld.m_enemies[(size_t)i].m_entered = true;
        }
        m_previewT += dt;
        PlayerInput in[2];
        in[0].m_fire = true;
        in[0].m_x = std::sin( m_previewT * 1.3f ) * 0.6f;
        in[0].m_y = 0;
        static float acc = 0;
        acc += dt;
        int steps = 0;
        while ( acc >= Dt && steps++ < 4 )
        {
            m_shopWorld.m_players[0].m_armor = m_shopWorld.m_players[0].m_armorMax;
            m_shopMotion.keep( m_shopWorld );
            m_shopWorld.step( in );
            m_preview.events( m_shopWorld );
            acc -= Dt;
        }
        if ( acc > Dt ) acc = 0;
        const World &shown = m_shopMotion.at( m_shopWorld, acc / Dt );
        m_preview.update( shown, dt );
        // Below the tabs the ship from close by, with what it carries mounted on it.
        Rectangle near = { tx, ty + Tabs * 56 * k + 48 * k, 300 * k, 0 };
        near.height = list.y + list.height - near.y;
        if ( near.height > 120 * k )
        {
            const Vector2 view = m_preview.viewCenter();
            const float   half = m_preview.viewHalfH(), fore = m_preview.m_foreAmount;
            m_preview.m_foreAmount = 0.0f;   // nothing between it and the eye
            m_preview.setView( shown.m_players[0].m_pos, 46.0f );
            m_preview.draw( shown, m_cat );
            m_preview.setView( view, half );
            m_preview.m_foreAmount = fore;
            const Texture2D &t = m_preview.output().texture;
            float            w = (float)t.width, h = std::min( (float)t.height, w * near.height / near.width );
            DrawTexturePro( t, { 0, ( t.height - h ) * 0.5f, w, -h }, near, { 0, 0 }, 0, WHITE );
            DrawRectangleLinesEx( near, 2 * k, { 90, 170, 230, 160 } );
        }
        m_preview.draw( shown, m_cat );
        float     s = std::min( prev.width / m_preview.width(), prev.height / m_preview.height() );
        Rectangle dst = { prev.x + ( prev.width - m_preview.width() * s ) * 0.5f, prev.y, m_preview.width() * s, m_preview.height() * s };
        m_preview.present( dst );
        DrawRectangleLinesEx( dst, 2 * k, { 90, 170, 230, 160 } );
        ui::text( "Testgelände", dst.x + 12 * k, dst.y + 8 * k, 20, ui::Dim );
    }

    // Buying, fitting, the power level.
    if ( m_shopMsgT > 0 )
    {
        m_shopMsgT -= dt;
        ui::text( m_shopMsg, list.x + list.width * 0.5f, list.y + list.height + 16 * k, 26, ui::Gold, ui::AlignE::CENTER );
    }
    hints( two ? "Hoch/Runter: wählen    Eingabe / A: kaufen    Links/Rechts: Leistung    Tab / Y: anderer Pilot    Esc / B: fertig"
               : "Hoch/Runter: wählen    Eingabe / A: kaufen und einbauen    Links/Rechts: Leistung    Esc / B: fertig" );
    if ( m_in.back() )
    {
        saveCampaign();
        m_previewKey.clear();
        go( ScreenE::PLAN );
        return;
    }
    if ( !sel || !slot ) return;
    auto say = [&]( const std::string &s ) {
        m_shopMsg = s;
        m_shopMsgT = 2.0f;
    };
    if ( sel->m_name == "#power" )
    {
        const WeaponDef *w = m_cat.weapon( *slot );
        int &lv = m_tab == 1 ? o.m_frontLv : o.m_rearLv;
        if ( w && ( m_in.right() || m_in.accept() ) )
        {
            if ( lv >= 11 ) say( "Höchste Stufe erreicht." );
            else if ( upgradePrice( *w, lv ) > money )
            {
                say( "Nicht genug Kredite." );
                m_audio.play( SfxE::DENY );
            }
            else
            {
                m_feats.add( "spent", upgradePrice( *w, lv ) );
                money -= upgradePrice( *w, lv );
                ++lv;
                if ( m_tab == 1 ) m_feats.max( "max_front", lv );
                checkFeats();
                m_audio.play( SfxE::BUY );
            }
        }
        if ( w && m_in.left() && lv > 1 )
        {
            --lv;
            money += upgradePrice( *w, lv );
            m_audio.play( SfxE::BACK );
        }
        return;
    }
    if ( m_in.accept() && !sel->m_fitted )
    {
        int cost = sel->m_price - curValue;
        if ( !sel->m_name.empty() && cost > money )
        {
            say( "Nicht genug Kredite." );
            m_audio.play( SfxE::DENY );
            return;
        }
        money -= cost;
        if ( cost > 0 ) m_feats.add( "spent", cost );
        *slot = sel->m_name;
        if ( m_tab == 1 ) o.m_frontLv = 1;
        if ( m_tab == 2 ) o.m_rearLv = 1;
        if ( !sel->m_name.empty() ) m_camp.m_owned.insert( sel->m_name );
        m_audio.play( SfxE::BUY );
        say( sel->m_name.empty() ? std::string( T( "Ausgebaut." ) ) : tf( "%s eingebaut.", sel->m_title.c_str() ) );
    }
}

}   // namespace zenith
