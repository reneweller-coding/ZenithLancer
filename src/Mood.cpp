/**
 * @file Mood.cpp
 * @brief The changes of light and weather.
 * @author Rene Weller
 */
#include "Mood.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace zenith
{

namespace
{

const char *AuroraVs = R"(#version 330
in vec3 vertexPosition;
uniform mat4 mvp;
out vec3 fragPos;
void main()
{
    fragPos = vertexPosition;
    gl_Position = mvp * vec4( vertexPosition, 1.0 );
}
)";

// Curtains seen from above: winding lines, sharp on one side, fraying out in rays on the other.
const char *AuroraFs = R"(#version 330
in vec3 fragPos;
uniform sampler2D texture0;
uniform vec3 colA;
uniform vec3 colB;
uniform float time;
uniform float scroll;
uniform float power;
out vec4 finalColor;
float vn( vec2 p ) { return texture( texture0, p * 0.0625 ).r; }
void main()
{
    vec2 p = vec2( fragPos.x, scroll - fragPos.z ) / 700.0;
    vec3 sum = vec3( 0.0 );
    for ( int i = 0; i < 2; ++i )
    {
        float f = float( i );
        vec2 q = vec2( p.x + p.y * ( 0.35 - 0.6 * f ), p.y - p.x * ( 0.35 - 0.6 * f ) );
        float d = q.x * ( 0.78 + 0.2 * f ) + 0.3 * sin( q.y * 1.5 + f * 2.1 + time * 0.05 ) + 0.13 * sin( q.y * 3.7 - time * 0.09 + f * 5.0 )
                + 0.05 * sin( q.y * 9.1 + time * 0.17 + f * 3.0 );
        float u = fract( d + f * 0.37 ) - 0.42;
        float veil = u > 0.0 ? exp( -u * 7.5 ) * smoothstep( 0.0, 0.012, u ) : exp( u * 60.0 ) * 0.25;
        float rays = 0.5 + 0.8 * vn( vec2( q.y * 23.0 + d * 3.0, f * 9.0 + time * 0.1 ) ) * vn( vec2( q.y * 61.0, f * 4.0 - time * 0.16 ) + 0.5 );
        float part = smoothstep( -0.35, 0.5, sin( q.y * 1.1 + f * 2.6 + floor( d + f * 0.37 ) * 1.9 + time * 0.03 ) );   // they come and go along their way
        sum += mix( colA, colB, clamp( u * 3.2, 0.0, 1.0 ) ) * veil * rays * part;
    }
    finalColor = vec4( sum * power, 1.0 );
}
)";

float lum( Color c ) { return ( c.r * 0.3f + c.g * 0.59f + c.b * 0.11f ) / 255.0f; }

}   // namespace

std::string Mood::choose( const Catalog &cat, const std::string &theme, const LevelDef &level )
{
    if ( !level.m_mood.empty() ) return level.m_mood == "none" ? "" : level.m_mood;
    std::vector<std::string> any;
    if ( const Block *b = cat.theme( theme ) )
        for ( const Line &l : b->m_lines )
            if ( l.m_key == "mood" ) any.insert( any.end(), l.m_args.begin(), l.m_args.end() );
    if ( any.empty() ) return "";
    uint32_t h = level.m_seed ^ 0x3a00du;
    for ( char c : theme ) h = ( h ^ (unsigned char)c ) * 16777619u;
    h = ( h ^ ( h >> 15 ) ) * 2246822519u;
    h ^= h >> 13;
    if ( h % 3 == 0 ) return "";
    return any[( h / 3 ) % any.size()];
}

Mood::Tint Mood::tint( const Line &l, size_t i, float share )
{
    // A colour and its share; "-" leaves the theme's own.
    Tint t;
    std::string c = l.arg( i );
    if ( c.empty() || c == "-" ) return t;
    t.m_color = parseColor( c, WHITE );
    t.m_share = share;
    return t;
}

Color Mood::blend( Color c, const Tint &t, float k ) { return mixColor( c, t.m_color, t.m_share * k ); }

void Mood::read( const Block *b )
{
    *this = Mood();
    if ( !b ) return;
    m_on = true;
    for ( const Line &l : b->m_lines )
    {
        const std::string &k = l.m_key;
        if ( k == "curve" )
            for ( const std::string &a : l.m_args )
            {
                float p = 0, s = 0;
                if ( sscanf( a.c_str(), "%f:%f", &p, &s ) == 2 ) m_curve.push_back( { p, s } );
            }
        else if ( k == "sun" )
        {
            m_turns = true;
            m_sunDir = Vector3Normalize( { l.argNum( 0, 0 ), l.argNum( 1, -1 ), l.argNum( 2, 0 ) } );
        }
        else if ( k == "suncolor" )
        {
            m_sun = tint( l, 0, l.argNum( 1, 0.6f ) );
            m_sunPower = l.argNum( 2, 1.0f );
        }
        else if ( k == "ambient" )
        {
            m_ambUp = tint( l, 0, l.argNum( 2, 0.6f ) );
            m_ambDown = tint( l, 1, l.argNum( 2, 0.6f ) );
            m_ambient = l.argNum( 3, 1.0f );
        }
        else if ( k == "sky" ) m_sky = tint( l, 0, l.argNum( 1, 0.6f ) );
        else if ( k == "fog" )
        {
            m_fog = tint( l, 0, l.argNum( 1, 0.5f ) );
            m_fogTimes = l.argNum( 2, 1.0f );
        }
        else if ( k == "clouds" )
        {
            m_clouds = l.argNum( 0, 0.3f );
            m_cloud = tint( l, 1, l.argNum( 2, 0.6f ) );
        }
        else if ( k == "mist" )
        {
            m_mist = l.argNum( 0, 0.3f );
            m_mistTint = tint( l, 1, l.argNum( 2, 0.6f ) );
        }
        else if ( k == "nebula" )
        {
            m_nebula = l.argNum( 0, 1.0f );
            m_neb = tint( l, 1, l.argNum( 2, 0.5f ) );
        }
        else if ( k == "planet" ) m_planet = tint( l, 0, l.argNum( 1, 0.6f ) );
        else if ( k == "aurora" )
        {
            m_aurora = l.argNum( 0, 0.6f );
            m_auroraA = parseColor( l.arg( 1 ), m_auroraA );
            m_auroraB = parseColor( l.arg( 2 ), m_auroraB );
        }
        else if ( k == "groundlight" ) m_ground = l.argNum( 0, 1.0f );
        else if ( k == "windows" ) m_windows = l.argNum( 0, 0.5f );
        else if ( k == "lightning" ) m_lightning = l.argNum( 0, 0.6f );
        else if ( k == "waves" ) m_waves = l.argNum( 0, 1.0f );
        else if ( k == "stars" ) m_stars = l.argNum( 0, 1.0f );
        else if ( k == "exposure" ) m_exposure = l.argNum( 0, 1.0f );
        else if ( k == "bloom" ) m_bloom = l.argNum( 0, 1.0f );
        else if ( k == "fore" ) m_fore.push_back( l );
    }
    if ( m_curve.empty() ) m_curve = { { 0.12f, 0.0f }, { 0.7f, 1.0f } };
}

float Mood::share( float progress ) const
{
    if ( !m_on ) return 0.0f;
    if ( progress <= m_curve.front().first ) return m_curve.front().second;
    for ( size_t i = 1; i < m_curve.size(); ++i )
        if ( progress < m_curve[i].first )
        {
            float t = ( progress - m_curve[i - 1].first ) / std::max( 0.001f, m_curve[i].first - m_curve[i - 1].first );
            return lerpf( m_curve[i - 1].second, m_curve[i].second, t * t * ( 3.0f - 2.0f * t ) );
        }
    return m_curve.back().second;
}

Air Mood::mix( const Air &a, float k ) const
{
    if ( !m_on || k <= 0.0f ) return a;
    Air   r = a;
    Look &L = r.m_look;
    auto  times = [&]( float v, float q ) { return v * lerpf( 1.0f, q, k ); };
    if ( m_turns )
    {
        L.m_sunDir = Vector3Normalize( Vector3Lerp( a.m_look.m_sunDir, m_sunDir, k ) );
        // Never so low that a shadow would run across the whole field.
        if ( L.m_sunDir.y > -0.4f ) L.m_sunDir = Vector3Normalize( { L.m_sunDir.x, -0.42f * std::sqrt( std::max( 0.01f, L.m_sunDir.x * L.m_sunDir.x + L.m_sunDir.z * L.m_sunDir.z ) ) / 0.9f, L.m_sunDir.z } );
    }
    // A dark world is not darkened as far as a bright one, and no mood lights the ground up: ships and bullets have to
    // stand out from it as they do in the theme's own light.
    float own = lum( L.m_sunColor ) * L.m_sunPower, sunk = std::max( m_sunPower, std::min( 1.0f, 0.34f / std::max( 0.05f, own ) ) );
    float dimmed = std::max( m_ambient, std::min( 1.0f, 0.2f / std::max( 0.02f, lum( L.m_ambUp ) ) ) );
    L.m_sunColor = blend( L.m_sunColor, m_sun, k );
    L.m_sunPower = std::min( times( L.m_sunPower, sunk ), own / std::max( 0.05f, lum( L.m_sunColor ) ) );
    // The light from all round: a colour as bright as the theme's own, then dimmed.
    auto ambient = [&]( Color c, Tint t ) {
        if ( t.m_share > 0.0f ) t.m_color = scaleColor( t.m_color, clampf( lum( c ) / std::max( 0.02f, lum( t.m_color ) ), 0.35f, 2.2f ) );
        return scaleColor( blend( c, t, k ), lerpf( 1.0f, dimmed, k ) );
    };
    // The air in the mood's colour, but not much paler than this world's own.
    auto air = [&]( Color c, Tint t, float most ) {
        t.m_color = scaleColor( t.m_color, std::min( 1.0f, most / std::max( 0.02f, lum( t.m_color ) ) ) );
        return blend( c, t, k );
    };
    L.m_ambUp = ambient( L.m_ambUp, m_ambUp );
    L.m_ambDown = ambient( L.m_ambDown, m_ambDown );
    L.m_sky = blend( L.m_sky, m_sky, k );
    L.m_fog = air( L.m_fog, m_fog, 0.05f + 1.7f * lum( a.m_look.m_fog ) );
    L.m_fogDensity = times( L.m_fogDensity, m_fogTimes );
    L.m_groundLight = times( L.m_groundLight, m_ground );
    L.m_exposure = times( L.m_exposure, m_exposure );
    L.m_bloom = times( L.m_bloom, m_bloom );
    // Clouds that only come with the mood have its colour from the start.
    r.m_cloudColor = a.m_clouds > 0.0f ? blend( a.m_cloudColor, m_cloud, k ) : m_cloud.m_color;
    r.m_clouds = std::min( 1.0f, std::max( a.m_clouds, a.m_clouds + ( 1.0f - a.m_clouds ) * m_clouds * k ) );
    r.m_lightning = std::max( a.m_lightning, m_lightning * std::max( 0.0f, k * 1.6f - 0.6f ) );
    r.m_windows = std::min( 1.0f, a.m_windows + m_windows * k );
    r.m_waves = times( a.m_waves, m_waves );
    // Mist has no light of its own: as pale as the light from above lets it be.
    float pale = 0.06f + 1.05f * lum( a.m_look.m_ambUp );
    if ( a.m_mist > 0.0f ) r.m_mistColor = air( a.m_mistColor, m_mistTint, std::max( pale, lum( a.m_mistColor ) ) );
    else r.m_mistColor = scaleColor( m_mistTint.m_color, std::min( 1.0f, pale / std::max( 0.02f, lum( m_mistTint.m_color ) ) ) );
    r.m_mist = std::min( 0.8f, a.m_mist + m_mist * k );
    r.m_stars = times( a.m_stars, m_stars );
    r.m_nebula = times( a.m_nebula, m_nebula );
    r.m_nebulaA = blend( a.m_nebulaA, m_neb, k );
    r.m_nebulaB = blend( a.m_nebulaB, m_neb, k * 0.7f );
    r.m_planetColor = blend( a.m_planetColor, m_planet, k );
    r.m_aurora = m_aurora * k;
    r.m_auroraA = m_auroraA;
    r.m_auroraB = m_auroraB;
    return r;
}

void Aurora::draw( const Air &a, const Texture2D &noise, float halfW, double scroll, float time )
{
    if ( a.m_aurora <= 0.01f ) return;
    if ( !m_shader.id )
    {
        m_shader = LoadShaderFromMemory( AuroraVs, AuroraFs );
        m_locA = GetShaderLocation( m_shader, "colA" );
        m_locB = GetShaderLocation( m_shader, "colB" );
        m_locTime = GetShaderLocation( m_shader, "time" );
        m_locScroll = GetShaderLocation( m_shader, "scroll" );
        m_locPower = GetShaderLocation( m_shader, "power" );
    }
    Vector3 ca = { a.m_auroraA.r / 255.0f, a.m_auroraA.g / 255.0f, a.m_auroraA.b / 255.0f }, cb = { a.m_auroraB.r / 255.0f, a.m_auroraB.g / 255.0f, a.m_auroraB.b / 255.0f };
    float   sc = (float)std::fmod( scroll, 640.0 * 640.0 ), pw = 0.26f * a.m_aurora;
    const float y = -30.0f, hw = halfW * 1.1f, hh = FieldH * 0.62f, cx = FieldW * 0.5f, cz = FieldH * 0.5f;
    rlDrawRenderBatchActive();
    rlDisableDepthMask();
    SetShaderValue( m_shader, m_locA, &ca, SHADER_UNIFORM_VEC3 );
    SetShaderValue( m_shader, m_locB, &cb, SHADER_UNIFORM_VEC3 );
    SetShaderValue( m_shader, m_locTime, &time, SHADER_UNIFORM_FLOAT );
    SetShaderValue( m_shader, m_locScroll, &sc, SHADER_UNIFORM_FLOAT );
    SetShaderValue( m_shader, m_locPower, &pw, SHADER_UNIFORM_FLOAT );
    BeginShaderMode( m_shader );
    BeginBlendMode( BLEND_ADDITIVE );
    rlSetTexture( noise.id );
    rlBegin( RL_QUADS );
    rlColor4ub( 255, 255, 255, 255 );
    rlTexCoord2f( 0, 0 );
    rlVertex3f( cx - hw, y, cz - hh );
    rlVertex3f( cx - hw, y, cz + hh );
    rlVertex3f( cx + hw, y, cz + hh );
    rlVertex3f( cx + hw, y, cz - hh );
    rlEnd();
    rlDrawRenderBatchActive();
    rlSetTexture( 0 );
    EndBlendMode();
    EndShaderMode();
    rlEnableDepthMask();
}

}   // namespace zenith
