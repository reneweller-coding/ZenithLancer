/**
 * @file TerrainLayout.cpp
 * @brief How a pattern lies on the ground (Terrain's part): turned, larger or smaller, shaped by the theme's "form";
 *        the further surfaces' heights, props and uniforms.
 * @author Rene Weller
 */
#include "TerrainMore.h"

#include <raymath.h>

namespace zenith
{

bool Terrain::layoutLine( const Line &l )
{
    const std::string &k = l.m_key;
    if ( k == "turn" ) m_turn = l.argNum( 0, 0.0f ) * Deg;
    else if ( k == "size" ) m_size = clampf( l.argNum( 0, 1.0f ), 0.3f, 3.0f );
    else if ( k == "form" )
        for ( size_t i = 0; i < 4; ++i ) m_form[i] = l.argNum( i, m_form[i] );
    else if ( k == "scene" ) m_scene = skyScene( l.arg( 0 ) );
    else return false;
    return true;
}

float Terrain::laidHeight( float x, float g ) const
{
    if ( m_turn != 0.0f || m_size != 1.0f )
    {
        float c = exact::cos( m_turn ), s = exact::sin( m_turn ), wx = x - FieldW * 0.5f, wg = g;
        x = FieldW * 0.5f + ( c * wx + s * wg ) / m_size;
        g = ( -s * wx + c * wg ) / m_size;
    }
    if ( !m_kind ) return madeHeight( x, g );
    SurfaceShape s;
    s.m_relief = m_relief;
    s.m_seed = m_seed;
    for ( int i = 0; i < 4; ++i ) s.m_form[i] = m_form[i];
    return m_kind->m_height( x, g, s );
}

void Terrain::kindProps( ground::Builder &b, int k, float x0, float x1 ) const
{
    if ( !m_kind || !m_kind->m_props ) return;
    Rng r;
    r.seed( m_seed * 31u + (uint32_t)k * 7919u + 5u );
    SurfaceShape s;
    s.m_relief = m_relief;
    s.m_seed = m_seed;
    for ( int i = 0; i < 4; ++i ) s.m_form[i] = m_form[i];
    PropPlace p{ b, r, s };
    p.m_g0 = k * ChunkLen;
    p.m_x0 = x0;
    p.m_x1 = x1;
    p.m_prop = m_propColor;
    p.m_low = m_low;
    p.m_mid = m_mid;
    p.m_high = m_high;
    p.m_peak = m_peak;
    p.m_glow = m_glow;
    p.m_tree = m_treeColor;
    p.m_turn = m_turn;
    p.m_size = m_size;
    p.m_wet = m_water > -1e8f ? m_water * m_relief : -1e9f;
    p.m_windows = m_windows;
    p.m_height = [this]( float x, float g ) { return groundHeight( x, g ); };
    // Where a shadow's tip falls, a unit of height above the ground.
    Vector3 d = m_look.m_sunDir;
    float   fall = std::max( 0.45f, -d.y );
    b.cast( -1e9f, { d.x / fall, d.z / fall } );
    b.turn( m_turn );
    m_kind->m_props( p );
    b.turn( 0.0f );
    b.cast( -1e9f );
}

void Terrain::setSceneUniforms( float share )
{
    if ( !m_look.m_space || !m_sky.id ) return;
    Shader &k = m_sky;
    Vector3 a = { m_glow.r / 255.0f, m_glow.g / 255.0f, m_glow.b / 255.0f }, b = { m_glow2.r / 255.0f, m_glow2.g / 255.0f, m_glow2.b / 255.0f };
    SetShaderValue( k, GetShaderLocation( k, "glowA" ), &a, SHADER_UNIFORM_VEC3 );
    SetShaderValue( k, GetShaderLocation( k, "glowB" ), &b, SHADER_UNIFORM_VEC3 );
    SetShaderValue( k, GetShaderLocation( k, "form" ), m_form, SHADER_UNIFORM_VEC4 );
    SetShaderValue( k, GetShaderLocation( k, "skyShare" ), &share, SHADER_UNIFORM_FLOAT );
}

void Terrain::setLayoutUniforms()
{
    if ( m_style < StyleE::HULL ) return;
    Shader &s = m_ground;
    Vector4 lay = { exact::cos( m_turn ), exact::sin( m_turn ), 1.0f / m_size, m_size };
    SetShaderValue( s, GetShaderLocation( s, "lay" ), &lay, SHADER_UNIFORM_VEC4 );
    if ( !m_kind ) return;
    SetShaderValue( s, GetShaderLocation( s, "form" ), m_form, SHADER_UNIFORM_VEC4 );
    // Towards the sun, in the pattern; a low sun would throw a shadow across half the field.
    Vector3 to = Vector3Negate( look().m_sunDir );
    to.y = std::max( to.y, 0.45f );
    float   flat = std::max( 0.05f, exact::hypot( to.x, to.z ) ), dx = to.x / flat, dg = -to.z / flat;
    Vector2 sun = { lay.x * dx + lay.y * dg, -lay.y * dx + lay.x * dg };
    float   rise = to.y / flat;
    SetShaderValue( s, GetShaderLocation( s, "sunP" ), &sun, SHADER_UNIFORM_VEC2 );
    SetShaderValue( s, GetShaderLocation( s, "sunRise" ), &rise, SHADER_UNIFORM_FLOAT );
}

}   // namespace zenith
