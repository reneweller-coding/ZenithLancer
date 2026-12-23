/**
 * @file Fleet.cpp
 * @brief The capital ships between the ground and the field: planned from the mission's seed, drawn dim and hazed, their
 *        battles' shots, fires and wrecks.
 * @author Rene Weller
 */
#include "Fleet.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

enum FleetLocE : int
{
    L_SUN, L_SUNCOL, L_AMBUP, L_AMBDOWN, L_CAM, L_HAZE, L_LOOK, L_CUT, L_SHRECT, L_SHY, L_SHON, L_HOLES, L_HOLEN, L_COUNT
};
const char *FleetLocNames[L_COUNT] = { "sunDir", "sunColor", "ambUp", "ambDown", "camPos", "haze", "look", "cut", "shadowRect", "shadowY", "shadowOn", "holes", "holeCount" };

const char *FleetVs = R"(#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
out vec3 fragPos;
out vec3 fragNormal;
out vec3 fragLocal;
out vec4 fragColor;
void main()
{
    fragPos = ( matModel * vec4( vertexPosition, 1.0 ) ).xyz;
    fragNormal = normalize( ( matNormal * vec4( vertexNormal, 0.0 ) ).xyz );
    fragLocal = vertexPosition;
    fragColor = vertexColor;
    gl_Position = mvp * vec4( vertexPosition, 1.0 );
}
)";

// Lit like the ground, not like what flies: no highlights that bloom, greyer, darker, hazed.
const char *FleetFs = R"(#version 330
in vec3 fragPos;
in vec3 fragNormal;
in vec3 fragLocal;
in vec4 fragColor;
uniform sampler2D texture1;   // the shadows of what flies above it (green)
uniform vec3 sunDir;
uniform vec3 sunColor;
uniform vec3 ambUp;
uniform vec3 ambDown;
uniform vec3 camPos;
uniform vec4 haze;            // the air's colour, how much of it lies before the ship
uniform vec4 look;            // brightness, saturation, its lamps (0 dead .. 1), scorched (0..1)
uniform vec4 cut;             // a broken half: where along the hull, which side stays (0 whole), a seed, how hot the edge is
uniform vec4 shadowRect;
uniform float shadowY;
uniform float shadowOn;
uniform vec4 holes[12];       // the enemies on the ground below: field x, y, radius (the hull thins out over them)
uniform int holeCount;
out vec4 finalColor;
float h31( vec3 p ) { p = fract( p * 0.1031 ); p += dot( p, p.zyx + 31.32 ); return fract( ( p.x + p.y ) * p.z ); }
float n3( vec3 p )
{
    vec3 i = floor( p ), f = fract( p );
    f = f * f * ( 3.0 - 2.0 * f );
    return mix( mix( mix( h31( i ), h31( i + vec3( 1, 0, 0 ) ), f.x ), mix( h31( i + vec3( 0, 1, 0 ) ), h31( i + vec3( 1, 1, 0 ) ), f.x ), f.y ),
                mix( mix( h31( i + vec3( 0, 0, 1 ) ), h31( i + vec3( 1, 0, 1 ) ), f.x ), mix( h31( i + vec3( 0, 1, 1 ) ), h31( i + vec3( 1, 1, 1 ) ), f.x ), f.y ), f.z );
}
void main()
{
    float edge = 1.0;
    if ( cut.y != 0.0 )
    {
        // Torn, not sawn: the edge wanders with the hull's own noise.
        float torn = cut.x + ( n3( vec3( fragLocal.xy * 0.09, cut.z ) ) - 0.5 ) * 46.0 + ( n3( vec3( fragLocal.xy * 0.4, cut.z + 7.0 ) ) - 0.5 ) * 10.0;
        edge = ( torn - fragLocal.z ) * cut.y;
        if ( edge < 0.0 ) discard;
    }
    vec3 n = normalize( fragNormal );
    vec3 alb = fragColor.rgb;
    float lum = dot( alb, vec3( 0.3, 0.59, 0.11 ) );
    alb *= min( 1.0, 0.62 / max( lum, 0.05 ) );   // no white decks
    float sc = look.w * smoothstep( 0.42, 0.62, n3( fragLocal * 0.035 + 3.0 ) );
    alb *= 1.0 - 0.75 * sc;
    float ndl = dot( n, -sunDir );
    float sun = 1.0;
    if ( shadowOn > 0.5 )
    {
        vec2 q = fragPos.xz + sunDir.xz * ( ( shadowY - fragPos.y ) / sunDir.y );
        vec2 uv = ( q - shadowRect.xy ) / shadowRect.zw;
        vec2 t = 1.5 / vec2( textureSize( texture1, 0 ) );
        float s = ( texture( texture1, uv + t ).g + texture( texture1, uv - t ).g + texture( texture1, uv + vec2( t.x, -t.y ) ).g
                    + texture( texture1, uv + vec2( -t.x, t.y ) ).g ) * 0.25;
        sun = 1.0 - 0.7 * s * step( 0.0, uv.x ) * step( uv.x, 1.0 ) * step( 0.0, uv.y ) * step( uv.y, 1.0 );
    }
    vec3 lit = mix( ambDown, ambUp, n.y * 0.5 + 0.5 ) + sunColor * max( ( ndl + 0.15 ) / 1.15, 0.0 ) * sun;
    vec3 v = normalize( camPos - fragPos );
    float sheen = pow( max( dot( n, normalize( v - sunDir ) ), 0.0 ), 18.0 ) * 0.1 * sun;
    vec3 col = ( alb * lit + sunColor * sheen ) * look.x;
    col = mix( vec3( dot( col, vec3( 0.3, 0.59, 0.11 ) ) ), col, look.y );
    float peak = max( col.r, max( col.g, col.b ) );
    float most = 0.5 * look.x;
    if ( peak > most ) col *= ( most + 0.14 * ( 1.0 - exp( -( peak - most ) * 2.5 ) ) ) / peak;
    // Lamps, windows and nozzles: seen, but never glaring.
    col += fragColor.rgb * fragColor.a * 0.38 * look.z * ( 1.0 - sc );
    if ( cut.y != 0.0 ) col += vec3( 1.0, 0.36, 0.08 ) * cut.w * exp( -edge * 0.16 ) * ( 0.5 + 0.5 * n3( fragLocal * 0.3 ) );
    col = mix( col, haze.rgb, haze.a );
    // What can shoot from the ground must be seen: the hull over it is only a veil.
    vec2 f = camPos.xz + ( fragPos.xz - camPos.xz ) * camPos.y / ( camPos.y - fragPos.y );
    float a = 1.0;
    for ( int i = 0; i < holeCount; ++i ) a = min( a, smoothstep( 0.75, 1.45, length( f - holes[i].xy ) / holes[i].z ) );
    finalColor = vec4( col, 0.16 + 0.84 * a );
}
)";

constexpr float ShotSpeed = 480.0f;   ///< world units a second

Vector3 v3( Color c, float k = 1.0f ) { return { c.r / 255.0f * k, c.g / 255.0f * k, c.b / 255.0f * k }; }

/** @brief A random number of its own for a thing with two numbers (0..1). */
float pick( int a, int b, uint32_t seed )
{
    uint32_t h = (uint32_t)a * 374761393u + (uint32_t)b * 668265263u + seed * 2246822519u;
    h = ( h ^ ( h >> 13 ) ) * 1274126177u;
    return ( ( h ^ ( h >> 16 ) ) & 0xffffff ) / 16777215.0f;
}

/** @return how much a layer this deep shrinks on the screen */
float shrink( float depth ) { return CamHeight / ( CamHeight + depth ); }

}   // namespace

void Fleet::unload()
{
    if ( !m_ready ) return;
    UnloadShader( m_shader );
    MemFree( m_mat.maps );
    m_mat = {};
    m_shader = {};
    m_ready = false;
}

bool Fleet::make( Passage &p, const Line &l, const World &w, Forge &forge, Rng &r )
{
    const Catalog &cat = *w.m_cat;
    std::string    kind = l.arg( 0 );
    float          amount = clampf( l.argNum( 1, 0.5f ), 0.05f, 1.0f );
    // One of a side's ships for a role, by its weight.
    auto take = [&]( const std::string &side, std::initializer_list<const char *> roles ) -> const CapitalDef * {
        float             sum = 0.0f;
        const CapitalDef *last = nullptr;
        for ( int pass = 0; pass < 2; ++pass )
        {
            float at = pass == 0 ? 0.0f : r.unit() * sum;
            for ( const auto &[n, c] : cat.m_capitals )
            {
                // A role named twice counts twice.
                float share = 0.0f;
                for ( const char *q : roles ) share += c.does( q ) ? c.m_weight : 0.0f;
                if ( c.m_side != side || share <= 0.0f ) continue;
                last = &c;
                if ( pass == 0 ) sum += share;
                else if ( ( at -= share ) <= 0.0f ) return &c;
            }
            if ( sum <= 0.0f ) return nullptr;
        }
        return last;
    };
    auto add1 = [&]( const CapitalDef *d, int team ) -> Ship * {
        if ( !d || p.m_ships.size() >= 8 ) return nullptr;
        Ship s;
        s.m_def = d;
        s.m_team = team;
        s.m_phase = r.unit();
        s.m_reach = std::max( 40.0f, forge.get( cat, d->m_name ).m_radius );
        if ( const ModelDef *md = cat.model( d->m_name ) )
            for ( const Line &q : md->m_parts )
                if ( q.m_key == "light" && s.m_lampAt.size() < 14 )
                {
                    Vector3 at = { q.num( "x" ) * md->m_scale, q.num( "y" ) * md->m_scale, q.num( "z" ) * md->m_scale };
                    s.m_lampAt.push_back( at );
                    s.m_lampCol.push_back( q.color( "color", { 255, 220, 140, 255 } ) );
                    if ( q.integer( "mirror", 0 ) == 0 ) continue;
                    s.m_lampAt.push_back( { -at.x, at.y, at.z } );
                    s.m_lampCol.push_back( s.m_lampCol.back() );
                }
        p.m_ships.push_back( s );
        return &p.m_ships.back();
    };
    // How deep: over a ground close under the field, above its towers; in space deeper and at many depths.
    float depth = m_deep ? ( r.chance( 0.65f ) ? r.range( 150.0f, 330.0f ) : r.range( 420.0f, 760.0f ) ) : r.range( 88.0f, 128.0f );
    float k = shrink( depth ), wind = m_ride * k;
    std::string side = l.arg( 2 ), other = l.arg( 3, side );
    auto        ways = [&]() {
        // Mostly the pilots' own way, straight or aslant; sometimes against it.
        float u = r.unit(), sign = r.chance( 0.5f ) ? 1.0f : -1.0f;
        return u < 0.35f ? 180.0f + sign * r.range( 0.0f, 16.0f ) : u < 0.8f ? 180.0f + sign * r.range( 28.0f, 66.0f ) : sign * r.range( 0.0f, 34.0f );
    };
    if ( kind == "battle" )
    {
        p.m_battle = true;
        int   nA = 1 + ( r.unit() < amount ? 1 : 0 ) + ( amount > 0.5f && r.chance( 0.4f ) ? 1 : 0 ), nB = std::max( 1, nA + ( r.chance( 0.5f ) ? 1 : 0 ) );
        nA = std::max( nA, nB > 1 ? 2 : 1 );
        bool  cross = r.chance( 0.4f ), against = r.chance( 0.5f );
        float flip = r.chance( 0.5f ) ? 1.0f : -1.0f;
        for ( int team = 0; team < 2; ++team )
        {
            const std::string &from = team == 0 ? side : other;
            int                n = team == 0 ? nA : nB;
            float              sgn = team == 0 ? flip : -flip;
            // Two lines side by side, on one course or on opposite ones; or two that cross.
            float   face = cross ? 180.0f + sgn * r.range( 48.0f, 76.0f ) : ( team == 1 && against ? 0.0f : 180.0f ) + r.range( -9.0f, 9.0f );
            Vector2 mid = cross ? Vector2{ FieldW * 0.5f + sgn * 60.0f, FieldH * 0.5f + sgn * r.range( 130.0f, 200.0f ) }
                                : Vector2{ FieldW * 0.5f + sgn * r.range( 190.0f, 250.0f ), FieldH * 0.5f + r.range( -90.0f, 90.0f ) };
            Vector2 vel = cross ? Vector2{ dirOf( face ).x * r.range( 9.0f, 14.0f ), r.range( 23.0f, 29.0f ) } : Vector2{ -sgn * 2.5f, r.range( 24.0f, 33.0f ) };
            Vector2 ahead = dirOf( face );
            float   back = 0.0f;
            for ( int i = 0; i < n; ++i )
            {
                Ship *s = add1( i == 0 ? take( from, { "war" } ) : take( from, { "war", "escort", "escort" } ), team );
                if ( !s ) s = add1( take( from, { "escort", "war" } ), team );
                if ( !s ) continue;
                back += i == 0 ? 0.0f : s->m_reach * k + 26.0f;
                s->m_at = sub( mid, mul( ahead, back - 60.0f * ( n - 1 ) ) );
                s->m_at.x += ( i % 2 ? 1.0f : -1.0f ) * 22.0f;
                back += s->m_reach * k;
                s->m_face = face + r.range( -5.0f, 5.0f );
                s->m_vel = vel;
                s->m_depth = depth + r.range( -10.0f, 10.0f );
                if ( r.chance( 0.6f ) ) s->m_hurt = 0.0f;   // set below, once its time in view is known
            }
        }
    }
    else
    {
        float   face = ways();
        Vector2 ahead = dirOf( face ), beside = { -ahead.y, ahead.x };
        Vector2 mid = { FieldW * 0.5f + r.range( -190.0f, 190.0f ), FieldH * 0.5f };
        float   back = 0.0f, slow = 1e9f;
        size_t  first = p.m_ships.size();
        auto    column = [&]( Ship *s, float gap, float aside ) {
            if ( !s ) return;
            back += p.m_ships.size() - first > 1 ? s->m_reach * k + gap : 0.0f;
            s->m_at = add( mid, add( mul( ahead, -back ), mul( beside, aside ) ) );
            back += s->m_reach * k;
            slow = std::min( slow, s->m_def->m_speed );
        };
        if ( kind == "convoy" )
        {
            int n = 2 + (int)std::lround( amount * 1.6f );
            for ( int i = 0; i < n; ++i ) column( add1( take( side, { "cargo" } ), 0 ), 28.0f, r.range( -34.0f, 34.0f ) );
        }
        else if ( kind == "tow" )
        {
            int n = amount > 0.6f && r.chance( 0.5f ) ? 2 : 1;
            for ( int i = 0; i < n; ++i )
            {
                column( add1( take( side, { "tow" } ), 0 ), 120.0f, 0.0f );
                size_t puller = p.m_ships.size() - 1;
                column( add1( take( side, { "load" } ), 0 ), 80.0f, 0.0f );
                if ( p.m_ships.size() - 1 > puller ) p.m_ships[puller].m_load = (int)p.m_ships.size() - 1;
            }
        }
        else
        {
            // A patrol: the flagship, the others behind it to both sides.
            int n = 2 + ( r.unit() < amount ? 1 : 0 ) + ( amount > 0.6f && r.chance( 0.4f ) ? 1 : 0 );
            for ( int i = 0; i < n; ++i )
            {
                Ship *s = add1( i == 0 ? take( side, { "war" } ) : take( side, { "escort", "war" } ), 0 );
                if ( !s ) s = add1( take( side, { "escort", "war", "cargo" } ), 0 );
                if ( !s ) continue;
                float q = ( p.m_ships[first].m_reach + s->m_reach ) * k, sgn = i % 2 ? 1.0f : -1.0f, row = (float)( ( i + 1 ) / 2 );
                s->m_at = i == 0 ? mid : add( mid, add( mul( ahead, -q * 0.55f * row ), mul( beside, sgn * ( q * 0.42f + 24.0f ) * row ) ) );
                slow = std::min( slow, s->m_def->m_speed );
            }
        }
        if ( p.m_ships.empty() ) return false;
        // An escort or two beside what cannot defend itself.
        if ( kind != "patrol" )
            for ( int i = 0; i < 1 + ( amount > 0.5f ? 1 : 0 ); ++i )
                if ( Ship *s = add1( take( side, { "escort" } ), 0 ) )
                    s->m_at = add( mid, add( mul( ahead, -back * r.range( 0.15f, 0.8f ) ), mul( beside, ( i % 2 ? 1.0f : -1.0f ) * r.range( 150.0f, 210.0f ) ) ) );
        // The passage's middle is the column's.
        for ( Ship &s : p.m_ships )
        {
            s.m_at = add( s.m_at, mul( ahead, back * 0.42f ) );
            s.m_face = face;
            s.m_depth = depth;
            s.m_vel = add( mul( ahead, slow * k ), { 0.0f, wind } );
            if ( len( s.m_vel ) < 25.0f ) s.m_vel = mul( norm( { s.m_vel.x, std::max( 6.0f, s.m_vel.y ) } ), 25.0f );   // nobody hangs over the field for minutes
        }
    }
    if ( p.m_ships.empty() ) return false;
    // When each is in view (the whole picture is wider than the field).
    float wide = FieldH * 0.5f * 1.85f, from = 1e9f, to = -1e9f;
    for ( Ship &s : p.m_ships )
    {
        float a = -1e9f, b = 1e9f, q = s.m_reach * k + 12.0f;
        auto  clip = [&]( float at, float v, float lo, float hi ) {
            if ( std::fabs( v ) < 0.01f ) return;
            float t0 = ( lo - at ) / v, t1 = ( hi - at ) / v;
            a = std::max( a, std::min( t0, t1 ) );
            b = std::min( b, std::max( t0, t1 ) );
        };
        clip( s.m_at.y, s.m_vel.y, -q, FieldH + q );
        clip( s.m_at.x, s.m_vel.x, FieldW * 0.5f - wide - q, FieldW * 0.5f + wide + q );
        s.m_in = a;
        s.m_out = std::max( a, b );
        from = std::min( from, s.m_in );
        to = std::max( to, s.m_out );
    }
    p.m_from = from;
    p.m_to = to;
    if ( p.m_battle )
    {
        // Who burns, and who breaks: at most one, well inside the field.
        for ( Ship &s : p.m_ships )
            if ( s.m_hurt == 0.0f ) s.m_hurt = ( r.range( 120.0f, 460.0f ) - s.m_at.y ) / std::max( 5.0f, s.m_vel.y );
        if ( r.chance( 0.35f + 0.4f * amount ) )
        {
            Ship &s = p.m_ships[(size_t)r.below( (int)p.m_ships.size() )];
            s.m_dies = ( r.range( 300.0f, 470.0f ) - s.m_at.y ) / std::max( 5.0f, s.m_vel.y );
            s.m_hurt = s.m_dies - r.range( 7.0f, 11.0f );
        }
    }
    return true;
}

void Fleet::plan( const World &w, const Terrain &land, Forge &forge )
{
    m_planned = true;
    m_passages.clear();
    m_last = w.m_clock;
    if ( !w.m_level || !w.m_cat ) return;
    // The mission's own ships, or those of the ground flown over then: a journey over several grounds meets several fleets.
    const LevelDef &lv = *w.m_level;
    const bool      follows = land.name() == lv.groundAt( w.m_time );   // else a ground chosen by hand
    auto            usable = []( std::vector<Line> v ) {
        v.erase( std::remove_if( v.begin(), v.end(), []( const Line &l ) { return l.arg( 0 ) == "none" || l.argNum( 1, 0.5f ) <= 0.0f; } ), v.end() );
        return v;
    };
    auto linesOf = [&]( const std::string &theme ) {
        std::vector<Line> v = lv.m_fleets;
        if ( const Block *b = v.empty() ? w.m_cat->theme( theme ) : nullptr )
            for ( const Line &l : b->m_lines )
                if ( l.m_key == "fleet" ) v.push_back( l );
        return usable( v );
    };
    // Deep below only where all of the way leads through space: over a ground they stay above its towers.
    auto inSpace = [&]( const std::string &theme ) {
        bool space = false;
        if ( const Block *b = w.m_cat->theme( theme ) )
            for ( const Line &l : b->m_lines )
                if ( l.m_key == "space" ) space = l.argNum( 0, 1 ) > 0;
        return space;
    };
    m_deep = inSpace( land.name() );
    if ( follows )
        for ( const LevelEvent &ev : lv.m_events )
            if ( ( ev.m_type == "shift" || ev.m_type == "theme" ) && ev.m_t > w.m_time ) m_deep = m_deep && inSpace( ev.m_p.arg( 0 ) );
    std::string       over = land.name();
    std::vector<Line> lines = linesOf( over );
    uint32_t h = w.m_level->m_seed;
    for ( char c : land.name() ) h = ( h ^ (unsigned char)c ) * 16777619u;
    Rng r;
    r.seed( h ^ 0xf1ee7u );
    m_ride = w.m_level->m_scroll * ( m_deep ? 0.5f : 1.0f );
    // One passage after the other with a stretch of quiet between, on for a while after the mission's length: a boss
    // holds the timeline, not the clock.
    float sum = 0.0f, t = w.m_clock + ( r.chance( 0.45f ) ? r.range( -24.0f, -10.0f ) : r.range( 3.0f, 14.0f ) );
    for ( const Line &l : lines ) sum += l.argNum( 1, 0.5f );
    float  until = w.m_clock + w.m_level->m_length + 240.0f;
    // While the landmark passes nothing flies over it: the ground comes by the clock, so its time is known.
    float end = w.m_clock - 40.0f;
    std::vector<std::pair<float, float>> quiet;
    const float v = std::max( 20.0f, lv.m_scroll ), half = FieldH * 0.5f / GroundFactor;
    if ( w.m_site.m_on && w.m_land && w.m_land->name() == land.name() )
    {
        float at = w.m_clock + (float)( (double)w.m_site.m_g - w.m_scrollPos ) / v;
        quiet.push_back( { at - ( half + w.m_site.m_r * 0.3f ) / v, at + half * 0.6f / v } );
    }
    // Those of the later grounds have no place yet (World::chooseSight): about the middle of the stretch.
    if ( follows )
        for ( size_t i = 0; i < lv.m_events.size(); ++i )
        {
            const LevelEvent &ev = lv.m_events[i];
            if ( ( ev.m_type != "shift" && ev.m_type != "theme" ) || ev.m_t <= w.m_time || !w.m_sightOf.count( ev.m_p.arg( 0 ) ) ) continue;
            float to = lv.m_length, ahead = half + 220.0f;
            for ( size_t j = i + 1; j < lv.m_events.size() && to == lv.m_length; ++j )
                if ( lv.m_events[j].m_type == "shift" || lv.m_events[j].m_type == "theme" ) to = lv.m_events[j].m_t;
            float at = w.m_clock - w.m_time + ( ev.m_t + to ) * 0.5f + ahead * ( to < lv.m_length ? 1.0f : 0.5f ) / v;
            quiet.push_back( { at - ( half + 120.0f ) / v, at + ( half + 60.0f ) / v } );
        }
    size_t before = lines.size();
    while ( t < until && m_passages.size() < 90 )
    {
        if ( const std::string &now = follows ? lv.groundAt( w.m_time + t - w.m_clock ) : over; now != over )
        {
            over = now;
            lines = linesOf( over );
            sum = 0.0f;
            for ( const Line &l : lines ) sum += l.argNum( 1, 0.5f );
            before = lines.size();
        }
        if ( lines.empty() )
        {
            t += 12.0f;
            continue;
        }
        float  at = r.unit() * sum;
        size_t i = 0;
        while ( i + 1 < lines.size() && ( at -= lines[i].argNum( 1, 0.5f ) ) > 0.0f ) ++i;
        if ( i == before && lines.size() > 1 ) i = ( i + 1 ) % lines.size();   // never the same twice where there is a choice
        before = i;
        Passage p;
        if ( !make( p, lines[i], w, forge, r ) ) return;
        float span = p.m_to - p.m_from;
        for ( const auto &[quiet0, quiet1] : quiet )
            if ( t < quiet1 && t + span > quiet0 )
            {
                // Before it, if that leaves some of the passage to be seen; else after it.
                float early = quiet0 - span;
                t = early > end + 6.0f && early > w.m_clock - span * 0.45f ? early : quiet1;
            }
        end = t + span;
        p.m_mid = t - p.m_from;
        p.m_from += p.m_mid;
        p.m_to += p.m_mid;
        float amount = clampf( lines[i].argNum( 1, 0.5f ), 0.05f, 1.0f );
        t += span + lerpf( 50.0f, 16.0f, amount ) * r.range( 0.7f, 1.3f );
        m_passages.push_back( std::move( p ) );
    }
}

Vector3 Fleet::place( const Ship &s, float t ) const
{
    Vector2 f = add( s.m_at, mul( s.m_vel, t ) );
    float   k = 1.0f / shrink( s.m_depth );
    return { FieldW * 0.5f + ( f.x - FieldW * 0.5f ) * k, -s.m_depth + std::sin( t * 0.35f + s.m_phase * 40.0f ) * 2.5f, FieldH * 0.5f + ( f.y - FieldH * 0.5f ) * k };
}

Matrix Fleet::pose( const Ship &s, float t, int half ) const
{
    Vector3 at = place( s, t );
    float   roll = std::sin( t * 0.27f + s.m_phase * 17.0f ) * 0.035f;
    Matrix  own = MatrixRotateZ( roll );
    if ( t > s.m_dies )
    {
        // Broken: each half leans over its torn end, turns away and sinks, slowly at first.
        float u = t - s.m_dies, sgn = half == 1 ? -1.0f : 1.0f, mid = sgn * s.m_reach * 0.45f;
        float fall = 0.5f * ( m_space ? 4.5f : 8.5f ) * u * u * ( half == 1 ? 1.0f : 0.8f );
        float lean = sgn * 0.045f * u * ( 1.0f + 0.12f * u ), turn = sgn * 0.02f * u * ( 1.0f + s.m_phase ), over = ( s.m_phase - 0.5f ) * 0.16f * u;
        own = MatrixMultiply( MatrixMultiply( MatrixTranslate( 0, 0, -mid ), MatrixMultiply( MatrixRotateZ( roll + over ), MatrixRotateX( lean ) ) ),
                              MatrixMultiply( MatrixRotateY( turn ), MatrixTranslate( 0, 0, mid + sgn * 1.6f * u ) ) );
        at.y -= fall;
    }
    return MatrixMultiply( own, MatrixMultiply( MatrixRotateY( ( 180.0f - s.m_face ) * Deg ), MatrixTranslate( at.x, at.y, at.z ) ) );
}

void Fleet::shots( const Passage &p, float t, float back, std::vector<Shot> &out ) const
{
    out.clear();
    if ( !p.m_battle ) return;
    for ( size_t i = 0; i < p.m_ships.size(); ++i )
    {
        const Ship &s = p.m_ships[i];
        if ( s.m_def->m_turrets.empty() || t < s.m_in - 4.0f || t > s.m_out + 4.0f ) continue;
        uint32_t seed = (uint32_t)( s.m_phase * 1e6f );
        float    period = 2.1f + 1.9f * s.m_phase, phase = pick( 1, 2, seed ) * period;
        Matrix   yaw = MatrixRotateY( ( 180.0f - s.m_face ) * Deg );
        // Every salvo that is still on its way.
        for ( int j = (int)std::floor( ( t - back - 4.5f - phase ) / period ); j <= (int)std::floor( ( t - phase ) / period ); ++j )
        {
            float ts = phase + (float)j * period;
            if ( ts > s.m_dies - 0.5f || pick( j, 3, seed ) < 0.12f ) continue;
            // Who is shot at: one of the others that still stands.
            int foes = 0;
            for ( const Ship &o : p.m_ships ) foes += o.m_team != s.m_team && ts < o.m_dies && ts > o.m_in - 6.0f && ts < o.m_out + 6.0f ? 1 : 0;
            if ( foes == 0 ) continue;
            int         q = (int)( pick( j, 4, seed ) * 0.999f * (float)foes );
            const Ship *aim = nullptr;
            for ( const Ship &o : p.m_ships )
                if ( o.m_team != s.m_team && ts < o.m_dies && ts > o.m_in - 6.0f && ts < o.m_out + 6.0f && q-- == 0 ) aim = &o;
            if ( !aim ) continue;
            Matrix aimYaw = MatrixRotateY( ( 180.0f - aim->m_face ) * Deg );
            int    n = 2 + (int)( pick( j, 5, seed ) * 2.99f );
            for ( int m = 0; m < n; ++m )
            {
                Shot x;
                x.m_t0 = ts + 0.16f * (float)m;
                const Vector3 &tu = s.m_def->m_turrets[(size_t)( j * 3 + m ) % s.m_def->m_turrets.size()];
                x.m_a = Vector3Add( place( s, x.m_t0 ), Vector3Transform( tu, yaw ) );
                x.m_hits = pick( j, 10 + m, seed ) > 0.22f;
                Vector3 on = { ( pick( j, 20 + m, seed ) - 0.5f ) * aim->m_reach * 0.3f, 8.0f, ( pick( j, 30 + m, seed ) - 0.5f ) * aim->m_reach * 1.3f };
                Vector3 to = place( *aim, x.m_t0 );
                float   far = Vector3Distance( x.m_a, to );
                x.m_t1 = x.m_t0 + far / ShotSpeed;
                x.m_b = Vector3Add( place( *aim, x.m_t1 ), Vector3Transform( on, aimYaw ) );
                if ( !x.m_hits )
                {
                    // Past it.
                    x.m_b = Vector3Add( x.m_a, Vector3Scale( Vector3Subtract( Vector3Add( x.m_b, { on.z * 0.7f, 0, on.x } ), x.m_a ), 1.8f ) );
                    x.m_t1 = x.m_t0 + ( x.m_t1 - x.m_t0 ) * 1.8f;
                }
                if ( t < x.m_t0 || t - back > x.m_t1 + 0.16f ) continue;
                x.m_color = s.m_def->m_guns;
                out.push_back( x );
            }
        }
    }
}

void Fleet::update( const World &w, const Terrain &land, Forge &forge, DeepFx &fx )
{
    const bool fresh = !m_planned;
    if ( fresh ) plan( w, land, forge );
    float now = w.m_clock, dt = now - m_last;
    // Out of space over a ground, or up again: they take on the other air by and by.
    m_space = land.look().m_space;
    m_open = fresh ? ( m_space ? 1.0f : 0.0f ) : clampf( m_open + ( m_space ? 1.0f : -1.0f ) * std::max( 0.0f, dt ) / 6.0f, 0.0f, 1.0f );
    m_last = now;
    if ( dt <= 0.0f || dt > 1.0f ) return;   // paused, or taken back to a boss's start
    Rng &r = fx.m_rng;
    for ( const Passage &p : m_passages )
    {
        if ( now < p.m_from - 1.0f || now > p.m_to + 20.0f ) continue;
        float t = now - p.m_mid, was = t - dt;
        // Hits: a small dim fire where a shot arrives.
        shots( p, t, dt, m_shots );
        for ( const Shot &x : m_shots )
            if ( x.m_hits && x.m_t1 > was && x.m_t1 <= t )
                for ( int i = 0; i < 2; ++i )
                    fx.fire( Vector3Add( x.m_b, { r.range( -5, 5 ), 4.0f, r.range( -5, 5 ) } ), { r.range( -9, 9 ), 3.0f, r.range( -9, 9 ) }, r.range( 7, 11 ), r.range( 18, 30 ),
                             r.range( 0.5f, 0.9f ), 0.06f * (float)i, 0.0f, 0.6f );
        for ( const Ship &s : p.m_ships )
        {
            auto every = [&]( float gap, float shift ) { return std::floor( ( t + shift ) / gap ) > std::floor( ( was + shift ) / gap ); };
            auto on = [&]( float along, float aside ) { return Vector3Transform( { aside * s.m_reach * 0.16f, 12.0f, along * s.m_reach }, pose( s, t, 0 ) ); };
            if ( t > s.m_hurt && t < s.m_dies && t < s.m_out && t > s.m_in )
                for ( int i = 0; i < 3; ++i )
                {
                    // Burning: one place, then a second and a third; the smoke stays behind.
                    if ( t < s.m_hurt + 5.0f * (float)i || !every( 0.13f, 0.047f * (float)i ) ) continue;
                    float along = pick( i, 1, (uint32_t)( s.m_phase * 1e6f ) ) * 1.1f - 0.5f, aside = pick( i, 2, (uint32_t)( s.m_phase * 1e6f ) ) * 2.0f - 1.0f;
                    fx.fire( on( along, aside ), { r.range( -5, 5 ), 6.0f, r.range( -5, 5 ) }, r.range( 6, 9 ), r.range( 24, 40 ), r.range( 1.0f, 1.7f ), 0.0f, 0.0f, 0.62f );
                }
            // The last seconds before it breaks: blasts along the hull.
            if ( t > s.m_dies - 3.0f && t < s.m_dies && every( 0.4f, 0.0f ) )
                for ( int i = 0; i < 3; ++i )
                    fx.fire( on( r.range( -0.7f, 0.7f ), r.range( -1, 1 ) ), { r.range( -14, 14 ), 6.0f, r.range( -14, 14 ) }, r.range( 10, 18 ), r.range( 34, 60 ), r.range( 0.6f, 1.0f ),
                             r.range( 0.0f, 0.3f ), 0.0f, 0.75f );
            if ( s.m_dies > was && s.m_dies <= t )
                for ( int i = 0; i < 16; ++i )
                {
                    float   a = r.range( 0, 6.28f ), v = r.range( 8, 60 );
                    Vector3 at = on( r.range( -0.18f, 0.18f ), r.range( -1.2f, 1.2f ) );
                    fx.fire( at, { std::cos( a ) * v, 8.0f, std::sin( a ) * v }, r.range( 20, 38 ), r.range( 70, 130 ), r.range( 0.9f, 1.7f ), r.range( 0.0f, 0.3f ), 0.0f, 0.8f );
                }
            if ( t > s.m_dies && t < s.m_dies + ( m_space ? 13.0f : 7.5f ) )
                for ( int half = 1; half <= 2; ++half )
                {
                    float   along = ( half == 1 ? -1.0f : 1.0f ) * r.range( 0.06f, 0.4f );
                    Vector3 at = Vector3Transform( { r.range( -0.12f, 0.12f ) * s.m_reach, 6.0f, along * s.m_reach }, pose( s, t, half ) );
                    float   ground = m_space ? -1e9f : land.heightAt( at.x, at.z, w.m_scrollPos );
                    if ( at.y < ground - 14.0f ) continue;
                    if ( every( 0.09f, 0.045f * (float)half ) )
                        fx.fire( at, { r.range( -6, 6 ), 7.0f, r.range( -6, 6 ) }, r.range( 9, 15 ), r.range( 36, 62 ), r.range( 1.0f, 1.9f ), 0.0f, 0.0f, 0.68f );
                    // Down: dust or spray all round where it strikes.
                    if ( at.y < ground + 16.0f && every( 0.12f, 0.0f ) )
                        for ( int i = 0; i < 3; ++i )
                        {
                            float a = r.range( 0, 6.28f ), v = r.range( 14, 46 );
                            fx.steam( { at.x, ground + 14.0f, at.z }, { std::cos( a ) * v, 9.0f, std::sin( a ) * v }, 22.0f, r.range( 70, 120 ), r.range( 1.6f, 2.8f ), { 96, 90, 84, 120 } );
                        }
                }
        }
    }
}

void Fleet::meshes( const ModelMesh &m, const Matrix &at, float time, Material &mat ) const
{
    if ( m.m_hasBase ) DrawMesh( m.m_base, mat, at );
    if ( m.m_hasHead ) DrawMesh( m.m_head, mat, at );
    if ( m.m_hasSpin ) DrawMesh( m.m_spin, mat, MatrixMultiply( MatrixRotateY( time * m.m_spinSpeed * Deg ), at ) );
}

void Fleet::drawShadows( const World &w, Forge &forge, Material &mat )
{
    for ( const Passage &p : m_passages )
    {
        if ( w.m_clock < p.m_from || w.m_clock > p.m_to ) continue;
        float t = w.m_clock - p.m_mid;
        for ( const Ship &s : p.m_ships )
            if ( t > s.m_in && t < s.m_out && t < s.m_dies + 6.0f ) meshes( forge.get( *w.m_cat, s.m_def->m_name ), pose( s, t, 2 ), 0.0f, mat );
    }
}

void Fleet::draw( const World &w, const Terrain &land, Forge &forge, const FleetFrame &f, DeepFx &fx )
{
    m_seen = 0;
    bool any = false;
    for ( const Passage &p : m_passages ) any = any || ( w.m_clock >= p.m_from && w.m_clock <= p.m_to + 14.0f );
    if ( !any ) return;
    if ( !m_ready )
    {
        m_shader = LoadShaderFromMemory( FleetVs, FleetFs );
        for ( int i = 0; i < L_COUNT; ++i ) m_loc[i] = GetShaderLocation( m_shader, FleetLocNames[i] );
        m_mat = LoadMaterialDefault();
        m_mat.shader = m_shader;
        m_ready = true;
    }
    const Look &L = land.look();
    Shader     &sh = m_shader;
    Vector3     sun = L.m_sunDir, sunCol = v3( L.m_sunColor, L.m_sunPower ), up = v3( L.m_ambUp ), down = v3( L.m_ambDown );
    SetShaderValue( sh, m_loc[L_SUN], &sun, SHADER_UNIFORM_VEC3 );
    SetShaderValue( sh, m_loc[L_SUNCOL], &sunCol, SHADER_UNIFORM_VEC3 );
    SetShaderValue( sh, m_loc[L_AMBUP], &up, SHADER_UNIFORM_VEC3 );
    SetShaderValue( sh, m_loc[L_AMBDOWN], &down, SHADER_UNIFORM_VEC3 );
    SetShaderValue( sh, m_loc[L_CAM], &f.m_camPos, SHADER_UNIFORM_VEC3 );
    float shOn = f.m_shadowTex ? 1.0f : 0.0f;
    SetShaderValue( sh, m_loc[L_SHRECT], &f.m_shadowRect, SHADER_UNIFORM_VEC4 );
    SetShaderValue( sh, m_loc[L_SHY], &f.m_shadowY, SHADER_UNIFORM_FLOAT );
    SetShaderValue( sh, m_loc[L_SHON], &shOn, SHADER_UNIFORM_FLOAT );
    if ( f.m_shadowTex ) m_mat.maps[MATERIAL_MAP_METALNESS].texture.id = f.m_shadowTex;
    else m_mat.maps[MATERIAL_MAP_METALNESS].texture.id = m_mat.maps[MATERIAL_MAP_ALBEDO].texture.id;
    // Whatever fights from the ground, houses and landmarks left out.
    Vector4 holes[12];
    int     nHole = 0;
    for ( const Enemy &e : w.m_enemies )
        if ( nHole < 12 && e.m_ground && !e.m_dead && !e.m_gone && !e.m_def->m_invulnerable && ( !e.m_def->m_scenery || !e.m_def->m_fire.empty() ) && e.m_pos.y > -60.0f && e.m_pos.y < FieldH + 40.0f )
            holes[nHole++] = { e.m_pos.x, e.m_pos.y, e.m_def->m_radius * e.m_def->m_scale * GroundFactor + 16.0f, 0.0f };
    SetShaderValue( sh, m_loc[L_HOLEN], &nHole, SHADER_UNIFORM_INT );
    if ( nHole ) SetShaderValueV( sh, m_loc[L_HOLES], holes, SHADER_UNIFORM_VEC4, nHole );
    Color air = mixColor( L.m_fog, L.m_sky, m_open );
    // Over a dark ground they are darker too: never the brightest thing below the field.
    float bright = lerpf( ( 0.32f + 0.42f * L.m_groundLight ) * clampf( 0.62f + 1.4f * land.tone(), 0.74f, 1.08f ), 0.38f, m_open );
    auto  dim = []( Color c, float a ) { return Color{ c.r, c.g, c.b, (unsigned char)clampf( a, 0.0f, 255.0f ) }; };
    for ( const Passage &p : m_passages )
    {
        if ( w.m_clock < p.m_from || w.m_clock > p.m_to + 14.0f ) continue;
        float t = w.m_clock - p.m_mid;
        for ( const Ship &s : p.m_ships )
        {
            if ( t < s.m_in || t > s.m_out ) continue;
            bool  dead = t > s.m_dies;
            float u = dead ? t - s.m_dies : 0.0f;
            if ( dead && u > ( m_space ? 13.0f : 9.0f ) ) continue;
            ++m_seen;
            const ModelMesh &mm = forge.get( *w.m_cat, s.m_def->m_name );
            float            deep = s.m_depth + ( dead ? 4.0f * u * u : 0.0f );
            Vector4          haze = { air.r / 255.0f, air.g / 255.0f, air.b / 255.0f,
                                      lerpf( clampf( 0.3f + deep * 0.0012f, 0.0f, 0.78f ), clampf( 0.16f + deep / 1300.0f + ( dead ? u / 13.0f * 0.7f : 0.0f ), 0.0f, 1.0f ), m_open ) };
            SetShaderValue( sh, m_loc[L_HAZE], &haze, SHADER_UNIFORM_VEC4 );
            // A dying ship's lamps flicker and go out.
            float lamps = dead ? ( u < 1.6f && std::sin( u * 31.0f ) * std::sin( u * 13.0f ) > 0.1f ? 0.6f : 0.0f ) : t > s.m_dies - 3.0f && std::sin( t * 23.0f ) > 0.4f ? 0.3f : 1.0f;
            Vector4 look = { bright, 0.46f, lamps, dead ? 1.0f : clampf( ( t - s.m_hurt ) / 8.0f, 0.0f, 0.75f ) };
            SetShaderValue( sh, m_loc[L_LOOK], &look, SHADER_UNIFORM_VEC4 );
            Vector4 cut = { ( s.m_phase - 0.5f ) * 0.3f * s.m_reach, 0.0f, s.m_phase * 90.0f, clampf( 1.1f - u / 6.0f, 0.0f, 1.0f ) * 0.8f };
            for ( int half = dead ? 1 : 0; half <= ( dead ? 2 : 0 ); ++half )
            {
                cut.y = half == 0 ? 0.0f : half == 1 ? 1.0f : -1.0f;   // 1: the bow, 2: the stern
                SetShaderValue( sh, m_loc[L_CUT], &cut, SHADER_UNIFORM_VEC4 );
                meshes( mm, pose( s, t, half ), f.m_time, m_mat );
            }
            Matrix at = pose( s, t, 0 );
            if ( dead )
            {
                if ( u < 0.4f ) fx.glow( Vector3Transform( { 0, 30, 0 }, at ), s.m_reach * 2.4f, dim( { 255, 170, 90, 255 }, 150.0f * ( 1.0f - u / 0.4f ) ) );
                continue;
            }
            // Its engines and lamps.
            Vector2 back = dirOf( s.m_face + 180.0f );
            for ( size_t i = 0; i < mm.m_engines.size(); ++i )
            {
                Vector3 n = Vector3Transform( mm.m_engines[i], at );
                float   flick = 0.88f + 0.12f * std::sin( f.m_time * 9.0f + (float)i * 2.0f + s.m_phase * 30.0f );
                Color   c = mm.m_engineColors[i];
                fx.glow( { n.x, n.y + 6.0f, n.z }, 26.0f * flick, dim( c, 105.0f * lamps ) );
                fx.line( { n.x, n.y + 3.0f, n.z }, { n.x + back.x * 46.0f * flick, n.y + 3.0f, n.z + back.y * 46.0f * flick }, 11.0f, dim( c, 46.0f * lamps ) );
            }
            for ( size_t i = 0; i < s.m_lampAt.size(); ++i )
            {
                float   beat = f.m_time * 0.62f + s.m_phase * 5.0f + ( i % 4 < 2 ? 0.0f : 0.5f );
                bool    flash = beat - std::floor( beat ) < 0.09f;
                Vector3 n = Vector3Transform( Vector3Add( s.m_lampAt[i], { 0, 5, 0 } ), at );
                fx.glow( n, flash ? 20.0f : 9.0f, dim( s.m_lampCol[i], ( flash ? 170.0f : 80.0f ) * lamps ) );
            }
            // The line to its load.
            if ( s.m_load >= 0 && s.m_load < (int)p.m_ships.size() )
            {
                const Ship &o = p.m_ships[(size_t)s.m_load];
                Matrix      om = pose( o, t, 0 );
                for ( float x : { -0.12f, 0.12f } )
                    fx.line( Vector3Transform( { x * 0.4f * s.m_reach, 4, s.m_reach * 0.85f }, at ), Vector3Transform( { x * 2.6f * o.m_reach, 4, -o.m_reach * 0.72f }, om ), 5.0f,
                             dim( s.m_def->m_cable, 105.0f + 25.0f * std::sin( f.m_time * 2.0f + x * 20.0f ) ) );
            }
        }
        // The shots: thin and faint, at their own depth.
        shots( p, t, 0.16f, m_shots );
        for ( const Shot &x : m_shots )
        {
            float u = clampf( ( t - x.m_t0 ) / std::max( 0.05f, x.m_t1 - x.m_t0 ), 0.0f, 1.0f ), v = clampf( ( t - 0.075f - x.m_t0 ) / std::max( 0.05f, x.m_t1 - x.m_t0 ), 0.0f, 1.0f );
            if ( t <= x.m_t1 ) fx.line( Vector3Lerp( x.m_a, x.m_b, v ), Vector3Lerp( x.m_a, x.m_b, u ), 5.5f, dim( x.m_color, x.m_hits ? 120.0f : 120.0f * ( 1.0f - u * u ) ) );
            if ( t - x.m_t0 < 0.08f ) fx.glow( x.m_a, 20.0f, dim( x.m_color, 110.0f ) );
            if ( x.m_hits && t > x.m_t1 && t < x.m_t1 + 0.14f ) fx.glow( x.m_b, 34.0f, dim( { 255, 190, 120, 255 }, 130.0f ) );
        }
    }
}

}   // namespace zenith
