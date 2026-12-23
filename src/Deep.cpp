/**
 * @file Deep.cpp
 * @brief The particles and dim lights between the ground and the field.
 * @author Rene Weller
 */
#include "Deep.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>

namespace zenith
{

namespace
{

constexpr size_t MostPuffs = 700;   ///< the oldest go first

// Fire far below: the field's burning gas (Render.cpp), but a dull red that never glares.
const char *DeepFireFs = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;   // age 0..1, seed, hue (0 fire), opacity
uniform sampler2D texture0;
uniform vec3 light;
out vec4 finalColor;
vec3 hueCol( float h ) { return clamp( abs( mod( h * 6.0 + vec3( 0.0, 4.0, 2.0 ), 6.0 ) - 3.0 ) - 1.0, 0.0, 1.0 ); }
void main()
{
    vec2 p = fragTexCoord * 2.0 - 1.0;
    float r = length( p ), age = fragColor.r, seed = fragColor.g * 255.0;
    vec2 q = p * 0.22 + vec2( seed * 0.137, seed * 0.291 );
    float n = texture( texture0, q - p * age * 0.06 ).r * 0.5 + texture( texture0, q * 2.1 + vec2( 0.0, age * 0.22 ) ).g * 0.32
            + texture( texture0, q * 4.7 - vec2( age * 0.2, 0.0 ) ).b * 0.18;
    float d = ( 1.0 - r ) * 1.3 + ( n - 0.5 ) * 1.7 - age * age * 0.95 - 0.06;
    if ( d <= 0.0 || r >= 1.0 ) discard;
    float dens = smoothstep( 0.0, 0.3, d ) * smoothstep( 1.0, 0.82, r );
    float heat = clamp( ( d * 1.2 + 0.4 + ( n - 0.5 ) * 0.7 ) * ( 1.0 - age * 1.9 ), 0.0, 1.0 );
    vec3 c = mix( vec3( 0.22, 0.02, 0.0 ), vec3( 0.46, 0.12, 0.03 ), smoothstep( 0.1, 0.5, heat ) );
    c = mix( c, vec3( 0.66, 0.34, 0.12 ), smoothstep( 0.55, 1.0, heat ) );
    if ( fragColor.b > 0.01 ) c = mix( hueCol( fragColor.b ) * 0.6, vec3( 0.7 ), smoothstep( 0.7, 1.0, heat ) * 0.4 );
    float lump = texture( texture0, q * 2.1 + vec2( -0.03, 0.03 + age * 0.22 ) ).g - texture( texture0, q * 2.1 + vec2( 0.0, age * 0.22 ) ).g;
    vec3 sm = light * clamp( 0.7 + lump * 2.2, 0.25, 1.3 );
    float a = dens * fragColor.a * ( 1.0 - smoothstep( 0.6, 1.0, age ) );
    // Glowing gas covers what lies behind it instead of adding to it: puffs over each other stay as dim as one.
    finalColor = vec4( mix( sm, c, smoothstep( 0.02, 0.3, heat ) ) * a, a * 0.9 );
}
)";

/** @brief A flat picture facing the camera above: its middle, half sizes, its turn. */
void flat( Vector3 at, float hx, float hz, float ang, Color c )
{
    float   cs = std::cos( ang ), sn = std::sin( ang );
    Vector2 ax = { cs * hx, sn * hx }, az = { -sn * hz, cs * hz };
    rlColor4ub( c.r, c.g, c.b, c.a );
    rlTexCoord2f( 0, 0 );
    rlVertex3f( at.x - ax.x - az.x, at.y, at.z - ax.y - az.y );
    rlTexCoord2f( 0, 1 );
    rlVertex3f( at.x - ax.x + az.x, at.y, at.z - ax.y + az.y );
    rlTexCoord2f( 1, 1 );
    rlVertex3f( at.x + ax.x + az.x, at.y, at.z + ax.y + az.y );
    rlTexCoord2f( 1, 0 );
    rlVertex3f( at.x + ax.x - az.x, at.y, at.z + ax.y - az.y );
}

}   // namespace

void DeepFx::clear()
{
    m_puffs.clear();
    m_glows.clear();
}

void DeepFx::unload()
{
    if ( m_fire.id ) UnloadShader( m_fire );
    m_fire = {};
}

void DeepFx::update( float dt, float ride )
{
    for ( Puff &p : m_puffs )
    {
        p.m_pos.z += ride * dt;
        p.m_age += dt;
        if ( p.m_age < 0 ) continue;
        p.m_vel = Vector3Scale( p.m_vel, std::max( 0.0f, 1.0f - 0.9f * dt ) );
        p.m_pos = Vector3Add( p.m_pos, Vector3Scale( p.m_vel, dt ) );
        p.m_rot += p.m_spin * dt;
    }
    m_puffs.erase( std::remove_if( m_puffs.begin(), m_puffs.end(), []( const Puff &p ) { return p.m_age >= p.m_life; } ), m_puffs.end() );
    if ( m_puffs.size() > MostPuffs ) m_puffs.erase( m_puffs.begin(), m_puffs.begin() + (long)( m_puffs.size() - MostPuffs ) );
    m_glows.clear();
}

void DeepFx::fire( Vector3 at, Vector3 vel, float size0, float size1, float life, float wait, float hue, float alpha )
{
    Puff p;
    p.m_fire = true;
    p.m_pos = at;
    p.m_vel = vel;
    p.m_size0 = size0;
    p.m_size1 = size1;
    p.m_life = life;
    p.m_age = -wait;
    p.m_rot = m_rng.range( 0.0f, 6.28f );
    p.m_spin = m_rng.range( -0.5f, 0.5f );
    p.m_c = { 0, (unsigned char)m_rng.below( 256 ), (unsigned char)( clampf( hue, 0.0f, 1.0f ) * 255 ), (unsigned char)( clampf( alpha, 0.0f, 1.0f ) * 255 ) };
    m_puffs.push_back( p );
}

void DeepFx::steam( Vector3 at, Vector3 vel, float size0, float size1, float life, Color c )
{
    Puff p;
    p.m_pos = at;
    p.m_vel = vel;
    p.m_size0 = size0;
    p.m_size1 = size1;
    p.m_life = life;
    p.m_rot = m_rng.range( 0.0f, 6.28f );
    p.m_spin = m_rng.range( -0.25f, 0.25f );
    p.m_c = c;
    m_puffs.push_back( p );
}

void DeepFx::draw( const DeepTools &t )
{
    if ( m_puffs.empty() && m_glows.empty() ) return;
    if ( !m_fire.id )
    {
        m_fire = LoadShaderFromMemory( nullptr, DeepFireFs );
        m_locLight = GetShaderLocation( m_fire, "light" );
    }
    rlDrawRenderBatchActive();
    rlDisableDepthMask();
    // Steam and smoke, blended; then fire, which brings its own smoke.
    BeginBlendMode( BLEND_ALPHA );
    rlSetTexture( t.m_smoke.id );
    rlBegin( RL_QUADS );
    for ( const Puff &p : m_puffs )
    {
        if ( p.m_fire || p.m_age < 0 ) continue;
        float u = p.m_age / p.m_life, k = 1.0f - ( 1.0f - u ) * ( 1.0f - u ), s = lerpf( p.m_size0, p.m_size1, k ) * 0.5f;
        Color c = p.m_c;
        c = { (unsigned char)( c.r * clampf( t.m_day.x, 0, 1 ) ), (unsigned char)( c.g * clampf( t.m_day.y, 0, 1 ) ), (unsigned char)( c.b * clampf( t.m_day.z, 0, 1 ) ),
              (unsigned char)( c.a * std::min( 1.0f, u * 8.0f ) * ( 1.0f - u ) ) };
        flat( p.m_pos, s, s, p.m_rot, c );
    }
    rlEnd();
    rlDrawRenderBatchActive();
    EndBlendMode();
    SetShaderValue( m_fire, m_locLight, &t.m_light, SHADER_UNIFORM_VEC3 );
    BeginShaderMode( m_fire );
    BeginBlendMode( BLEND_ALPHA_PREMULTIPLY );
    rlSetTexture( t.m_noise.id );
    rlBegin( RL_QUADS );
    for ( const Puff &p : m_puffs )
    {
        if ( !p.m_fire || p.m_age < 0 ) continue;
        float u = clampf( p.m_age / p.m_life, 0.0f, 1.0f ), k = 1.0f - ( 1.0f - u ) * ( 1.0f - u ), s = lerpf( p.m_size0, p.m_size1, k ) * 0.62f;
        flat( p.m_pos, s, s, p.m_rot, { (unsigned char)( u * 255 ), p.m_c.g, p.m_c.b, p.m_c.a } );
    }
    rlEnd();
    rlDrawRenderBatchActive();
    EndBlendMode();
    EndShaderMode();
    // Lights.
    BeginBlendMode( BLEND_ADDITIVE );
    for ( int kind = 0; kind < 3; ++kind )
    {
        rlSetTexture( kind == 0 ? t.m_soft.id : kind == 1 ? t.m_streak.id : t.m_ring.id );
        rlBegin( RL_QUADS );
        for ( const Glow &q : m_glows )
        {
            if ( q.m_kind != kind ) continue;
            if ( kind != 1 )
            {
                flat( q.m_a, q.m_size * 0.5f, q.m_size * 0.5f, 0.0f, q.m_c );
                continue;
            }
            float   dx = q.m_b.x - q.m_a.x, dz = q.m_b.z - q.m_a.z, l = std::max( 0.01f, std::hypot( dx, dz ) );
            Vector2 n = { -dz / l * q.m_size * 0.5f, dx / l * q.m_size * 0.5f };
            // The streak sprite is soft at both ends: a line wants its middle.
            rlColor4ub( q.m_c.r, q.m_c.g, q.m_c.b, q.m_c.a );
            rlTexCoord2f( 0.25f, 0 );
            rlVertex3f( q.m_a.x - n.x, q.m_a.y, q.m_a.z - n.y );
            rlTexCoord2f( 0.25f, 1 );
            rlVertex3f( q.m_a.x + n.x, q.m_a.y, q.m_a.z + n.y );
            rlTexCoord2f( 0.75f, 1 );
            rlVertex3f( q.m_b.x + n.x, q.m_b.y, q.m_b.z + n.y );
            rlTexCoord2f( 0.75f, 0 );
            rlVertex3f( q.m_b.x - n.x, q.m_b.y, q.m_b.z - n.y );
        }
        rlEnd();
        rlDrawRenderBatchActive();
    }
    EndBlendMode();
    rlSetTexture( 0 );
    rlEnableDepthMask();
    m_glows.clear();
}

}   // namespace zenith
