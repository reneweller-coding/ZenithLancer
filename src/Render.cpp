/**
 * @file Render.cpp
 * @brief The renderer.
 * @author Rene Weller
 */
#include "Render.h"

#include "FoeFx.h"
#include "Hull.h"

#include <raymath.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <set>

namespace zenith
{

Forge            Renderer::s_forge;
RenderTexture2D *Renderer::s_outer = nullptr;

namespace
{

constexpr int MaxLights = 16;   // the lit shaders' light arrays (Renderer::MaxGlowLights fills them)

// What flies, cast along the sun onto the ground's plane: white where a ship's shadow falls (the ground reads it).
const char *ShadowVs = R"(#version 330
in vec3 vertexPosition;
uniform mat4 matModel;
uniform vec3 sunDir;
uniform float planeY;
uniform vec4 rect;
void main()
{
    vec3 p = ( matModel * vec4( vertexPosition, 1.0 ) ).xyz;
    vec2 q = p.xz + sunDir.xz * ( ( planeY - p.y ) / sunDir.y );
    gl_Position = vec4( ( q - rect.xy ) / rect.zw * 2.0 - 1.0, 0.0, 1.0 );
}
)";

const char *ShadowFs = R"(#version 330
out vec4 finalColor;
void main()
{
    finalColor = vec4( 1.0 );
}
)";

// The ground's marks: flat pictures at world x, z into the rectangle's picture.
const char *MarkVs = R"(#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;
uniform vec4 rect;
out vec2 fragTexCoord;
out vec4 fragColor;
void main()
{
    fragTexCoord = vertexTexCoord;
    fragColor = vertexColor;
    gl_Position = vec4( ( vertexPosition.xz - rect.xy ) / rect.zw * 2.0 - 1.0, 0.0, 1.0 );
}
)";

const char *MarkFs = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
out vec4 finalColor;
void main()
{
    finalColor = fragColor * texture( texture0, fragTexCoord ).a;
}
)";

const char *GlowFs = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform float boost;
out vec4 finalColor;
void main()
{
    vec4 t = texture( texture0, fragTexCoord );
    float a = t.a * fragColor.a;
    finalColor = vec4( t.rgb * fragColor.rgb * boost * a, a );
}
)";

// Burning gas: a ragged cloud that eats itself up as it ages, white hot at first, then orange, red, at last smoke.
const char *FireFs = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;   // age 0..1, seed, hue (0 fire), opacity
uniform sampler2D texture0;
uniform vec3 smokeCol;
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
    float heat = clamp( ( d * 1.25 + 0.45 + ( n - 0.5 ) * 0.7 ) * ( 1.0 - age * 1.7 ), 0.0, 1.15 );
    vec3 c = mix( vec3( 0.32, 0.03, 0.0 ), vec3( 1.0, 0.27, 0.035 ), smoothstep( 0.08, 0.42, heat ) );
    c = mix( c, vec3( 1.0, 0.68, 0.22 ), smoothstep( 0.42, 0.76, heat ) );
    c = mix( c, vec3( 1.0, 0.87, 0.58 ), smoothstep( 0.8, 1.1, heat ) );
    if ( fragColor.b > 0.01 )
    {
        vec3 h = hueCol( fragColor.b );
        c = mix( h * h * 0.5, h, smoothstep( 0.1, 0.5, heat ) );
        c = mix( c, mix( h, vec3( 1.0 ), 0.75 ), smoothstep( 0.65, 1.05, heat ) );
    }
    c *= heat * heat * 1.9;
    // The smoke, lit from above on the side its lumps turn there.
    float lump = texture( texture0, q * 2.1 + vec2( -0.03, 0.03 + age * 0.22 ) ).g - texture( texture0, q * 2.1 + vec2( 0.0, age * 0.22 ) ).g;
    vec3 sm = smokeCol * clamp( 0.75 + lump * 2.2, 0.25, 1.4 );
    float sa = dens * ( 1.0 - smoothstep( 0.55, 1.0, age ) ) * ( 0.62 - 0.35 * heat ) * fragColor.a;
    // Fire hides the fire behind it: puffs that only added up would burn a great blast out to a white disc.
    float hide = dens * smoothstep( 0.12, 0.6, heat ) * 0.82 * fragColor.a;
    finalColor = vec4( c * dens * fragColor.a + sm * sa * ( 1.0 - hide ), hide + sa * ( 1.0 - hide ) );
}
)";

const char *PrefilterFs = R"(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform vec2 texel;
uniform float threshold;
out vec4 finalColor;
void main()
{
    vec3 c = texture( texture0, fragTexCoord + texel * vec2( -1, -1 ) ).rgb + texture( texture0, fragTexCoord + texel * vec2( 1, -1 ) ).rgb
           + texture( texture0, fragTexCoord + texel * vec2( -1, 1 ) ).rgb + texture( texture0, fragTexCoord + texel * vec2( 1, 1 ) ).rgb;
    c *= 0.25;
    float b = max( c.r, max( c.g, c.b ) );
    float knee = 0.5;
    float soft = clamp( b - threshold + knee, 0.0, 2.0 * knee );
    soft = soft * soft / ( 4.0 * knee + 1e-4 );
    float w = max( soft, b - threshold ) / max( b, 1e-4 );
    finalColor = vec4( min( c * w, vec3( 40.0 ) ), 1.0 );
}
)";

const char *DownFs = R"(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform vec2 texel;
out vec4 finalColor;
void main()
{
    vec3 c = texture( texture0, fragTexCoord ).rgb * 4.0;
    c += texture( texture0, fragTexCoord + texel * vec2( -1, -1 ) ).rgb;
    c += texture( texture0, fragTexCoord + texel * vec2( 1, -1 ) ).rgb;
    c += texture( texture0, fragTexCoord + texel * vec2( -1, 1 ) ).rgb;
    c += texture( texture0, fragTexCoord + texel * vec2( 1, 1 ) ).rgb;
    finalColor = vec4( c / 8.0, 1.0 );
}
)";

const char *UpFs = R"(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform vec2 texel;
out vec4 finalColor;
void main()
{
    vec3 c = vec3( 0.0 );
    c += texture( texture0, fragTexCoord + texel * vec2( -1, 0 ) ).rgb * 2.0;
    c += texture( texture0, fragTexCoord + texel * vec2( 1, 0 ) ).rgb * 2.0;
    c += texture( texture0, fragTexCoord + texel * vec2( 0, -1 ) ).rgb * 2.0;
    c += texture( texture0, fragTexCoord + texel * vec2( 0, 1 ) ).rgb * 2.0;
    c += texture( texture0, fragTexCoord + texel * vec2( -1, -1 ) ).rgb;
    c += texture( texture0, fragTexCoord + texel * vec2( 1, -1 ) ).rgb;
    c += texture( texture0, fragTexCoord + texel * vec2( -1, 1 ) ).rgb;
    c += texture( texture0, fragTexCoord + texel * vec2( 1, 1 ) ).rgb;
    finalColor = vec4( c / 12.0 * 0.85, 1.0 );
}
)";

const char *FinalFs = R"(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform sampler2D bloomTex;
uniform float exposure;
uniform float bloom;
uniform float hurt;
uniform float fade;
uniform vec4 field;
uniform vec4 waves[6];   // x, y (of the picture), radius (of its height), strength
uniform int waveCount;
uniform float aspect;
out vec4 finalColor;
vec3 aces( vec3 x )
{
    return clamp( ( x * ( 2.51 * x + 0.03 ) ) / ( x * ( 2.43 * x + 0.59 ) + 0.14 ), 0.0, 1.0 );
}
void main()
{
    vec2 uv = fragTexCoord;
    for ( int i = 0; i < waveCount; ++i )
    {
        vec2 d = ( uv - waves[i].xy ) * vec2( aspect, 1.0 );
        float l = length( d ), k = ( l - waves[i].z ) / 0.05;
        uv -= d / max( l, 1e-4 ) * exp( -k * k ) * waves[i].w / vec2( aspect, 1.0 );
    }
    vec3 c = texture( texture0, uv ).rgb * exposure + texture( bloomTex, uv ).rgb * bloom;
    c = aces( c * 1.05 );
    // Outside the field the world goes on, dimmed and greyed.
    float inside = step( field.x, uv.x ) * step( uv.x, field.z );
    float edge = min( abs( uv.x - field.x ), abs( uv.x - field.z ) );
    float dim = mix( 0.38, 1.0, inside );
    vec3 grey = vec3( dot( c, vec3( 0.3, 0.55, 0.15 ) ) );
    c = mix( mix( grey, c, 0.45 ), c, inside ) * dim;
    c += vec3( 0.25, 0.45, 0.6 ) * smoothstep( 0.004, 0.0, edge ) * 0.6;
    vec2 q = uv - 0.5;
    float vig = 1.0 - dot( q, q ) * 0.55;
    c *= vig;
    float r = smoothstep( 0.25, 0.75, length( q ) ) * hurt;
    c = mix( c, vec3( 0.9, 0.05, 0.05 ), r * 0.6 );
    c *= 1.0 - fade;
    finalColor = vec4( c, 1.0 );
}
)";

enum TexE : int
{
    T_SOFT, T_CORE, T_RING, T_STREAK, T_SPARK, T_SMOKE, T_SHARD, T_HEX, T_FLARE,
    // The pickups: solid bodies with a dark edge, and the signs on the equipment tokens.
    T_COIN, T_CHIP, T_SHEET, T_KEY, T_TOKEN, T_BRACKET,
    T_G_PLUS, T_G_UP, T_G_DOWN, T_G_SIDE, T_G_STAR, T_G_RING, T_G_BOLT,
    // The enemies' round shots by what fires them: molten slugs, tesserae, lenses, spores.
    T_SLUG, T_TESSERA, T_LENS, T_SPORE,
    T_COUNT
};

/** @brief The shared things. */
struct Shared
{
    int       m_users = 0;
    Shader    m_lit = {}, m_glow = {}, m_prefilter = {}, m_down = {}, m_up = {}, m_final = {}, m_shadow = {}, m_mark = {}, m_fire = {};
    Texture2D m_noise = {};   ///< three tileable noises for the fire
    int       m_locSmoke = 0;
    Material  m_mat = {}, m_shadowMat = {};
    int       m_locShSun = 0, m_locShPlane = 0, m_locShRect = 0;
    Texture2D m_tex[T_COUNT] = {};
    int       m_locSun = 0, m_locSunCol = 0, m_locAmbUp = 0, m_locAmbDown = 0, m_locCam = 0, m_locCount = 0,
              m_locLightPos = 0, m_locLightCol = 0, m_locFlash = 0, m_locTint = 0, m_locFog = 0, m_locEmit = 0,
              m_locTime = 0, m_locBoost = 0, m_locSpec = 0, m_locPaint = 0, m_locStand = 0, m_locMarkRect = 0;
    int       m_locDetail = 0, m_locHarm = 0, m_locLamps = 0, m_locWoundN = 0, m_locWounds = 0, m_locRecoil = 0;   ///< the hulls' (Hull.cpp)
};
Shared g;

Texture2D makeTex( int size, float ( *f )( float x, float y, Rng &r ), uint32_t seed )
{
    Image  img = GenImageColor( size, size, BLANK );
    Color *px = (Color *)img.data;
    Rng    r;
    r.seed( seed );
    for ( int y = 0; y < size; ++y )
        for ( int x = 0; x < size; ++x )
        {
            float u = ( x + 0.5f ) / size * 2 - 1, v = ( y + 0.5f ) / size * 2 - 1;
            float a = clampf( f( u, v, r ), 0, 1 );
            px[y * size + x] = { 255, 255, 255, (unsigned char)( a * 255 ) };
        }
    Texture2D t = LoadTextureFromImage( img );
    GenTextureMipmaps( &t );
    SetTextureFilter( t, TEXTURE_FILTER_TRILINEAR );
    UnloadImage( img );
    return t;
}

/**
 * @brief Makes a two-tone sprite: f gives the coverage (x) and the brightness (y) of a point.
 * @param[in] size width and height in pixels
 * @param[in] f    the shape, on -1..1 in both axes
 * @return the texture
 */
Texture2D makeTex2( int size, Vector2 ( *f )( float x, float y ) )
{
    Image  img = GenImageColor( size, size, BLANK );
    Color *px = (Color *)img.data;
    for ( int y = 0; y < size; ++y )
        for ( int x = 0; x < size; ++x )
        {
            float         u = ( x + 0.5f ) / size * 2 - 1, v = ( y + 0.5f ) / size * 2 - 1;
            Vector2       al = f( u, v );
            unsigned char l = (unsigned char)( clampf( al.y, 0, 1 ) * 255 );
            px[y * size + x] = { l, l, l, (unsigned char)( clampf( al.x, 0, 1 ) * 255 ) };
        }
    Texture2D t = LoadTextureFromImage( img );
    GenTextureMipmaps( &t );
    SetTextureFilter( t, TEXTURE_FILTER_TRILINEAR );
    UnloadImage( img );
    return t;
}

// Signed distances for the pickup sprites (negative inside, the sprite spans -1..1).
float sdBox( float x, float y, float hx, float hy, float r = 0.0f )
{
    float qx = std::fabs( x ) - hx + r, qy = std::fabs( y ) - hy + r;
    float ox = std::max( qx, 0.0f ), oy = std::max( qy, 0.0f );
    return std::sqrt( ox * ox + oy * oy ) + std::min( std::max( qx, qy ), 0.0f ) - r;
}

float sdHex( float x, float y, float r )
{
    const float kx = -0.866025404f, ky = 0.5f, kz = 0.577350269f;
    x = std::fabs( x );
    y = std::fabs( y );
    float d = 2.0f * std::min( kx * x + ky * y, 0.0f );
    x -= d * kx;
    y -= d * ky;
    x -= clampf( x, -kz * r, kz * r );
    y -= r;
    return std::sqrt( x * x + y * y ) * ( y < 0 ? -1.0f : 1.0f );
}

// A convex polygon of n corners (x, y pairs) in either order.
float sdPoly( float x, float y, const float *p, int n )
{
    float cx = 0, cy = 0;
    for ( int i = 0; i < n; ++i )
    {
        cx += p[i * 2];
        cy += p[i * 2 + 1];
    }
    cx /= n;
    cy /= n;
    float d = -1e9f;
    for ( int i = 0; i < n; ++i )
    {
        int   j = ( i + 1 ) % n;
        float ax = p[i * 2], ay = p[i * 2 + 1];
        float nx = p[j * 2 + 1] - ay, ny = ax - p[j * 2], l = std::sqrt( nx * nx + ny * ny );
        nx /= l;
        ny /= l;
        if ( ( cx - ax ) * nx + ( cy - ay ) * ny > 0 )
        {
            nx = -nx;
            ny = -ny;
        }
        d = std::max( d, ( x - ax ) * nx + ( y - ay ) * ny );
    }
    return d;
}

// How much of a pixel of a 128 sprite a shape covers (a pixel is 1/64 of the half width).
float cover( float sd )
{
    return clampf( 0.5f - sd * 64.0f, 0, 1 );
}

// A pickup's body: the face's brightness inside and a dark edge of the given width round it.
Vector2 body( float sd, float edge, float face )
{
    return { cover( sd - edge ), face * cover( sd ) };
}

float noise2( float x, float y )
{
    auto h = []( int i, int j ) {
        uint32_t k = (uint32_t)i * 374761393u + (uint32_t)j * 668265263u;
        k = ( k ^ ( k >> 13 ) ) * 1274126177u;
        return ( ( k ^ ( k >> 16 ) ) & 0xffff ) / 65535.0f;
    };
    int   ix = (int)std::floor( x ), iy = (int)std::floor( y );
    float fx = x - ix, fy = y - iy;
    fx = fx * fx * ( 3 - 2 * fx );
    fy = fy * fy * ( 3 - 2 * fy );
    return lerpf( lerpf( h( ix, iy ), h( ix + 1, iy ), fx ), lerpf( h( ix, iy + 1 ), h( ix + 1, iy + 1 ), fx ), fy );
}

void makeShared()
{
    g.m_lit = LoadShaderFromMemory( hullVs(), hullFs() );
    g.m_glow = LoadShaderFromMemory( nullptr, GlowFs );
    g.m_prefilter = LoadShaderFromMemory( nullptr, PrefilterFs );
    g.m_down = LoadShaderFromMemory( nullptr, DownFs );
    g.m_up = LoadShaderFromMemory( nullptr, UpFs );
    g.m_final = LoadShaderFromMemory( nullptr, FinalFs );
    g.m_mat = LoadMaterialDefault();
    g.m_mat.shader = g.m_lit;
    g.m_shadow = LoadShaderFromMemory( ShadowVs, ShadowFs );
    g.m_mark = LoadShaderFromMemory( MarkVs, MarkFs );
    g.m_fire = LoadShaderFromMemory( nullptr, FireFs );
    g.m_locSmoke = GetShaderLocation( g.m_fire, "smokeCol" );
    {
        const int N = 256;
        Image     img = GenImageColor( N, N, BLANK );
        Color    *px = (Color *)img.data;
        auto      at = []( int x, int y, int period, int ch ) {
            uint32_t h = (uint32_t)( x % period ) * 374761393u + (uint32_t)( y % period ) * 668265263u + (uint32_t)ch * 2246822519u;
            h = ( h ^ ( h >> 13 ) ) * 1274126177u;
            return ( ( h ^ ( h >> 16 ) ) & 0xffff ) / 65535.0f;
        };
        for ( int y = 0; y < N; ++y )
            for ( int x = 0; x < N; ++x )
            {
                float v[3];
                for ( int ch = 0; ch < 3; ++ch )
                {
                    float sum = 0, amp = 0.55f;
                    for ( int o = 0; o < 4; ++o, amp *= 0.5f )
                    {
                        int   period = 8 << o;
                        float fx = x * period / (float)N, fy = y * period / (float)N;
                        int   ix = (int)fx, iy = (int)fy;
                        float ux = fx - ix, uy = fy - iy;
                        ux = ux * ux * ( 3 - 2 * ux );
                        uy = uy * uy * ( 3 - 2 * uy );
                        int k = ch * 5 + o;
                        sum += amp * lerpf( lerpf( at( ix, iy, period, k ), at( ix + 1, iy, period, k ), ux ),
                                            lerpf( at( ix, iy + 1, period, k ), at( ix + 1, iy + 1, period, k ), ux ), uy );
                    }
                    v[ch] = clampf( ( sum / 1.03f - 0.5f ) * 1.7f + 0.5f, 0.0f, 1.0f );
                }
                px[y * N + x] = { (unsigned char)( v[0] * 255 ), (unsigned char)( v[1] * 255 ), (unsigned char)( v[2] * 255 ), 255 };
            }
        g.m_noise = LoadTextureFromImage( img );
        GenTextureMipmaps( &g.m_noise );
        SetTextureFilter( g.m_noise, TEXTURE_FILTER_TRILINEAR );
        SetTextureWrap( g.m_noise, TEXTURE_WRAP_REPEAT );
        UnloadImage( img );
    }
    // The enemies' round shots.
    g.m_tex[T_SLUG] = makeTex( 128, []( float x, float y, Rng & ) {
        // A molten ball in a broken shell: three plates with gaps between them.
        float r = std::hypot( x, y ), a = std::atan2( y, x );
        float gap = std::fabs( std::remainder( a, 2.0943951f ) ) * r;
        float shell = clampf( ( 0.86f - r ) * 14, 0, 1 ) * clampf( ( r - 0.6f ) * 14, 0, 1 ) * clampf( ( gap - 0.1f ) * 12, 0, 1 );
        return std::max( shell, clampf( ( 0.42f - r ) * 6, 0, 1 ) );
    }, 41 );
    g.m_tex[T_TESSERA] = makeTex( 128, []( float x, float y, Rng & ) {
        // A tile of the swarm: a hexagon's outline, its spokes, a small hexagon in it.
        float ax = std::fabs( x ), ay = std::fabs( y ), h = std::max( ax, ax * 0.5f + ay * 0.8660254f );
        float rim = clampf( ( 0.84f - h ) * 14, 0, 1 ) * clampf( ( h - 0.66f ) * 14, 0, 1 );
        float a = std::atan2( y, x ), sp = std::fabs( std::remainder( a - 0.5235988f, 2.0943951f ) ) * std::hypot( x, y );
        float spoke = clampf( ( 0.07f - sp ) * 16, 0, 1 ) * clampf( ( 0.7f - h ) * 10, 0, 1 );
        return std::max( { rim, spoke * 0.8f, clampf( ( 0.34f - h ) * 9, 0, 1 ) } );
    }, 42 );
    g.m_tex[T_LENS] = makeTex( 128, []( float x, float y, Rng & ) {
        // Two sickles round a bead.
        float r = std::hypot( x, y ), r2 = std::hypot( x, y - 0.26f ), r3 = std::hypot( x, y + 0.26f );
        float up = clampf( ( 0.86f - r ) * 14, 0, 1 ) * clampf( ( r2 - 0.72f ) * 12, 0, 1 );
        float dn = clampf( ( 0.86f - r ) * 14, 0, 1 ) * clampf( ( r3 - 0.72f ) * 12, 0, 1 );
        return std::max( { up, dn, clampf( ( 0.36f - r ) * 7, 0, 1 ) } );
    }, 43 );
    g.m_tex[T_SPORE] = makeTex( 128, []( float x, float y, Rng & ) {
        // A soft body with five buds.
        float a = std::atan2( y, x ), r = std::hypot( x, y ), rim = 0.62f + 0.16f * std::cos( a * 5 );
        float skin = clampf( 1.0f - std::fabs( r - rim ) * 9, 0, 1 );
        return std::max( { skin, clampf( ( rim - r ) * 3, 0, 1 ) * 0.35f, clampf( ( 0.3f - r ) * 7, 0, 1 ) } );
    }, 44 );
    g.m_locMarkRect = GetShaderLocation( g.m_mark, "rect" );
    g.m_locStand = GetShaderLocation( g.m_lit, "stand" );
    g.m_locDetail = GetShaderLocation( g.m_lit, "detail" );
    g.m_locHarm = GetShaderLocation( g.m_lit, "harm" );
    g.m_locLamps = GetShaderLocation( g.m_lit, "lamps" );
    g.m_locWoundN = GetShaderLocation( g.m_lit, "woundCount" );
    g.m_locWounds = GetShaderLocation( g.m_lit, "wounds" );
    g.m_locRecoil = GetShaderLocation( g.m_lit, "recoil" );
    g.m_shadowMat = LoadMaterialDefault();
    g.m_shadowMat.shader = g.m_shadow;
    g.m_locShSun = GetShaderLocation( g.m_shadow, "sunDir" );
    g.m_locShPlane = GetShaderLocation( g.m_shadow, "planeY" );
    g.m_locShRect = GetShaderLocation( g.m_shadow, "rect" );
    Shader &s = g.m_lit;
    g.m_locSun = GetShaderLocation( s, "sunDir" );
    g.m_locSunCol = GetShaderLocation( s, "sunColor" );
    g.m_locAmbUp = GetShaderLocation( s, "ambUp" );
    g.m_locAmbDown = GetShaderLocation( s, "ambDown" );
    g.m_locCam = GetShaderLocation( s, "camPos" );
    g.m_locCount = GetShaderLocation( s, "lightCount" );
    g.m_locLightPos = GetShaderLocation( s, "lightPos" );
    g.m_locLightCol = GetShaderLocation( s, "lightCol" );
    g.m_locFlash = GetShaderLocation( s, "flash" );
    g.m_locTint = GetShaderLocation( s, "tint" );
    g.m_locPaint = GetShaderLocation( s, "paint" );
    g.m_locFog = GetShaderLocation( s, "fogColor" );
    g.m_locEmit = GetShaderLocation( s, "emitBoost" );
    g.m_locTime = GetShaderLocation( s, "time" );
    g.m_locSpec = GetShaderLocation( s, "specular" );
    g.m_locBoost = GetShaderLocation( g.m_glow, "boost" );
    g.m_tex[T_SOFT] = makeTex( 64, []( float x, float y, Rng & ) { return std::exp( -( x * x + y * y ) * 4.5f ); }, 1 );
    g.m_tex[T_CORE] = makeTex( 64, []( float x, float y, Rng & ) {
        float d = std::sqrt( x * x + y * y );
        return clampf( ( 0.62f - d ) * 9.0f, 0, 1 ) + std::exp( -d * d * 9 ) * 0.4f;
    }, 2 );
    g.m_tex[T_RING] = makeTex( 128, []( float x, float y, Rng & ) {
        float d = std::sqrt( x * x + y * y );
        return std::exp( -( d - 0.8f ) * ( d - 0.8f ) * 180.0f );
    }, 3 );
    g.m_tex[T_STREAK] = makeTex( 64, []( float x, float y, Rng & ) {
        return std::exp( -x * x * 2.2f - y * y * 22.0f );
    }, 4 );
    g.m_tex[T_SPARK] = makeTex( 64, []( float x, float y, Rng & ) {
        float d = std::sqrt( x * x + y * y );
        float star = std::exp( -std::fabs( x ) * 22 ) * std::exp( -std::fabs( y ) * 2.5f ) + std::exp( -std::fabs( y ) * 22 ) * std::exp( -std::fabs( x ) * 2.5f );
        return star + std::exp( -d * d * 18 );
    }, 5 );
    g.m_tex[T_SMOKE] = makeTex( 128, []( float x, float y, Rng & ) {
        float d = std::sqrt( x * x + y * y );
        float n = noise2( x * 3 + 7, y * 3 + 3 ) * 0.6f + noise2( x * 7 + 1, y * 7 + 9 ) * 0.4f;
        return clampf( ( 1.0f - d ) * 1.6f, 0, 1 ) * ( 0.45f + 0.75f * n );
    }, 6 );
    g.m_tex[T_SHARD] = makeTex( 64, []( float x, float y, Rng & ) {
        float d = std::fabs( x ) * 1.8f + std::fabs( y );
        return clampf( ( 0.9f - d ) * 6.0f, 0, 1 );
    }, 7 );
    g.m_tex[T_HEX] = makeTex( 128, []( float x, float y, Rng & ) {
        float a = std::atan2( y, x ), d = std::sqrt( x * x + y * y );
        float hexR = 0.85f * std::cos( Pi / 6 ) / std::cos( std::fmod( a + Pi * 2, Pi / 3 ) - Pi / 6 );
        float edge = std::exp( -( d - hexR ) * ( d - hexR ) * 400.0f );
        return edge + clampf( hexR - d, 0, 1 ) * 0.25f;
    }, 8 );
    g.m_tex[T_FLARE] = makeTex( 128, []( float x, float y, Rng & ) {
        float d = std::sqrt( x * x + y * y );
        float rays = std::exp( -std::fabs( y ) * 40 ) * ( 1 - std::fabs( x ) ) + std::exp( -std::fabs( x ) * 40 ) * ( 1 - std::fabs( y ) ) * 0.5f;
        return std::exp( -d * d * 30 ) + rays * 0.8f;
    }, 9 );
    // Money: a coin with a rim and a diamond.
    g.m_tex[T_COIN] = makeTex2( 128, []( float x, float y ) {
        float d = std::sqrt( x * x + y * y );
        float face = 0.94f - ( x + y ) * 0.1f;
        face = lerpf( face, 0.5f, cover( std::fabs( d - 0.54f ) - 0.045f ) );
        face = lerpf( face, 0.5f, cover( std::fabs( ( std::fabs( x ) * 1.2f + std::fabs( y ) - 0.3f ) / 1.56f ) - 0.035f ) );
        return body( d - 0.66f, 0.12f, face );
    } );
    // Data (log crystals): a chip with pins, a darker die and a bright core.
    g.m_tex[T_CHIP] = makeTex2( 128, []( float x, float y ) {
        float die = sdBox( x, y, 0.46f, 0.46f, 0.08f );
        float s = die;
        for ( float c : { -0.26f, 0.0f, 0.26f } )
        {
            s = std::min( s, sdBox( std::fabs( x ) - 0.58f, y - c, 0.12f, 0.05f ) );
            s = std::min( s, sdBox( x - c, std::fabs( y ) - 0.58f, 0.05f, 0.12f ) );
        }
        float face = lerpf( 0.7f, 0.94f - ( x + y ) * 0.08f, cover( die ) );
        float inner = sdBox( x, y, 0.25f, 0.25f, 0.05f );
        face = lerpf( face, 0.68f, cover( inner ) );
        face = lerpf( face, 0.4f, cover( std::fabs( inner ) - 0.035f ) );
        face = lerpf( face, 1.0f, cover( std::sqrt( x * x + y * y ) - 0.1f ) );
        return body( s, 0.09f, face );
    } );
    // Plans: a sheet with a dog-ear and lines.
    g.m_tex[T_SHEET] = makeTex2( 128, []( float x, float y ) {
        static const float flap[] = { 0.08f, -0.58f, 0.44f, -0.22f, 0.08f, -0.22f };
        float              s = std::max( sdBox( x, y, 0.44f, 0.58f, 0.03f ), ( x - y - 0.66f ) * 0.7071f );
        float              face = 0.94f - ( x + y ) * 0.06f;
        float              f = sdPoly( x, y, flap, 3 );
        face = lerpf( face, 0.62f, cover( f ) );
        face = lerpf( face, 0.3f, cover( std::fabs( f ) - 0.02f ) );
        face = lerpf( face, 0.45f, cover( sdBox( x + 0.15f, y + 0.32f, 0.17f, 0.03f ) ) );
        for ( float l : { -0.12f, 0.08f, 0.28f } ) face = lerpf( face, 0.45f, cover( sdBox( x, y - l, 0.28f, 0.03f ) ) );
        return body( s, 0.1f, face );
    } );
    // Keys.
    g.m_tex[T_KEY] = makeTex2( 128, []( float x, float y ) {
        float s = std::fabs( std::sqrt( x * x + ( y + 0.34f ) * ( y + 0.34f ) ) - 0.22f ) - 0.08f;
        s = std::min( s, sdBox( x, y - 0.17f, 0.07f, 0.37f ) );
        s = std::min( s, sdBox( x - 0.15f, y - 0.46f, 0.09f, 0.05f ) );
        s = std::min( s, sdBox( x - 0.13f, y - 0.28f, 0.07f, 0.045f ) );
        return body( s, 0.1f, 0.95f - ( x + y ) * 0.08f );
    } );
    // Equipment: a hexagonal token (its sign is drawn on it).
    g.m_tex[T_TOKEN] = makeTex2( 128, []( float x, float y ) {
        float face = 0.9f - ( x + y ) * 0.1f;
        face = lerpf( face, 0.55f, cover( std::fabs( sdHex( x, y, 0.48f ) ) - 0.03f ) );
        return body( sdHex( x, y, 0.62f ), 0.12f, face );
    } );
    // Four corner brackets round every pickup that is not money.
    g.m_tex[T_BRACKET] = makeTex2( 128, []( float x, float y ) {
        float ax = std::fabs( x ), ay = std::fabs( y );
        float s = std::min( sdBox( ax - 0.62f, ay - 0.78f, 0.17f, 0.045f ), sdBox( ax - 0.78f, ay - 0.62f, 0.045f, 0.17f ) );
        return body( s, 0.06f, 1.0f );
    } );
    // The signs.
    g.m_tex[T_G_PLUS] = makeTex( 128, []( float x, float y, Rng & ) {
        return cover( std::min( sdBox( x, y, 0.13f, 0.5f, 0.03f ), sdBox( x, y, 0.5f, 0.13f, 0.03f ) ) );
    }, 10 );
    g.m_tex[T_G_UP] = makeTex( 128, []( float x, float y, Rng & ) {
        static const float head[] = { 0.0f, -0.6f, 0.5f, -0.05f, -0.5f, -0.05f };
        return cover( std::min( sdPoly( x, y, head, 3 ), sdBox( x, y - 0.25f, 0.15f, 0.32f ) ) );
    }, 11 );
    g.m_tex[T_G_DOWN] = makeTex( 128, []( float x, float y, Rng & ) {
        static const float head[] = { 0.0f, -0.6f, 0.5f, -0.05f, -0.5f, -0.05f };
        return cover( std::min( sdPoly( x, -y, head, 3 ), sdBox( x, -y - 0.25f, 0.15f, 0.32f ) ) );
    }, 12 );
    g.m_tex[T_G_SIDE] = makeTex( 128, []( float x, float y, Rng & ) {
        static const float tip[] = { 0.62f, 0.0f, 0.12f, -0.42f, 0.12f, 0.42f };
        return cover( sdPoly( std::fabs( x ), y, tip, 3 ) );
    }, 13 );
    g.m_tex[T_G_STAR] = makeTex( 128, []( float x, float y, Rng & ) {
        static const float tall[] = { 0.0f, -0.62f, 0.17f, 0.0f, 0.0f, 0.62f, -0.17f, 0.0f };
        static const float wide[] = { -0.62f, 0.0f, 0.0f, -0.17f, 0.62f, 0.0f, 0.0f, 0.17f };
        return cover( std::min( sdPoly( x, y, tall, 4 ), sdPoly( x, y, wide, 4 ) ) );
    }, 14 );
    g.m_tex[T_G_RING] = makeTex( 128, []( float x, float y, Rng & ) {
        return cover( std::fabs( std::sqrt( x * x + y * y ) - 0.38f ) - 0.1f );
    }, 15 );
    g.m_tex[T_G_BOLT] = makeTex( 128, []( float x, float y, Rng & ) {
        static const float a[] = { 0.25f, -0.65f, -0.3f, 0.08f, 0.05f, 0.08f };
        static const float b[] = { -0.05f, -0.08f, 0.3f, -0.08f, -0.25f, 0.65f };
        return cover( std::min( sdPoly( x, y, a, 3 ), sdPoly( x, y, b, 3 ) ) );
    }, 16 );
}

RenderTexture2D hdrTarget( int w, int h, bool depth )
{
    RenderTexture2D t = {};
    t.id = rlLoadFramebuffer();
    rlEnableFramebuffer( t.id );
    t.texture.id = rlLoadTexture( nullptr, w, h, PIXELFORMAT_UNCOMPRESSED_R16G16B16A16, 1 );
    t.texture.width = w;
    t.texture.height = h;
    t.texture.format = PIXELFORMAT_UNCOMPRESSED_R16G16B16A16;
    t.texture.mipmaps = 1;
    rlFramebufferAttach( t.id, t.texture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0 );
    if ( depth )
    {
        t.depth.id = rlLoadTextureDepth( w, h, true );
        t.depth.width = w;
        t.depth.height = h;
        rlFramebufferAttach( t.id, t.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_RENDERBUFFER, 0 );
    }
    if ( !rlFramebufferComplete( t.id ) ) TraceLog( LOG_ERROR, "GFX: HDR target %dx%d incomplete", w, h );
    rlDisableFramebuffer();
    rlTextureParameters( t.texture.id, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_LINEAR );
    rlTextureParameters( t.texture.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_LINEAR );
    rlTextureParameters( t.texture.id, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_CLAMP );
    rlTextureParameters( t.texture.id, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP );
    return t;
}

void fullscreen( Shader s, Texture2D src, int w, int h )
{
    BeginShaderMode( s );
    DrawTexturePro( src, { 0, 0, (float)src.width, (float)-src.height }, { 0, 0, (float)w, (float)h }, { 0, 0 }, 0, WHITE );
    EndShaderMode();
}

Vector3 v3( Color c, float s = 1.0f ) { return { c.r / 255.0f * s, c.g / 255.0f * s, c.b / 255.0f * s }; }

}   // namespace


void Renderer::init( int w, int h, float scale )
{
    if ( g.m_users++ == 0 ) makeShared();
    // Drawn smaller when the graphics setting asks (the Steam Deck), and scaled up on present().
    scale = clampf( scale, 0.4f, 1.0f );
    m_w = std::max( 64, (int)std::lround( w * scale ) );
    m_h = std::max( 64, (int)std::lround( h * scale ) );
    m_up = w / (float)m_w;
    w = m_w;
    h = m_h;
    m_hdr = hdrTarget( w, h, true );
    m_out = LoadRenderTexture( w, h );
    SetTextureFilter( m_out.texture, TEXTURE_FILTER_BILINEAR );
    // The shadows need little detail: the ground softens them anyway.
    m_shadow = LoadRenderTexture( 512, 512 );
    SetTextureFilter( m_shadow.texture, TEXTURE_FILTER_BILINEAR );
    SetTextureWrap( m_shadow.texture, TEXTURE_WRAP_CLAMP );
    // The marks want about a ground unit a texel, or roads lose their edges.
    m_marks = m_quality == 0 ? LoadRenderTexture( 1024, 640 ) : LoadRenderTexture( 2048, 1280 );
    SetTextureFilter( m_marks.texture, TEXTURE_FILTER_BILINEAR );
    SetTextureWrap( m_marks.texture, TEXTURE_WRAP_CLAMP );
    m_lightOrder.reserve( 64 );
    int bw = w / 2, bh = h / 2;
    for ( int i = 0; i < ( m_quality == 0 ? 4 : 6 ) && bw >= 4 && bh >= 4; ++i )
    {
        m_bloom.push_back( hdrTarget( bw, bh, false ) );
        bw /= 2;
        bh /= 2;
    }
    float aspect = w / (float)h;
    m_halfH = std::max( FieldH * 0.5f, FieldW * 0.5f / aspect ) * 1.0f;
    m_center = { FieldW * 0.5f, FieldH * 0.5f };
    m_scale = h / ( 2.0f * m_halfH );
    m_cam.position = { FieldW * 0.5f, CamHeight, FieldH * 0.5f };
    m_cam.target = { FieldW * 0.5f, 0, FieldH * 0.5f };
    m_cam.up = { 0, 0, -1 };
    m_cam.fovy = 2.0f * std::atan( m_halfH / CamHeight ) / Deg;
    m_cam.projection = CAMERA_PERSPECTIVE;
    m_rng.seed( 99 );
}

void Renderer::shutdown()
{
    if ( m_w == 0 ) return;
    m_terrain.unload();
    m_fleet.unload();
    m_deep.unload();
    UnloadRenderTexture( m_out );
    UnloadRenderTexture( m_shadow );
    UnloadRenderTexture( m_marks );
    rlUnloadFramebuffer( m_hdr.id );
    rlUnloadTexture( m_hdr.texture.id );
    if ( m_hdr.depth.id ) rlUnloadTexture( m_hdr.depth.id );
    for ( RenderTexture2D &t : m_bloom )
    {
        rlUnloadFramebuffer( t.id );
        rlUnloadTexture( t.texture.id );
    }
    m_bloom.clear();
    m_w = 0;
    if ( --g.m_users == 0 )
    {
        s_forge.clear();
        UnloadShader( g.m_lit );
        UnloadShader( g.m_glow );
        UnloadShader( g.m_prefilter );
        UnloadShader( g.m_down );
        UnloadShader( g.m_up );
        UnloadShader( g.m_final );
        UnloadShader( g.m_shadow );
        UnloadShader( g.m_mark );
        UnloadShader( g.m_fire );
        UnloadTexture( g.m_noise );
        MemFree( g.m_mat.maps );
        MemFree( g.m_shadowMat.maps );
        g.m_mat = g.m_shadowMat = {};
        for ( Texture2D &t : g.m_tex ) UnloadTexture( t );
    }
}

void Renderer::setTheme( const Catalog &cat, const std::string &theme, uint32_t seed )
{
    float aspect = m_w / (float)m_h;
    m_terrain.setup( cat, theme, seed, m_halfH * aspect );
    m_fleet.renew();
    m_deep.clear();
    m_freshTheme = true;
}

void Renderer::reset()
{
    m_parts.clear();
    m_lights.clear();
    m_debris.clear();
    m_scorch.clear();
    m_waves.clear();
    m_falling.clear();
    m_deep.clear();
    m_hurtBefore.clear();
    m_shake = 0;
    m_hurt = 0;
}

Rectangle Renderer::fieldRect() const
{
    Vector2 a = toPixels( { 0, 0 } ), b = toPixels( { FieldW, FieldH } );
    return { a.x * m_up, a.y * m_up, ( b.x - a.x ) * m_up, ( b.y - a.y ) * m_up };
}

void Renderer::setView( Vector2 center, float halfH )
{
    m_center = center;
    m_halfH = halfH;
    m_scale = m_h / ( 2.0f * m_halfH );
    m_cam.fovy = 2.0f * std::atan( m_halfH / CamHeight ) / Deg;
}

Vector2 Renderer::toPixels( Vector2 f ) const
{
    return { m_w * 0.5f + ( f.x - m_center.x ) * m_scale, m_h * 0.5f + ( f.y - m_center.y ) * m_scale };
}

Vector3 Renderer::groundPoint( Vector2 f, double scroll ) const
{
    float x = FieldW * 0.5f + ( f.x - FieldW * 0.5f ) / GroundFactor;
    float z = FieldH * 0.5f + ( f.y - FieldH * 0.5f ) / GroundFactor;
    return { x, m_terrain.heightAt( x, z, scroll ), z };
}

void Renderer::puff( Vector2 at, Vector2 vel, float size0, float size1, float life, float wait, float hue, bool ground )
{
    Particle p;
    p.m_fire = true;
    p.m_pos = at;
    p.m_vel = vel;
    p.m_size0 = size0;
    p.m_size1 = size1;
    p.m_life = life;
    p.m_age = -wait;
    p.m_drag = 2.6f;
    p.m_rot = m_rng.range( 0, 360 );
    p.m_spin = m_rng.range( -40, 40 );
    p.m_ground = ground;
    p.m_c0 = { 0, (unsigned char)m_rng.below( 256 ), (unsigned char)( clampf( hue, 0.0f, 1.0f ) * 255 ), 255 };
    m_parts.push_back( p );
}

Vector3 Renderer::smokeLight() const
{
    const Look &L = m_terrain.look();
    // The smoke takes the light of the place.
    Vector3 smoke = Vector3Add( Vector3Scale( v3( L.m_ambUp ), 0.3f ), Vector3Scale( v3( L.m_sunColor, L.m_sunPower ), 0.12f ) );
    if ( L.m_space ) smoke = { 0.09f, 0.085f, 0.09f };
    return smoke;
}

void Renderer::drawFire()
{
    Vector3 smoke = smokeLight();
    SetShaderValue( g.m_fire, g.m_locSmoke, &smoke, SHADER_UNIFORM_VEC3 );
    BeginShaderMode( g.m_fire );
    BeginBlendMode( BLEND_ALPHA_PREMULTIPLY );
    const Texture2D &t = g.m_noise;
    for ( const Particle &p : m_parts )
    {
        if ( !p.m_fire || p.m_age < 0 ) continue;
        float   u = clampf( p.m_age / p.m_life, 0.0f, 1.0f ), k = 1.0f - ( 1.0f - u ) * ( 1.0f - u );
        float   size = lerpf( p.m_size0, p.m_size1, k ) * m_scale * 1.25f;
        Vector2 at = toPixels( p.m_pos );
        DrawTexturePro( t, { 0, 0, (float)t.width, (float)t.height }, { at.x, at.y, size, size }, { size * 0.5f, size * 0.5f }, p.m_rot,
                        { (unsigned char)( u * 255 ), p.m_c0.g, p.m_c0.b, p.m_c0.a } );
    }
    EndBlendMode();
    EndShaderMode();
}

void Renderer::explode( Vector2 at, int size, bool ground, Color tint )
{
    float s = (float)( size + 1 );
    if ( ground && m_scorch.size() < 160 )
    {
        Scorch c;
        c.m_pos = at;
        c.m_r = 11.0f + 14.0f * size + m_rng.range( 0.0f, 6.0f );
        c.m_rot = m_rng.range( 0, 360 );
        m_scorch.push_back( c );
    }
    auto  P = [&]() {
        Particle p;
        p.m_pos = at;
        p.m_ground = ground;
        return p;
    };
    // A short flash: it lights the place up, but leaves the fire its colours.
    Particle f = P();
    f.m_tex = T_SOFT;
    f.m_life = 0.07f + 0.02f * s;
    f.m_size0 = 48 * s;
    f.m_size1 = 26 * s;
    f.m_c0 = { 255, 226, 176, 210 };
    f.m_c1 = { 255, 140, 50, 0 };
    f.m_boost = m_softFlash ? 0.9f : 1.7f;
    m_parts.push_back( f );
    // What burns in a colour of its own (crystal, spores, the unified) keeps it.
    float hue = 0.0f;
    if ( tint.a > 0 && ( tint.r != 255 || tint.g != 255 || tint.b != 255 ) )
    {
        Vector3 h = ColorToHSV( tint );
        hue = h.y < 0.25f ? 0.56f : std::max( 0.02f, h.x / 360.0f );
        if ( h.x < 50.0f || h.x > 345.0f ) hue = 0.0f;
    }
    // The fireball in puffs: a core at once, more bursting out of it a little later, larger ones slower.
    int nFire = 4 + 4 * size;
    for ( int i = 0; i < nFire; ++i )
    {
        float a = m_rng.range( 0, 360 ), u = i / (float)nFire, v = m_rng.range( 12, 70 ) * std::sqrt( s ) * ( 0.4f + u );
        float q = std::pow( s, 0.75f );
        puff( add( at, mul( dirOf( a ), m_rng.range( 0.0f, 9.0f ) * s * u ) ), mul( dirOf( a ), v ), m_rng.range( 14, 24 ) * q, m_rng.range( 44, 72 ) * q,
              m_rng.range( 0.45f, 0.75f ) + 0.16f * s, u * 0.05f * s, hue, ground );
    }
    int nSpark = 6 + 8 * size;
    for ( int i = 0; i < nSpark; ++i )
    {
        Particle p = P();
        p.m_tex = T_STREAK;
        float a = m_rng.range( 0, 360 );
        p.m_vel = mul( dirOf( a ), m_rng.range( 200, 520 ) * ( 0.8f + 0.2f * s ) );
        p.m_life = m_rng.range( 0.25f, 0.55f );
        p.m_size0 = m_rng.range( 3, 6 );
        p.m_size1 = 1;
        p.m_c0 = { 255, 240, 190, 255 };
        p.m_c1 = { 255, 120, 30, 0 };
        p.m_drag = 3.0f;
        p.m_stretch = 3.0f;
        p.m_boost = 3.5f;
        m_parts.push_back( p );
    }
    // Embers: a few small glowing bits that drift out slowly and die down (smaller than any bullet).
    int nEmber = 3 + 4 * size;
    for ( int i = 0; i < nEmber; ++i )
    {
        Particle p = P();
        p.m_tex = T_SOFT;
        p.m_vel = mul( dirOf( m_rng.range( 0, 360 ) ), m_rng.range( 40, 140 ) * std::sqrt( s ) );
        p.m_life = m_rng.range( 0.5f, 1.1f );
        p.m_size0 = m_rng.range( 2.5f, 4.0f );
        p.m_size1 = 1.0f;
        p.m_c0 = { 255, 190, 110, 255 };
        p.m_c1 = { 200, 50, 10, 0 };
        p.m_drag = 2.2f;
        p.m_boost = 2.4f;
        m_parts.push_back( p );
    }
    if ( size >= 1 )
    {
        // A thin front; the great blasts bend the picture with it.
        Particle r = P();
        r.m_tex = T_RING;
        r.m_life = 0.22f + 0.06f * s;
        r.m_size0 = 16 * s;
        r.m_size1 = 88 * s;
        r.m_c0 = { 255, 214, 170, (unsigned char)( size >= 2 ? 90 : 120 ) };
        r.m_c1 = { 255, 140, 80, 0 };
        r.m_boost = 1.3f;
        m_parts.push_back( r );
    }
    if ( size >= 2 && m_waves.size() < 6 )
        m_waves.push_back( { at, 0.0f, 0.42f + 0.1f * s, 95.0f * s, m_softFlash ? 0.4f : 1.0f } );
    if ( size >= 1 && !ground && !m_terrain.look().m_space && m_falling.size() < 24 )
        for ( int i = 0; i < size + 1; ++i )
        {
            Falling w;
            w.m_pos = at;
            w.m_vel = mul( dirOf( m_rng.range( 0, 360 ) ), m_rng.range( 30, 110 ) );
            w.m_life = m_rng.range( 0.6f, 1.1f );
            w.m_size = 0.7f + 0.25f * size;
            m_falling.push_back( w );
        }
    GlowLight L;
    L.m_pos = ground ? groundPoint( at, m_scroll ) : Vector3{ at.x, 30.0f, at.y };
    L.m_pos.y += 30.0f;
    L.m_color = { 255, 170, 90, 255 };
    L.m_radius = 160 * s;
    L.m_power = m_softFlash ? 1.1f : 3.0f;
    L.m_life = 0.3f + 0.12f * s;
    m_lights.push_back( L );
    if ( !ground )
        for ( int i = 0; i < 2 + 3 * size; ++i )
        {
            Debris d;
            d.m_pos = { at.x, 0, at.y };
            float a = m_rng.range( 0, 360 );
            Vector2 v = mul( dirOf( a ), m_rng.range( 60, 220 ) );
            d.m_vel = { v.x, m_rng.range( -260, 60 ), v.y };
            d.m_axis = Vector3Normalize( { m_rng.range( -1, 1 ), m_rng.range( -1, 1 ), m_rng.range( -1, 1 ) } );
            d.m_spin = m_rng.range( 200, 700 );
            d.m_life = m_rng.range( 0.6f, 1.2f );
            d.m_size = m_rng.range( 1.5f, 4.0f ) * std::sqrt( s );
            d.m_color = { 90, 90, 100, 255 };
            m_debris.push_back( d );
        }
}

void Renderer::events( const World &w )
{
    for ( const SimEvent &e : w.m_events )
    {
        switch ( e.m_type )
        {
        case EvE::EXPLODE: explode( e.m_pos, (int)e.m_a, e.m_ground, e.m_color ); break;
        case EvE::GRAZE:
        {
            // A graze: a small blue spark where the bullet passed.
            Particle p;
            p.m_pos = e.m_pos;
            p.m_tex = T_SPARK;
            p.m_life = 0.18f;
            p.m_size0 = 14;
            p.m_size1 = 4;
            p.m_c0 = { 150, 220, 255, 255 };
            p.m_c1 = { 80, 140, 255, 0 };
            p.m_boost = 2.5f;
            m_parts.push_back( p );
            break;
        }
        case EvE::HIT:
        case EvE::SPARK:
        {
            for ( int i = 0; i < ( e.m_type == EvE::HIT ? 3 : 2 ); ++i )
            {
                Particle p;
                p.m_pos = e.m_pos;
                p.m_tex = T_STREAK;
                p.m_vel = mul( dirOf( m_rng.range( 90, 270 ) ), m_rng.range( 120, 320 ) );
                p.m_life = m_rng.range( 0.1f, 0.22f );
                p.m_size0 = 4;
                p.m_size1 = 1;
                p.m_c0 = e.m_type == EvE::HIT ? Color{ 255, 230, 180, 255 } : Color{ 200, 220, 255, 255 };
                p.m_c1 = { 255, 120, 40, 0 };
                p.m_stretch = 2.5f;
                p.m_boost = 3.0f;
                m_parts.push_back( p );
            }
            break;
        }
        case EvE::PLAYERHIT:
        {
            if ( e.m_b < 0.5f ) m_hurt = std::min( m_softFlash ? 0.35f : 1.0f, m_hurt + ( 0.35f + e.m_a * 0.02f ) * ( m_softFlash ? 0.4f : 1.0f ) );
            Particle p;
            p.m_pos = e.m_pos;
            p.m_tex = e.m_b > 0.5f ? T_HEX : T_SOFT;
            p.m_life = 0.25f;
            p.m_size0 = 40;
            p.m_size1 = 70;
            p.m_c0 = e.m_b > 0.5f ? Color{ 120, 200, 255, 255 } : Color{ 255, 90, 60, 255 };
            p.m_c1 = { p.m_c0.r, p.m_c0.g, p.m_c0.b, 0 };
            p.m_boost = 2.5f;
            m_parts.push_back( p );
            break;
        }
        case EvE::SHAKE: m_shake = std::min( 1.6f, m_shake + e.m_a ); break;
        case EvE::PICKUP:
        {
            Particle p;
            p.m_pos = e.m_pos;
            p.m_tex = T_RING;
            p.m_life = 0.3f;
            p.m_size0 = 10;
            p.m_size1 = 50;
            p.m_c0 = e.m_name == "credits" ? Color{ 255, 220, 120, 255 } : Color{ 160, 255, 220, 255 };
            p.m_c1 = { p.m_c0.r, p.m_c0.g, p.m_c0.b, 0 };
            m_parts.push_back( p );
            break;
        }
        case EvE::CHAIN:
        {
            // A jagged arc of short-lived streak segments.
            Vector2 a = e.m_pos, b = e.m_to;
            int     n = 6;
            Vector2 prev = a;
            for ( int i = 1; i <= n; ++i )
            {
                Vector2 q = add( a, mul( sub( b, a ), i / (float)n ) );
                if ( i < n ) q = add( q, { m_rng.range( -10, 10 ), m_rng.range( -10, 10 ) } );
                Particle p;
                p.m_pos = mul( add( prev, q ), 0.5f );
                p.m_tex = T_STREAK;
                p.m_life = 0.12f;
                Vector2 d = sub( q, prev );
                p.m_vel = mul( norm( d ), 0.01f );
                p.m_size0 = p.m_size1 = 5;
                p.m_stretch = len( d ) / 5.0f;
                p.m_c0 = e.m_color;
                p.m_c1 = { e.m_color.r, e.m_color.g, e.m_color.b, 0 };
                p.m_boost = 4.0f;
                m_parts.push_back( p );
                prev = q;
            }
            break;
        }
        case EvE::NOVA:
        {
            Particle r;
            r.m_pos = e.m_pos;
            r.m_tex = T_RING;
            r.m_life = 0.6f;
            r.m_size0 = 20;
            r.m_size1 = e.m_a * 2.2f;
            r.m_c0 = e.m_color;
            r.m_c1 = { e.m_color.r, e.m_color.g, e.m_color.b, 0 };
            r.m_boost = 2.2f;
            m_parts.push_back( r );
            if ( m_waves.size() < 6 ) m_waves.push_back( { e.m_pos, 0.0f, 0.6f, e.m_a * 1.1f, m_softFlash ? 0.5f : 1.3f } );
            GlowLight L;
            L.m_pos = { e.m_pos.x, 60, e.m_pos.y };
            L.m_color = e.m_color;
            L.m_radius = 600;
            L.m_power = 3;
            L.m_life = 0.5f;
            m_lights.push_back( L );
            break;
        }
        case EvE::BOSSDIE:
            for ( int i = 0; i < 6; ++i )
                explode( add( e.m_pos, { m_rng.range( -60, 60 ), m_rng.range( -40, 40 ) } ), i == 0 ? 3 : 2, false, WHITE );
            m_shake = 1.6f;
            break;
        case EvE::SHOT:
            // The gun jumps back (a beam burns steadily: it does not).
            if ( e.m_name != "beam" && e.m_b >= 0 && e.m_b < 2 ) ( e.m_a == 0 ? m_kick[(int)e.m_b].x : m_kick[(int)e.m_b].y ) = 1.0f;
            if ( e.m_a == 0 )
            {
                GlowLight L;
                L.m_pos = { e.m_pos.x, 20, e.m_pos.y - 20 };
                L.m_color = { 160, 220, 255, 255 };
                L.m_radius = 90;
                L.m_power = 1.2f;
                L.m_life = 0.06f;
                m_lights.push_back( L );
            }
            break;
        default: break;
        }
    }
    size_t most = m_quality == 0 ? 2500 : m_quality == 1 ? 4000 : 6000;
    if ( m_parts.size() > most ) m_parts.erase( m_parts.begin(), m_parts.begin() + (long)( m_parts.size() - most ) );
    if ( m_lights.size() > 40 ) m_lights.erase( m_lights.begin(), m_lights.begin() + (long)( m_lights.size() - 40 ) );
}

void Renderer::update( const World &w, float dt )
{
    if ( w.m_level != m_warmed ) warm( w );
    m_time += dt;
    m_scroll = w.m_scrollPos;
    m_groundV = w.m_scroll * GroundFactor;
    moveScene( w, dt );
    for ( Particle &p : m_parts )
    {
        p.m_age += dt;
        if ( p.m_age < 0 )
        {
            if ( p.m_ground ) p.m_pos.y += m_groundV * dt;
            continue;   // still to come
        }
        p.m_vel = mul( p.m_vel, std::max( 0.0f, 1.0f - p.m_drag * dt ) );
        p.m_pos = add( p.m_pos, mul( p.m_vel, dt ) );
        if ( p.m_ground ) p.m_pos.y += m_groundV * dt;
        p.m_rot += p.m_spin * dt;
    }
    m_parts.erase( std::remove_if( m_parts.begin(), m_parts.end(), []( const Particle &p ) { return p.m_age >= p.m_life; } ),
                   m_parts.end() );
    for ( Wave &v : m_waves ) v.m_age += dt;
    m_waves.erase( std::remove_if( m_waves.begin(), m_waves.end(), []( const Wave &v ) { return v.m_age >= v.m_life; } ), m_waves.end() );
    for ( size_t i = 0; i < m_falling.size(); )
    {
        // Burning pieces fall away to the ground, trailing fire, and strike there.
        Falling &p = m_falling[i];
        p.m_age += dt;
        p.m_pos = add( p.m_pos, mul( p.m_vel, dt ) );
        p.m_pos.y += m_groundV * dt * ( p.m_age / p.m_life );
        float t = clampf( p.m_age / p.m_life, 0.0f, 1.0f ), far = lerpf( 1.0f, GroundFactor * 0.8f, t );
        if ( p.m_age >= p.m_next )
        {
            p.m_next = p.m_age + 0.035f;
            puff( p.m_pos, { m_rng.range( -8, 8 ), m_rng.range( -8, 8 ) }, 11.0f * p.m_size * far, 26.0f * p.m_size * far, 0.42f, 0.0f, 0.0f, false );
        }
        if ( p.m_age >= p.m_life )
        {
            Vector2 at = p.m_pos;
            bool    big = p.m_size > 1.1f;
            m_falling.erase( m_falling.begin() + (long)i );
            explode( at, big ? 1 : 0, true, WHITE );
            continue;
        }
        ++i;
    }
    for ( Scorch &s : m_scorch )
    {
        s.m_age += dt;
        s.m_pos.y += m_groundV * dt;
    }
    m_scorch.erase( std::remove_if( m_scorch.begin(), m_scorch.end(), []( const Scorch &s ) { return s.m_pos.y > FieldH + 120.0f; } ),
                    m_scorch.end() );
    for ( GlowLight &l : m_lights ) l.m_age += dt;
    m_lights.erase( std::remove_if( m_lights.begin(), m_lights.end(), []( const GlowLight &l ) { return l.m_age >= l.m_life; } ),
                    m_lights.end() );
    for ( Debris &d : m_debris )
    {
        d.m_age += dt;
        d.m_vel.y -= 300.0f * dt;
        d.m_pos = Vector3Add( d.m_pos, Vector3Scale( d.m_vel, dt ) );
        d.m_rot += d.m_spin * dt;
    }
    m_debris.erase( std::remove_if( m_debris.begin(), m_debris.end(), []( const Debris &d ) { return d.m_age >= d.m_life; } ),
                    m_debris.end() );
    m_shake = std::max( 0.0f, m_shake - dt * 2.2f );
    float s = m_shake * m_shake * 9.0f * m_shakeAmount;
    m_shakeOff = { m_rng.range( -s, s ), m_rng.range( -s, s ) };
    m_hurt = std::max( 0.0f, m_hurt - dt * 1.6f );
    for ( Vector2 &k : m_kick ) k = { std::max( 0.0f, k.x - dt * 9.0f ), std::max( 0.0f, k.y - dt * 7.0f ) };
    smoulder( w, dt );
    // Exhaust behind the pilots' ships: sixty puffs a second, however many pictures there are.
    m_puff = std::min( m_puff + dt * 60.0f, 4.0f );
    const int puffs = (int)( m_puff + 0.01f );
    m_puff -= (float)puffs;
    for ( const Player &p : w.m_players )
    {
        if ( !p.m_active || !p.m_alive || !p.m_ship ) continue;
        const ModelMesh &mm = s_forge.get( *w.m_cat, p.m_ship->m_model );
        for ( size_t i = 0; i < mm.m_engines.size() * (size_t)puffs; ++i )
        {
            Particle q;
            q.m_age = (float)( i / mm.m_engines.size() ) / 60.0f;
            q.m_pos = { p.m_pos.x + mm.m_engines[i % mm.m_engines.size()].x, p.m_pos.y + mm.m_engines[i % mm.m_engines.size()].z };
            q.m_vel = { m_rng.range( -15, 15 ), m_rng.range( 220, 320 ) };
            q.m_pos = add( q.m_pos, mul( q.m_vel, q.m_age ) );
            q.m_tex = T_SOFT;
            q.m_life = 0.12f;
            q.m_size0 = 7;
            q.m_size1 = 2;
            q.m_c0 = mm.m_engineColors[i % mm.m_engines.size()];
            q.m_c1 = { q.m_c0.r, (unsigned char)( q.m_c0.g / 2 ), q.m_c0.b, 0 };
            q.m_boost = 2.5f;
            m_parts.push_back( q );
        }
    }
}

void Renderer::moveScene( const World &w, float dt )
{
    if ( w.m_level && w.m_cat )
    {
        // Each ground has its mood; one takes the whole mission, on the endless flights three minutes from each new ground on.
        float whole = w.m_level->m_length;
        for ( Terrain *t : { &m_terrain, m_terrain.next() } )
            if ( t )
            {
                if ( t->moodless() ) t->setMood( *w.m_cat, Mood::choose( *w.m_cat, t->name(), *w.m_level ), w.m_time );
                t->setProgress( whole > 600.0f ? ( w.m_time - t->moodFrom() ) / 180.0f : w.m_time / std::max( 1.0f, whole ) );
            }
        if ( w.m_land && w.m_land->name() == m_terrain.name() ) m_terrain.setSite( w.m_site );
        if ( w.m_landNext && m_terrain.next() && w.m_landNext->name() == m_terrain.next()->name() ) m_terrain.next()->setSite( w.m_siteNext );
        // The landmarks are built at the start, not when they come into view (on an endless flight each with its ground).
        auto build = [&]( const EnemyDef *d ) {
            if ( !d ) return;
            s_forge.get( *w.m_cat, d->m_model );
            for ( const Line &l : d->m_acts )
                if ( l.has( "model" ) ) s_forge.get( *w.m_cat, l.str( "model" ) );
        };
        if ( m_freshTheme && whole <= 600.0f )
            for ( const auto &[ground, d] : w.m_sightOf ) build( d );
        if ( m_freshTheme || m_sightShift != w.m_shift.m_n )
        {
            build( w.m_sight );
            build( w.m_sightNext );
        }
        m_freshTheme = false;
        m_sightShift = w.m_shift.m_n;
    }
    m_deep.update( dt, w.m_scroll * ( m_terrain.look().m_space ? 0.5f : 1.0f ) );
    m_fleet.update( w, m_terrain, s_forge, m_deep );
    m_sights.update( w, m_terrain, m_deep );
}

void Renderer::drawScene( const World &w )
{
    const Look &L = m_terrain.look();
    m_sights.draw( w, m_terrain, s_forge, m_time, [&]( const ModelMesh &m, const Matrix &at, float foot ) {
        Vector4 stand = { foot, lerpf( 1.0f, L.m_groundLight, 0.68f ) * 0.98f * std::sqrt( m_terrain.dusk() ), 0.82f, 1.0f };
        SetShaderValue( g.m_lit, g.m_locStand, &stand, SHADER_UNIFORM_VEC4 );
        drawMeshes( m, at, 0.0f, 0.0f, g.m_mat );
    }, m_deep );
    FleetFrame ff;
    ff.m_camPos = m_cam.position;
    ff.m_time = m_time;
    ff.m_shadowTex = L.m_space ? 0 : m_shadow.texture.id;
    ff.m_shadowRect = m_shadowRect;
    ff.m_shadowY = -GroundDepth;
    m_fleet.draw( w, m_terrain, s_forge, ff, m_deep );
}

void Renderer::setLights( const World &w )
{
    const Look &L = m_terrain.shipLook();
    Shader     &s = g.m_lit;
    Vector3     sun = L.m_sunDir, sunCol = v3( L.m_sunColor, L.m_sunPower ), up = v3( L.m_ambUp ), down = v3( L.m_ambDown );
    SetShaderValue( s, g.m_locSun, &sun, SHADER_UNIFORM_VEC3 );
    SetShaderValue( s, g.m_locSunCol, &sunCol, SHADER_UNIFORM_VEC3 );
    SetShaderValue( s, g.m_locAmbUp, &up, SHADER_UNIFORM_VEC3 );
    SetShaderValue( s, g.m_locAmbDown, &down, SHADER_UNIFORM_VEC3 );
    SetShaderValue( s, g.m_locCam, &m_cam.position, SHADER_UNIFORM_VEC3 );
    Vector4 fog = { L.m_fog.r / 255.0f, L.m_fog.g / 255.0f, L.m_fog.b / 255.0f, L.m_space ? 0.0f : L.m_fogDensity };
    SetShaderValue( s, g.m_locFog, &fog, SHADER_UNIFORM_VEC4 );
    float emit = 3.2f;
    SetShaderValue( s, g.m_locEmit, &emit, SHADER_UNIFORM_FLOAT );
    SetShaderValue( s, g.m_locTime, &m_time, SHADER_UNIFORM_FLOAT );
    // The brightest lights of the moment: the pilots' engines first, then explosions and muzzles by strength.
    int n = 0;
    for ( const Player &p : w.m_players )
        if ( p.m_active && p.m_alive && n < MaxGlowLights )
        {
            m_lightPos[n] = { p.m_pos.x, 20.0f, p.m_pos.y + 20.0f, 110.0f };
            m_lightCol[n] = { 0.6f, 0.8f, 1.0f, 0.9f };
            ++n;
        }
    m_lightOrder.clear();
    for ( size_t i = 0; i < m_lights.size(); ++i )
    {
        const GlowLight &l = m_lights[i];
        m_lightOrder.push_back( { l.m_power * ( 1.0f - l.m_age / l.m_life ) * l.m_radius, (int)i } );
    }
    std::sort( m_lightOrder.begin(), m_lightOrder.end(),
               []( const auto &a, const auto &b ) { return a.first > b.first; } );
    for ( size_t i = 0; i < m_lightOrder.size() && n < MaxGlowLights; ++i, ++n )
    {
        const GlowLight &l = m_lights[(size_t)m_lightOrder[i].second];
        float            k = 1.0f - l.m_age / l.m_life;
        m_lightPos[n] = { l.m_pos.x, l.m_pos.y, l.m_pos.z, l.m_radius };
        m_lightCol[n] = { l.m_color.r / 255.0f, l.m_color.g / 255.0f, l.m_color.b / 255.0f, l.m_power * k };
    }
    m_lightN = n;
    SetShaderValue( s, g.m_locCount, &n, SHADER_UNIFORM_INT );
    if ( n > 0 )
    {
        SetShaderValueV( s, g.m_locLightPos, m_lightPos, SHADER_UNIFORM_VEC4, n );
        SetShaderValueV( s, g.m_locLightCol, m_lightCol, SHADER_UNIFORM_VEC4, n );
    }
    Vector4 tint = { 1, 1, 1, 1 };
    SetShaderValue( s, g.m_locTint, &tint, SHADER_UNIFORM_VEC4 );
    float flash = 0;
    SetShaderValue( s, g.m_locFlash, &flash, SHADER_UNIFORM_FLOAT );
}

Matrix Renderer::modelMatrix( Vector3 at, float face, float bank, float scale, float pitch ) const
{
    float yaw = ( 180.0f - face ) * Deg;
    return MatrixMultiply( MatrixMultiply( MatrixMultiply( MatrixScale( scale, scale, scale ), MatrixRotateZ( -bank * 0.6f ) ),
                                           MatrixRotateX( pitch ) ),
                           MatrixMultiply( MatrixRotateY( yaw ), MatrixTranslate( at.x, at.y, at.z ) ) );
}

void Renderer::drawMeshes( const ModelMesh &m, const Matrix &rest, float face, float head, Material &mat )
{
    if ( m.m_hasBase ) DrawMesh( m.m_base, mat, rest );
    if ( m.m_hasHead )
    {
        float  dy = ( face - head ) * Deg;
        Matrix hm = MatrixMultiply( MatrixMultiply( MatrixTranslate( -m.m_pivot.x, 0, -m.m_pivot.z ), MatrixRotateY( dy ) ),
                                    MatrixTranslate( m.m_pivot.x, 0, m.m_pivot.z ) );
        DrawMesh( m.m_head, mat, MatrixMultiply( hm, rest ) );
    }
    if ( m.m_hasSpin ) DrawMesh( m.m_spin, mat, MatrixMultiply( MatrixRotateY( m_time * m.m_spinSpeed * Deg ), rest ) );
}

void Renderer::drawModel( const ModelMesh &m, Vector3 at, float face, float bank, float scale, float flash, float head,
                          Color tint, float pitch )
{
    Shader &s = g.m_lit;
    // A boss under steady fire would never stop flashing: large hulls light up less, or nobody would see their scars.
    float   f = clampf( flash, 0, 1 ) * lerpf( 0.7f, 0.3f, clampf( ( m.m_radius * scale - 50.0f ) / 60.0f, 0.0f, 1.0f ) );
    SetShaderValue( s, g.m_locFlash, &f, SHADER_UNIFORM_FLOAT );
    Vector4 t = { tint.r / 255.0f, tint.g / 255.0f, tint.b / 255.0f, 1 };
    SetShaderValue( s, g.m_locTint, &t, SHADER_UNIFORM_VEC4 );
    SetShaderValue( s, g.m_locPaint, &m_paintNow, SHADER_UNIFORM_VEC4 );
    SetShaderValue( s, g.m_locHarm, &m_harmNow.m_scars, SHADER_UNIFORM_VEC4 );
    SetShaderValue( s, g.m_locLamps, &m_harmNow.m_lamps, SHADER_UNIFORM_FLOAT );
    SetShaderValue( s, g.m_locWoundN, &m_harmNow.m_woundN, SHADER_UNIFORM_INT );
    if ( m_harmNow.m_woundN > 0 ) SetShaderValueV( s, g.m_locWounds, m_harmNow.m_wounds, SHADER_UNIFORM_VEC4, m_harmNow.m_woundN );
    SetShaderValue( s, g.m_locRecoil, &m_recoilNow, SHADER_UNIFORM_VEC2 );
    drawMeshes( m, modelMatrix( at, face, bank, scale, pitch ), face, head, g.m_mat );
    f = 0;
    SetShaderValue( s, g.m_locFlash, &f, SHADER_UNIFORM_FLOAT );
}

const ModelMesh &Renderer::dressed( const Player &p, const Catalog &cat ) const
{
    const ModelDef *hull = cat.model( p.m_ship->m_model );
    if ( !hull ) return s_forge.get( cat, p.m_ship->m_model );
    std::string key = dressKey( p );
    if ( const ModelMesh *m = s_forge.kept( key ) ) return *m;
    return s_forge.keep( key, dressHull( *hull, s_forge.get( cat, p.m_ship->m_model ), p ) );
}

Harm Renderer::harmOf( const Enemy &e, const ModelMesh &m ) const
{
    Harm h;
    if ( e.m_def->m_invulnerable || e.m_hpMax <= 0 ) return h;
    int step = harmStep( e.m_hp / e.m_hpMax );
    if ( step == 0 ) return h;
    static const float bad[] = { 0.0f, 0.38f, 0.7f, 1.0f };
    h.m_scars = { bad[step], std::fmod( e.m_id * 0.6180339f, 1.0f ), clampf( m.m_radius * 0.24f, 5.0f, 20.0f ), 0.0f };
    // The lamps fail now and then, at the end more often than not.
    float beat = std::fmod( std::floor( m_time * 13.0f + e.m_id * 7.0f ) * 0.7548777f, 1.0f );
    if ( step >= 2 && beat < ( step == 2 ? 0.25f : 0.5f ) ) h.m_lamps = 0.2f;
    if ( step >= 2 && m_softFlash ) h.m_lamps = 0.55f;   // no flicker for those who asked for calm light
    bool large = e.m_def->m_kind == EnemyKindE::BOSS || m.m_radius * e.m_def->m_scale > 55.0f;
    h.m_woundN = std::min( { large ? step * 2 : step - 1, MaxWounds, (int)m.m_spots.size() } );
    for ( int i = 0; i < h.m_woundN; ++i )
    {
        const Vector3 &s = m.m_spots[(size_t)( e.m_id + i ) % m.m_spots.size()];
        h.m_wounds[i] = { s.x, s.z, clampf( m.m_radius * ( large ? 0.17f : 0.3f ), 4.0f, 32.0f ), 1.0f };
    }
    return h;
}

Harm Renderer::harmOf( const Player &p, int i ) const
{
    Harm h;
    int  step = p.m_armorMax > 0 ? harmStep( p.m_armor / p.m_armorMax ) : 0;
    if ( step == 0 ) return h;
    static const float bad[] = { 0.0f, 0.22f, 0.42f, 0.62f };
    h.m_scars = { bad[step], 0.31f + 0.4f * i, 5.5f, 0.0f };
    if ( step == 3 && std::fmod( std::floor( m_time * 11.0f ) * 0.7548777f, 1.0f ) < 0.3f && !m_softFlash ) h.m_lamps = 0.35f;
    return h;
}

void Renderer::drawStumps( const World &w, const Catalog &cat, size_t enemy, Vector3 at )
{
    const Enemy &e = w.m_enemies[enemy];
    // Its parts keep their places in its frame (World::worldPos); a place nobody holds has been shot away.
    Vector2 fwd = dirOf( e.m_face ), right = { -fwd.y, fwd.x };
    float   s = ( e.m_ground ? GroundFactor : 1.0f ) * e.m_def->m_scale;
    int     nr = 0;
    for ( const PartRef &pr : e.m_def->m_parts )
    {
        ++nr;
        const EnemyDef *pd = cat.enemy( pr.m_enemy );
        if ( !pd ) continue;
        bool there = false;
        for ( const Enemy &o : w.m_enemies )
            there = there || ( o.m_parent == (int)enemy && !o.m_dead && !o.m_gone && o.m_def == pd && o.m_off.x == pr.m_x && o.m_off.y == pr.m_z );
        if ( there ) continue;
        ModelMesh mm = s_forge.get( cat, pd->m_model );   // a copy (of the handles): what is burnt out no longer spins
        mm.m_spinSpeed = 0.0f;
        m_harmNow = {};
        m_harmNow.m_scars = { 1.0f, std::fmod( ( e.m_id + nr ) * 0.6180339f, 1.0f ), clampf( mm.m_radius * 0.3f, 3.0f, 14.0f ), 1.0f };
        Vector3 spot = { at.x + ( right.x * pr.m_x + fwd.x * pr.m_z ) * s, at.y + pr.m_y * e.m_def->m_scale,
                         at.z + ( right.y * pr.m_x + fwd.y * pr.m_z ) * s };
        drawModel( mm, spot, e.m_face, e.m_bank, pd->m_scale, 0, e.m_face, WHITE );
    }
    m_harmNow = {};
}

void Renderer::warm( const World &w )
{
    m_warmed = w.m_level;
    if ( !w.m_level || !w.m_cat ) return;
    // The waves' enemies, and what these carry, launch, break into and leave behind.
    std::vector<std::string> todo;
    std::set<std::string>    seen;
    for ( const LevelEvent &e : w.m_level->m_events ) todo.push_back( e.m_p.arg( 0 ) );
    while ( !todo.empty() )
    {
        std::string n = todo.back();
        todo.pop_back();
        const EnemyDef *d = n.empty() || !seen.insert( n ).second ? nullptr : w.m_cat->enemy( n );
        if ( !d ) continue;
        s_forge.get( *w.m_cat, d->m_model );
        for ( const PartRef &p : d->m_parts ) todo.push_back( p.m_enemy );
        for ( const FireDef &f : d->m_fire ) todo.push_back( f.m_spawn );
        for ( const std::string &s : { d->m_split, d->m_ruin, d->m_flock } ) todo.push_back( s );
    }
}

void Renderer::burn( Vector2 at, Vector2 vel, float size, bool ground, int kind )
{
    Particle p;
    p.m_pos = at;
    p.m_ground = ground;
    p.m_rot = m_rng.range( 0, 360 );
    if ( kind == 0 )
    {
        // Smoke: thin and dark, left behind on the way.
        p.m_tex = T_SMOKE;
        p.m_add = false;
        p.m_vel = add( mul( vel, 0.25f ), { m_rng.range( -12, 12 ), m_rng.range( -26, -4 ) } );
        p.m_life = m_rng.range( 0.6f, 1.15f );
        p.m_size0 = size * 0.5f;
        p.m_size1 = size * m_rng.range( 1.8f, 2.8f );
        p.m_c0 = { 56, 50, 47, 120 };
        p.m_c1 = { 26, 26, 30, 0 };
        p.m_spin = m_rng.range( -40, 40 );
        p.m_boost = 1.0f;
    }
    else if ( kind == 1 )
    {
        p.m_tex = T_SMOKE;
        p.m_vel = add( mul( vel, 0.7f ), { m_rng.range( -10, 10 ), m_rng.range( -34, -8 ) } );
        p.m_life = m_rng.range( 0.18f, 0.34f );
        p.m_size0 = size * m_rng.range( 0.7f, 1.1f );
        p.m_size1 = size * 0.3f;
        // Deep red and dim: a flame on a hull must never pass for a bullet.
        p.m_c0 = { 255, 96, 26, 130 };
        p.m_c1 = { 150, 22, 6, 0 };
        p.m_spin = m_rng.range( -160, 160 );
        p.m_boost = 0.85f;
    }
    else
    {
        p.m_tex = T_STREAK;
        p.m_vel = add( mul( vel, 0.5f ), mul( dirOf( m_rng.range( 0, 360 ) ), m_rng.range( 60, 190 ) ) );
        p.m_life = m_rng.range( 0.12f, 0.3f );
        p.m_size0 = m_rng.range( 2.2f, 3.6f );
        p.m_size1 = 0.8f;
        p.m_c0 = { 255, 226, 170, 255 };
        p.m_c1 = { 255, 110, 30, 0 };
        p.m_drag = 3.0f;
        p.m_stretch = 2.4f;
        p.m_boost = 2.4f;
    }
    m_parts.push_back( p );
}

void Renderer::smoulder( const World &w, float dt )
{
    // Only so many bits a frame, and none when the field is full of them already; who smokes first changes in turn.
    const size_t full = m_quality == 0 ? 1200 : m_quality == 1 ? 2200 : 3600;
    int          left = m_parts.size() > full ? 0 : m_quality == 0 ? 3 : m_quality == 1 ? 6 : 10;
    const float  much = m_quality == 0 ? 0.45f : m_quality == 1 ? 0.75f : 1.0f;
    auto         due = [&]( float rate ) { return left > 0 && m_rng.chance( rate * much * dt ) ? ( --left, true ) : false; };
    m_hurtNow.clear();
    const size_t n = w.m_enemies.size();
    for ( const Enemy &e : w.m_enemies )
        if ( !e.m_dead && !e.m_gone && !e.m_def->m_invulnerable && e.m_hpMax > 0 && e.m_hp < e.m_hpMax )
            if ( int step = harmStep( e.m_hp / e.m_hpMax ) ) m_hurtNow.push_back( { e.m_id, step } );
    m_burnTurn = n > 0 ? ( m_burnTurn + 7 ) % n : 0;
    // The large ones first: a boss burns however many houses do.
    for ( size_t k = 0; k < 2 * n; ++k )
    {
        const Enemy &e = w.m_enemies[( k + m_burnTurn ) % n];
        if ( ( e.m_def->m_kind == EnemyKindE::BOSS ) != ( k < n ) ) continue;
        if ( e.m_dead || e.m_gone || e.m_rise > 0 || e.m_def->m_invulnerable || e.m_hpMax <= 0 ) continue;
        int  step = harmStep( e.m_hp / e.m_hpMax );
        bool lost = !e.m_def->m_parts.empty();
        if ( step == 0 && !lost ) continue;
        const ModelMesh &mm = s_forge.get( *w.m_cat, e.m_def->m_model );
        const float      s = e.m_def->m_scale * ( e.m_ground ? GroundFactor : 1.0f );
        const float      yaw = ( 180.0f - e.m_face ) * Deg, c = std::cos( yaw ), sn = std::sin( yaw );
        auto             onField = [&]( float x, float z ) {
            return Vector2{ e.m_pos.x + ( c * x + sn * z ) * s, e.m_pos.y + ( -sn * x + c * z ) * s };
        };
        const float   reach = mm.m_radius * s;
        const Vector2 way = e.m_ground ? Vector2{ 0, 0 } : e.m_vel;   // what lies on the ground rides with it anyway
        if ( step > 0 )
        {
            // Another step worse: plates come off.
            auto before = std::lower_bound( m_hurtBefore.begin(), m_hurtBefore.end(), std::pair<int, int>( e.m_id, 0 ) );
            int  was = before != m_hurtBefore.end() && before->first == e.m_id ? before->second : 0;
            if ( step > was )
            {
                int bits = std::clamp( (int)( reach * 0.09f ), 1, 7 );
                for ( int i = 0; i < bits * 2 && m_parts.size() < full; ++i )
                {
                    const Vector3 &q = mm.m_spots[(size_t)m_rng.below( (int)mm.m_spots.size() )];
                    burn( onField( q.x, q.z ), way, 6.0f, e.m_ground, 2 );
                }
                for ( int i = 0; i < bits && !e.m_ground && m_debris.size() < 160; ++i )
                {
                    const Vector3 &q = mm.m_spots[(size_t)m_rng.below( (int)mm.m_spots.size() )];
                    Vector2        at = onField( q.x, q.z ), v = mul( dirOf( m_rng.range( 0, 360 ) ), m_rng.range( 30, 110 ) );
                    Debris         d;
                    d.m_pos = { at.x, 4, at.y };
                    d.m_vel = { v.x + way.x * 0.5f, m_rng.range( -160, 60 ), v.y + way.y * 0.5f };
                    d.m_axis = Vector3Normalize( { m_rng.range( -1, 1 ), m_rng.range( -1, 1 ), m_rng.range( -1, 1 ) } );
                    d.m_spin = m_rng.range( 200, 600 );
                    d.m_life = m_rng.range( 0.5f, 1.0f );
                    d.m_size = clampf( reach * 0.05f, 1.4f, 4.0f ) * m_rng.range( 0.7f, 1.3f );
                    m_debris.push_back( d );
                }
            }
            Harm  h = harmOf( e, mm );
            float puff = clampf( reach * 0.26f, 5.0f, 24.0f );
            // What only stands there smokes, but not as much as what fights.
            const float rate = e.m_def->m_scenery ? 0.35f : 1.0f;
            if ( h.m_woundN == 0 )
            {
                // Lightly hurt: a spark now and then.
                const Vector3 &q = mm.m_spots[(size_t)e.m_id % mm.m_spots.size()];
                if ( due( 2.5f ) ) burn( onField( q.x, q.z ), way, puff, e.m_ground, 2 );
            }
            for ( int i = 0; i < h.m_woundN; ++i )
            {
                Vector2 at = onField( h.m_wounds[i].x, h.m_wounds[i].y );
                if ( due( rate * ( step == 3 ? 13.0f : 8.0f ) ) ) burn( at, way, puff, e.m_ground, 0 );
                if ( step >= 2 && due( rate * ( step == 3 ? 20.0f : 7.0f ) ) )
                    burn( add( at, { m_rng.range( -puff, puff ) * 0.35f, m_rng.range( -puff, puff ) * 0.35f } ), way, puff * 0.9f, e.m_ground, 1 );
                if ( due( 1.6f ) ) burn( at, way, puff, e.m_ground, 2 );
            }
        }
        if ( lost )
            // The stumps of what was shot off smoke, too.
            for ( const PartRef &pr : e.m_def->m_parts )
            {
                const EnemyDef *pd = w.m_cat->enemy( pr.m_enemy );
                bool            there = !pd;
                size_t          own = (size_t)( &e - w.m_enemies.data() );
                for ( const Enemy &o : w.m_enemies )
                    there = there || ( o.m_parent == (int)own && !o.m_dead && !o.m_gone && o.m_def == pd && o.m_off.x == pr.m_x && o.m_off.y == pr.m_z );
                if ( there ) continue;
                // The part's frame has its nose forwards, the model's along -z.
                Vector2 at = onField( pr.m_x, -pr.m_z );
                if ( due( 5.0f ) ) burn( at, way, 9.0f, e.m_ground, 0 );
                if ( due( 6.0f ) ) burn( at, way, 6.0f, e.m_ground, 1 );
            }
    }
    std::swap( m_hurtBefore, m_hurtNow );
    // The pilots' own: sparks first, then a thin trail.
    for ( const Player &p : w.m_players )
    {
        if ( !p.m_active || !p.m_alive || !p.m_ship || p.m_armorMax <= 0 ) continue;
        int              step = harmStep( p.m_armor / p.m_armorMax );
        const ModelMesh &mm = s_forge.get( *w.m_cat, p.m_ship->m_model );
        const Vector3   &q = mm.m_spots.front();
        Vector2          at = { p.m_pos.x + q.x, p.m_pos.y + q.z };
        if ( step >= 1 && due( step == 3 ? 5.0f : 2.0f ) ) burn( at, { 0, 60 }, 5.0f, false, 2 );
        if ( step >= 2 && due( step == 3 ? 12.0f : 6.0f ) ) burn( at, { 0, 260 }, 5.0f, false, 0 );
        if ( step == 3 && due( 9.0f ) ) burn( at, { 0, 90 }, 4.0f, false, 1 );
    }
}

void Renderer::drawShadows( const World &w, const Catalog &cat )
{
    const Look &L = m_terrain.look();
    if ( L.m_space ) return;
    // The rectangle on the ground's plane that the field's shadows can fall into (the sun pushes them aside).
    Vector3 sd = L.m_sunDir;
    float   planeY = -GroundDepth;
    float   t = planeY / std::min( -0.2f, sd.y );
    Vector2 off = { sd.x * t, sd.z * t };
    float   x0 = std::min( -100.0f, -100.0f + off.x ), x1 = std::max( FieldW + 100.0f, FieldW + 100.0f + off.x );
    float   z0 = std::min( -100.0f, -100.0f + off.y ), z1 = std::max( FieldH + 100.0f, FieldH + 100.0f + off.y );
    m_shadowRect = { x0, z0, x1 - x0, z1 - z0 };
    BeginTextureMode( m_shadow );
    ClearBackground( BLACK );
    rlDisableDepthTest();
    rlDisableBackfaceCulling();
    Shader &s = g.m_shadow;
    SetShaderValue( s, g.m_locShSun, &sd, SHADER_UNIFORM_VEC3 );
    SetShaderValue( s, g.m_locShPlane, &planeY, SHADER_UNIFORM_FLOAT );
    SetShaderValue( s, g.m_locShRect, &m_shadowRect, SHADER_UNIFORM_VEC4 );
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || e.m_ground || e.m_rise > 0 || foeDress( e ).m_hide || e.m_fs.m_sunk > 0.5f ) continue;
        const ModelMesh &mm = s_forge.get( cat, e.m_def->m_model );
        Matrix           at = modelMatrix( { e.m_pos.x, 0, e.m_pos.y }, e.m_face, e.m_bank, e.m_def->m_scale, 0 );
        drawMeshes( mm, at, e.m_face, e.m_head, g.m_shadowMat );
    }
    for ( const Player &p : w.m_players )
    {
        if ( !p.m_active || !p.m_alive || !p.m_ship ) continue;
        const ModelMesh &mm = dressed( p, cat );
        drawMeshes( mm, modelMatrix( { p.m_pos.x, 10, p.m_pos.y }, 180.0f, p.m_bank, 1.0f, 0 ), 180.0f, 180.0f,
                    g.m_shadowMat );
        for ( const Sidekick &k : p.m_side )
        {
            if ( !k.m_def ) continue;
            Matrix at = modelMatrix( { k.m_pos.x, 8, k.m_pos.y }, 180.0f, p.m_bank * 0.5f, 1.0f, 0 );
            drawMeshes( s_forge.get( cat, k.m_def->m_model ), at, 180.0f, 180.0f, g.m_shadowMat );
        }
    }
    // The capital ships' lie on the ground alone (red); what flies falls on them too (green).
    rlColorMask( true, false, false, false );
    m_fleet.drawShadows( w, s_forge, g.m_shadowMat );
    rlColorMask( true, true, true, true );
    EndTextureMode();
    rlEnableDepthTest();
}

void Renderer::drawMarks( const World &w, const Catalog &cat )
{
    const Look &L = m_terrain.look();
    if ( L.m_space ) return;
    float hw = m_halfH * m_w / (float)std::max( 1, m_h ) / GroundFactor + 30.0f, hh = m_halfH / GroundFactor + 30.0f;
    m_marksRect = { m_center.x - hw, m_center.y - hh, 2.0f * hw, 2.0f * hh };
    auto onGround = [&]( Vector2 f ) {
        return Vector2{ FieldW * 0.5f + ( f.x - FieldW * 0.5f ) / GroundFactor, FieldH * 0.5f + ( f.y - FieldH * 0.5f ) / GroundFactor };
    };
    // One flat piece: its middle and half sizes on the field, turned.
    auto piece = [&]( Vector2 f, float hx, float hy, float turn, Color c ) {
        Vector2 m = onGround( f );
        float   cs = std::cos( turn * Deg ), sn = std::sin( turn * Deg );
        hx /= GroundFactor;
        hy /= GroundFactor;
        Vector2 ax = { cs * hx, sn * hx }, ay = { -sn * hy, cs * hy };
        rlColor4ub( c.r, c.g, c.b, c.a );
        rlTexCoord2f( 0, 0 );
        rlVertex3f( m.x - ax.x - ay.x, 0, m.y - ax.y - ay.y );
        rlTexCoord2f( 0, 1 );
        rlVertex3f( m.x - ax.x + ay.x, 0, m.y - ax.y + ay.y );
        rlTexCoord2f( 1, 1 );
        rlVertex3f( m.x + ax.x + ay.x, 0, m.y + ax.y + ay.y );
        rlTexCoord2f( 1, 0 );
        rlVertex3f( m.x + ax.x - ay.x, 0, m.y + ax.y - ay.y );
    };
    BeginTextureMode( m_marks );
    ClearBackground( BLANK );
    rlDisableDepthTest();
    rlDisableBackfaceCulling();
    SetShaderValue( g.m_mark, g.m_locMarkRect, &m_marksRect, SHADER_UNIFORM_VEC4 );
    BeginShaderMode( g.m_mark );
    // Roads and yards: the stronger wins where they meet.
    rlSetBlendFactors( RL_ONE, RL_ONE, RL_MAX );
    BeginBlendMode( BLEND_CUSTOM );
    for ( int pass = 0; pass < 2; ++pass )
    {
        rlSetTexture( pass == 0 ? rlGetTextureIdDefault() : g.m_tex[T_SOFT].id );
        rlBegin( RL_QUADS );
        for ( const GroundPlan &p : w.m_plans )
        {
            if ( ( p.m_kind == PlanE::ROUND ) != ( pass == 1 ) ) continue;
            if ( pass == 1 ) piece( p.m_at, p.m_half.x * 1.3f, p.m_half.y * 1.3f, p.m_turn, { 0, 0, 0, 255 } );
            else if ( p.m_kind == PlanE::PAD ) piece( p.m_at, p.m_half.x, p.m_half.y, p.m_turn, { 0, 0, 0, 255 } );
            else
            {
                piece( p.m_at, p.m_half.x, p.m_half.y, p.m_turn, { 0, 0, 0, 115 } );
                Vector2 d = { std::cos( p.m_turn * Deg ), std::sin( p.m_turn * Deg ) };   // along the road
                if ( p.m_half.y > 9.0f )
                    for ( float t = -p.m_half.x + 9.0f; t < p.m_half.x; t += 24.0f )
                        piece( add( p.m_at, mul( d, t ) ), 5.0f, 0.9f, p.m_turn, { 0, 0, 0, 154 } );
            }
        }
        rlEnd();
        rlDrawRenderBatchActive();
    }
    EndBlendMode();
    // Burned places, and a soft darkness round the foot of everything that stands.
    rlSetBlendFactors( RL_ONE, RL_ONE, RL_FUNC_ADD );
    BeginBlendMode( BLEND_CUSTOM );
    rlSetTexture( g.m_tex[T_SMOKE].id );
    rlBegin( RL_QUADS );
    for ( const Scorch &c : m_scorch )
    {
        float hot = clampf( 1.0f - c.m_age / 2.6f, 0.0f, 1.0f );
        piece( c.m_pos, c.m_r * 1.35f, c.m_r * 1.35f, c.m_rot, { 0, 235, 0, 0 } );
        if ( hot > 0 ) piece( c.m_pos, c.m_r * 0.7f, c.m_r * 0.7f, c.m_rot + 40.0f, { 0, 40, (unsigned char)( 200 * hot * hot ), 0 } );
    }
    // What came down here burned the ground wide around it (a landmark's "act scorch").
    for ( const Enemy &e : w.m_enemies )
        if ( e.m_ground && !e.m_gone && !e.m_def->m_acts.empty() )
            for ( const Line &l : e.m_def->m_acts )
                if ( l.arg( 0 ) == "scorch" )
                    for ( int i = 0; i < 2; ++i )
                    {
                        float r = l.num( "len", 150.0f ) * e.m_def->m_scale * GroundFactor * ( i ? 0.8f : 1.3f );
                        piece( e.m_pos, r, r, 70.0f * i, { 0, (unsigned char)clampf( l.num( "alpha", 0.6f ) * 255.0f, 0, 255 ), 0, 0 } );
                    }
    rlEnd();
    rlDrawRenderBatchActive();
    rlSetTexture( g.m_tex[T_SOFT].id );
    rlBegin( RL_QUADS );
    for ( const Enemy &e : w.m_enemies )
        if ( e.m_ground && !e.m_dead && !e.m_gone )
        {
            float r = e.m_def->m_radius * e.m_def->m_scale * GroundFactor * 1.7f;
            piece( e.m_pos, r, r, 0, { 150, 0, 0, 0 } );
        }
    rlEnd();
    rlDrawRenderBatchActive();
    EndBlendMode();
    EndShaderMode();
    rlSetTexture( 0 );
    // The shadows, each cast along the sun onto the ground at its own foot; they darken only the red channel.
    rlColorMask( true, false, false, false );
    Vector3 sd = L.m_sunDir;
    sd.y = std::min( sd.y, -0.45f );   // a low sun would throw them across half the field
    SetShaderValue( g.m_shadow, g.m_locShSun, &sd, SHADER_UNIFORM_VEC3 );
    SetShaderValue( g.m_shadow, g.m_locShRect, &m_marksRect, SHADER_UNIFORM_VEC4 );
    for ( const Enemy &e : w.m_enemies )
    {
        const FoeDress dress = foeDress( e );
        float           over = std::max( 0.0f, e.m_def->m_radius * e.m_def->m_scale - 40.0f );   // a landmark reaches further
        if ( e.m_dead || e.m_gone || !e.m_ground || e.m_pos.y < -140.0f - over || e.m_pos.y > FieldH + 100.0f + over || dress.m_down > 0.3f ) continue;
        Vector3 at = groundPoint( e.m_pos, m_scroll );
        SetShaderValue( g.m_shadow, g.m_locShPlane, &at.y, SHADER_UNIFORM_FLOAT );
        drawMeshes( s_forge.get( cat, dress.m_def->m_model ), modelMatrix( at, e.m_face, 0, dress.m_scale, 0 ), e.m_face, e.m_head, g.m_shadowMat );
    }
    rlColorMask( true, true, true, true );
    EndTextureMode();
    rlEnableDepthTest();
}

void Renderer::sprite( int tex, Vector2 field, float size, Color c, float rot, float stretch, Vector2 dir )
{
    Vector2   p = toPixels( field );
    float     s = size * m_scale;
    float     w = s * ( 1.0f + stretch ), h = s;
    float     a = stretch > 0 ? std::atan2( dir.y, dir.x ) / Deg : rot;
    Texture2D t = g.m_tex[tex];
    DrawTexturePro( t, { 0, 0, (float)t.width, (float)t.height }, { p.x, p.y, w, h }, { w * 0.5f, h * 0.5f }, a, c );
}

void Renderer::beam( Vector2 a, Vector2 b, float width, Color c )
{
    Vector2 d = sub( b, a );
    float   l = len( d );
    if ( l < 1 ) return;
    Vector2   pa = toPixels( a );
    float     w = l * m_scale, h = width * m_scale;
    Texture2D t = g.m_tex[T_STREAK];
    // The streak sprite is soft at both ends; a beam wants its middle: draw its centre stretched.
    DrawTexturePro( t, { t.width * 0.25f, 0, t.width * 0.5f, (float)t.height }, { pa.x, pa.y, w, h }, { 0, h * 0.5f },
                    std::atan2( d.y, d.x ) / Deg, c );
}

void Renderer::drawSprites( const World &w, const Catalog &cat )
{
    (void)cat;
    drawFire();
    BeginShaderMode( g.m_glow );
    auto boost = [&]( float b ) { SetShaderValue( g.m_glow, g.m_locBoost, &b, SHADER_UNIFORM_FLOAT ); };
    // Smoke first, blended.
    BeginBlendMode( BLEND_ALPHA_PREMULTIPLY );
    boost( 1.0f );
    for ( const Particle &p : m_parts )
    {
        if ( p.m_add || p.m_fire || p.m_age < 0 ) continue;
        float t = p.m_age / p.m_life;
        sprite( p.m_tex, p.m_pos, lerpf( p.m_size0, p.m_size1, t ), mixColor( p.m_c0, p.m_c1, t ), p.m_rot );
    }
    // A dark halo under every enemy bullet and laser: added light alone vanishes on a bright ground (the corona,
    // snow, sand); with the ground darkened round it the glow reads on every theme.
    for ( const Bullet &b : w.m_bullets )
    {
        if ( b.m_player ) continue;
        Vector2 dir = len( b.m_vel ) > 1 ? norm( b.m_vel ) : Vector2{ 0, -1 };
        bool    longShot = b.m_sprite == 1 || b.m_sprite == 10 || b.m_sprite == 18 || b.m_sprite == 9;
        // The aid "strong bullets": a wider, darker halo.
        bool strong = m_bulletStyle > 0;
        sprite( T_SOFT, b.m_pos, b.m_radius * ( strong ? 6.6f : 5.2f ), { 0, 0, 0, (unsigned char)( strong ? 235 : 165 ) }, 0,
                longShot ? 1.6f : 0.0f, dir );
    }
    // The enemies' traits: sights, marks, fields (FoeFx.cpp).
    FoeBrush fb;
    fb.m_soft = T_SOFT, fb.m_core = T_CORE, fb.m_ring = T_RING, fb.m_streak = T_STREAK, fb.m_spark = T_SPARK, fb.m_smoke = T_SMOKE;
    fb.m_shard = T_SHARD, fb.m_hex = T_HEX, fb.m_coin = T_COIN, fb.m_bracket = T_BRACKET;
    fb.m_boost = boost;
    fb.m_sprite = [&]( int tex, Vector2 at, float size, Color c, float rot, float stretch, Vector2 dir ) { sprite( tex, at, size, c, rot, stretch, dir ); };
    fb.m_beam = [&]( Vector2 a, Vector2 b, float width, Color c ) { beam( a, b, width, c ); };
    foeFxUnder( w, m_time, fb );
    for ( const Laser &l : w.m_lasers )
        if ( !l.m_dead && l.m_t >= l.m_warn )
        {
            Vector2 d = dirOf( l.m_dir );
            beam( l.m_from, add( l.m_from, mul( d, 1600.0f ) ), l.m_width * 3.4f, { 0, 0, 0, 120 } );
        }
    // The pickups: solid things with a dark edge and a shadow, never light like a shot. Money is a spinning coin,
    // log crystals are data chips, plans sheets, keys keys and equipment a hexagonal token with its sign; all but
    // money sit in four corner brackets.
    for ( const Pickup &pk : w.m_pickups )
    {
        Color c = { 255, 200, 70, 255 };
        int   tex = T_TOKEN, sign = -1;
        float size = 30.0f;
        switch ( pk.m_kind )
        {
        case PickE::CREDITS: tex = T_COIN; size = pk.m_value >= 400 ? 32.0f : 26.0f; break;
        case PickE::POWER: c = { 255, 90, 220, 255 }; sign = T_G_BOLT; break;
        case PickE::SHIELD: c = { 80, 170, 255, 255 }; sign = T_G_RING; break;
        case PickE::ARMOR: c = { 90, 255, 130, 255 }; sign = T_G_PLUS; break;
        case PickE::WEAPON: c = { 255, 140, 40, 255 }; sign = T_G_UP; break;
        case PickE::REAR: c = { 255, 180, 40, 255 }; sign = T_G_DOWN; break;
        case PickE::SIDE: c = { 120, 255, 255, 255 }; sign = T_G_SIDE; break;
        case PickE::LIFE: c = { 255, 80, 80, 255 }; sign = T_G_STAR; size = 34.0f; break;
        case PickE::SPECIAL: c = { 200, 160, 255, 255 }; sign = T_G_STAR; break;
        case PickE::CUBE: c = { 90, 235, 255, 255 }; tex = T_CHIP; size = 32.0f; break;
        case PickE::KEY: c = { 255, 225, 120, 255 }; tex = T_KEY; size = 36.0f; break;
        case PickE::PLAN: c = { 170, 210, 255, 255 }; tex = T_SHEET; size = 34.0f; break;
        }
        size *= std::min( 1.0f, 0.6f + pk.m_t * 2.7f );   // a short pop when it drops
        sprite( T_SOFT, add( pk.m_pos, { 3, 5 } ), size * 1.3f, { 0, 0, 0, 120 } );
        if ( tex == T_COIN )
        {
            // The coin turns: narrower and a little darker edge-on, but never a thin sliver.
            float f = std::fabs( std::cos( pk.m_t * 3.0f + pk.m_pos.x * 0.05f ) );
            sprite( T_COIN, pk.m_pos, size, mixColor( c, BLACK, 0.25f * ( 1 - f ) ), 0, 0.4f + 0.6f * f - 1.0f );
            continue;
        }
        sprite( tex, pk.m_pos, size, c );
        if ( sign >= 0 ) sprite( sign, pk.m_pos, size * 0.62f, { (unsigned char)( c.r * 0.25f ), (unsigned char)( c.g * 0.25f ), (unsigned char)( c.b * 0.25f ), 240 } );
        float k = 1.5f + 0.08f * std::sin( m_time * 6.0f + pk.m_pos.x );
        sprite( T_BRACKET, pk.m_pos, size * k, mixColor( c, WHITE, 0.55f ) );
    }
    rlDrawRenderBatchActive();
    EndBlendMode();
    BeginBlendMode( BLEND_ADD_COLORS );
    // Engine glows of the enemies (cheaper than particles): a hot dot and a short flame.
    boost( 2.4f );
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || e.m_ground || e.m_rise > 0 || e.m_fs.m_sunk > 0.3f || e.m_fs.m_asleep ) continue;
        const ModelMesh &mm = s_forge.get( *w.m_cat, e.m_def->m_model );
        if ( mm.m_engines.empty() ) continue;
        float   yaw = ( 180.0f - e.m_face ) * Deg, c = std::cos( yaw ), s = std::sin( yaw );
        Vector2 back = dirOf( e.m_face + 180.0f );
        for ( size_t i = 0; i < mm.m_engines.size(); ++i )
        {
            Vector3 n = Vector3Scale( mm.m_engines[i], e.m_def->m_scale );
            Vector2 at = { e.m_pos.x + c * n.x + s * n.z, e.m_pos.y - s * n.x + c * n.z };
            float   flick = 0.85f + 0.15f * std::sin( m_time * 40.0f + i + e.m_id );
            sprite( T_SOFT, at, 10.0f * flick * e.m_def->m_scale, mm.m_engineColors[i] );
            sprite( T_STREAK, add( at, mul( back, 7.0f * e.m_def->m_scale ) ), 9.0f * e.m_def->m_scale, mm.m_engineColors[i], 0, 1.2f, back );
        }
    }
    // Particles (added light).
    for ( const Particle &p : m_parts )
    {
        if ( !p.m_add || p.m_fire || p.m_age < 0 ) continue;
        float t = p.m_age / p.m_life;
        boost( p.m_boost );
        Vector2 dir = len( p.m_vel ) > 1 ? norm( p.m_vel ) : Vector2{ 0, 1 };
        sprite( p.m_tex, p.m_pos, lerpf( p.m_size0, p.m_size1, t ), mixColor( p.m_c0, p.m_c1, t ), p.m_rot, p.m_stretch, dir );
    }
    // The pilots' beams and the enemies' lasers.
    // Each beam from its own muzzle (front guns, rear guns, sidekicks).
    for ( const Player &p : w.m_players )
        if ( p.m_active && p.m_alive )
            for ( const BeamShot &b : p.m_beams )
            {
                boost( 3.0f );
                Vector2 from = { b.m_from.x, b.m_from.y - 4 };
                float   wob = 1.0f + 0.15f * std::sin( m_time * 50.0f + from.x );
                beam( from, { from.x, -40 }, b.m_width * 2.2f * wob, b.m_color );
                boost( 5.0f );
                beam( from, { from.x, -40 }, b.m_width * 0.7f, WHITE );
                sprite( T_SOFT, from, b.m_width * 3.0f, b.m_color );
            }
    for ( const Laser &l : w.m_lasers )
    {
        if ( l.m_dead ) continue;
        Vector2 d = dirOf( l.m_dir );
        Vector2 end = add( l.m_from, mul( d, 1600.0f ) );
        if ( l.m_t < l.m_warn )
        {
            // The warning: a thin flickering line.
            boost( 1.6f );
            float k = 0.4f + 0.6f * ( 0.5f + 0.5f * std::sin( m_time * 40.0f ) );
            beam( l.m_from, end, 3.0f, { l.m_color.r, l.m_color.g, l.m_color.b, (unsigned char)( 200 * k ) } );
        }
        else
        {
            boost( 3.0f );
            float grow = std::min( 1.0f, ( l.m_t - l.m_warn ) * 10.0f ) * std::min( 1.0f, ( l.m_warn + l.m_dur - l.m_t ) * 6.0f );
            beam( l.m_from, end, l.m_width * 2.0f * grow, l.m_color );
            boost( 5.0f );
            beam( l.m_from, end, l.m_width * 0.6f * grow, WHITE );
            sprite( T_SOFT, l.m_from, l.m_width * 3.0f, l.m_color );
        }
    }
    // Tethers (a hot beam with a white core) and the menders' lines (thin, flickering).
    foeFx( w, m_time, fb );
    for ( const Bond &bd : w.m_bonds )
    {
        if ( bd.m_age >= 0.0f || bd.m_cable ) continue;   // (drawn by foeFx)
        if ( bd.m_tether )
        {
            float wob = 1.0f + 0.2f * std::sin( m_time * 30.0f + bd.m_a.x );
            boost( 3.0f );
            beam( bd.m_a, bd.m_b, 10.0f * wob, bd.m_color );
            boost( 5.0f );
            beam( bd.m_a, bd.m_b, 2.5f, WHITE );
        }
        else
        {
            boost( 2.0f );
            float k = 0.5f + 0.5f * std::sin( m_time * 18.0f + bd.m_b.y );
            beam( bd.m_a, bd.m_b, 3.0f, { bd.m_color.r, bd.m_color.g, bd.m_color.b, (unsigned char)( 120 + 120 * k ) } );
            sprite( T_SOFT, bd.m_b, 14.0f, { bd.m_color.r, bd.m_color.g, bd.m_color.b, (unsigned char)( 90 * k ) } );
        }
    }
    // Guards' shields, magnets' pull and phasers' ghosts.
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || e.m_rise > 0 ) continue;
        const EnemyDef &d = *e.m_def;
        float r = d.m_radius * d.m_scale * ( e.m_ground ? GroundFactor : 1.0f );
        if ( d.m_guard > 0 )
        {
            boost( 2.0f );
            int n = std::max( 3, (int)( d.m_guard / 14.0f ) );
            for ( int k = 0; k < n; ++k )
            {
                float a = e.m_face - d.m_guard * 0.5f + d.m_guard * k / ( n - 1 );
                sprite( T_SOFT, add( e.m_pos, mul( dirOf( a ), r * 1.25f ) ), r * 0.7f, { 120, 220, 255, 110 } );
            }
        }
        if ( d.m_pull > 0 && !w.phased( e ) )
        {
            boost( 1.5f );
            for ( int k = 0; k < 3; ++k )
            {
                float u = std::fmod( m_time * 0.6f + k / 3.0f, 1.0f );
                float size = d.m_pullRange * 2.0f * ( 1.0f - u );
                sprite( T_RING, e.m_pos, size, { 255, 80, 220, (unsigned char)( 70 * u ) } );
            }
        }
        if ( w.phased( e ) )
        {
            boost( 1.5f );
            sprite( T_RING, e.m_pos, r * 2.6f, { 180, 160, 255, 90 } );
        }
    }
    // A glint now and then on every pickup (the body itself was drawn solid above).
    boost( 2.2f );
    for ( const Pickup &pk : w.m_pickups )
    {
        float ph = std::fmod( m_time * 0.7f + pk.m_pos.x * 0.013f + pk.m_pos.y * 0.007f, 1.0f );
        if ( ph > 0.14f ) continue;
        float k = std::sin( ph / 0.14f * Pi );
        sprite( T_SPARK, add( pk.m_pos, { -5, -5 } ), 26.0f * k, { 255, 255, 255, (unsigned char)( 255 * k ) } );
    }
    // Bullets.
    for ( const Bullet &b : w.m_bullets )
    {
        Vector2 dir = len( b.m_vel ) > 1 ? norm( b.m_vel ) : Vector2{ 0, -1 };
        float   r = b.m_radius;
        Color   c = b.m_color;
        // Colour-blind aids: every enemy bullet in one colour that stands apart from the pilots' blue shots.
        if ( !b.m_player && m_bulletStyle == 2 ) c = { 255, 196, 40, 255 };
        else if ( !b.m_player && m_bulletStyle == 3 ) c = { 255, 50, 120, 255 };
        if ( b.m_player && b.m_span > 0 )
        {
            // A tether shot: two bright ends and the burning line between them.
            Vector2 side = { -dir.y, dir.x };
            Vector2 ea = add( b.m_pos, mul( side, b.m_span ) ), eb = sub( b.m_pos, mul( side, b.m_span ) );
            boost( 2.2f );
            beam( ea, eb, r * 1.6f, c );
            boost( 2.8f );
            beam( ea, eb, r * 0.5f, WHITE );
            sprite( T_SOFT, ea, r * 3.4f, c );
            sprite( T_SOFT, eb, r * 3.4f, c );
            sprite( T_CORE, ea, r * 1.6f, WHITE );
            sprite( T_CORE, eb, r * 1.6f, WHITE );
            continue;
        }
        if ( b.m_player && b.m_absorb > 0 )
        {
            // A well: a slow ring shows how far it drinks.
            boost( 1.6f );
            sprite( T_RING, b.m_pos, b.m_absorb * 2.1f, { c.r, c.g, c.b, 150 }, m_time * -120.0f );
            sprite( T_SOFT, b.m_pos, r * 4.0f, c );
            boost( 2.4f );
            sprite( T_RING, b.m_pos, r * 2.2f, WHITE, m_time * 300.0f );
            continue;
        }
        if ( b.m_player && b.m_ripen > 0 )
        {
            // A seed swells and brightens until it bursts.
            float k = clampf( b.m_age / b.m_ripen, 0.0f, 1.0f );
            boost( 1.8f + 1.2f * k );
            sprite( T_SOFT, b.m_pos, r * ( 3.2f + 2.0f * k ), c );
            sprite( T_HEX, b.m_pos, r * ( 2.0f + 1.2f * k ), mixColor( c, WHITE, k ), m_time * 200.0f );
            continue;
        }
        if ( b.m_player && b.m_return )
        {
            // A boomerang: a spinning cross of blades.
            boost( 2.2f );
            sprite( T_SOFT, b.m_pos, r * 3.4f, c );
            sprite( T_SHARD, b.m_pos, r * 2.6f, WHITE, m_time * 900.0f );
            sprite( T_SHARD, b.m_pos, r * 2.6f, c, m_time * 900.0f + 90.0f );
            continue;
        }
        switch ( b.m_sprite )
        {
        case 0:   // orb: its shape by its colour, for each people of the enemies fires its own (hot metal, tiles, lenses, spores)
        case 7:
        {
            Vector3 h = ColorToHSV( c );
            int     tex = h.y < 0.22f || ( h.x >= 165 && h.x < 262 ) ? T_LENS : h.x >= 262 && h.x < 346 ? T_TESSERA : h.x >= 72 && h.x < 165 ? T_SPORE : T_SLUG;
            float   turn = tex == T_LENS ? angleOf( dir ) + 90.0f + 30.0f * std::sin( m_time * 6.0f ) : m_time * ( tex == T_SPORE ? 70.0f : 210.0f ) + b.m_age * 60.0f;
            float   beat = tex == T_SPORE ? 1.0f + 0.12f * std::sin( m_time * 11.0f + b.m_age * 3.0f ) : 1.0f;
            boost( 0.5f );
            sprite( T_SOFT, b.m_pos, r * 4.8f, c );
            boost( 0.9f );
            if ( tex == T_SLUG ) sprite( T_STREAK, sub( b.m_pos, mul( dir, r * 1.3f ) ), r * 1.7f, { c.r, c.g, c.b, 170 }, 0, 1.6f, dir );
            boost( 1.25f );
            sprite( tex, b.m_pos, r * 3.2f * beat, c, turn );
            boost( 1.0f );
            sprite( T_CORE, b.m_pos, r * 1.0f, mixColor( c, WHITE, 0.7f ) );
            break;
        }
        case 1:   // needle
            boost( 2.0f );
            sprite( T_STREAK, b.m_pos, r * 3.0f, c, 0, 2.5f, dir );
            boost( 2.4f );
            sprite( T_STREAK, b.m_pos, r * 1.4f, WHITE, 0, 3.0f, dir );
            break;
        case 2:   // big
            boost( 0.55f );
            sprite( T_SOFT, b.m_pos, r * 4.4f, c );
            boost( 1.1f );
            sprite( T_CORE, b.m_pos, r * 1.1f, mixColor( c, WHITE, 0.5f ) );
            boost( 1.3f );
            sprite( T_SLUG, b.m_pos, r * 2.9f, c, m_time * -160.0f );
            break;
        case 3:   // ring
            boost( 2.2f );
            sprite( T_RING, b.m_pos, r * 2.8f, c );
            sprite( T_CORE, b.m_pos, r * 1.0f, WHITE );
            break;
        case 4:   // missile
            boost( 2.0f );
            sprite( T_STREAK, b.m_pos, r * 2.2f, WHITE, 0, 1.5f, dir );
            boost( 2.8f );
            sprite( T_SOFT, sub( b.m_pos, mul( dir, r * 2.0f ) ), r * 3.0f, c );
            break;
        case 5:   // mine
        {
            float blink = std::fmod( b.m_age * 4.0f, 1.0f ) < 0.5f ? 1.0f : 0.4f;
            boost( 2.0f * blink );
            sprite( T_CORE, b.m_pos, r * 2.0f, c );
            sprite( T_RING, b.m_pos, r * 3.2f, c, m_time * 90.0f );
            break;
        }
        case 6:   // shard
            boost( 2.2f );
            sprite( T_SOFT, b.m_pos, r * 3.2f, c );
            sprite( T_SHARD, b.m_pos, r * 2.4f, WHITE, angleOf( dir ) );
            break;
        case 10:   // laser
        case 18:   // rail
            boost( 2.6f );
            sprite( T_STREAK, b.m_pos, r * 2.4f, c, 0, b.m_sprite == 18 ? 9.0f : 6.0f, dir );
            boost( 3.0f );
            sprite( T_STREAK, b.m_pos, r * 1.0f, WHITE, 0, b.m_sprite == 18 ? 20.0f : 12.0f, dir );
            break;
        case 11:   // plasma
        case 17:   // bomb
        case 21:   // orbit
            boost( 2.0f );
            sprite( T_SOFT, b.m_pos, r * 4.4f, c );
            boost( 2.8f );
            sprite( T_CORE, b.m_pos, r * 2.0f, mixColor( c, WHITE, 0.7f ) );
            break;
        case 12:   // rocket
            boost( 2.0f );
            sprite( T_STREAK, b.m_pos, r * 2.0f, { 230, 230, 240, 255 }, 0, 1.4f, dir );
            boost( 3.2f );
            sprite( T_SOFT, sub( b.m_pos, mul( dir, r * 2.5f ) ), r * 3.0f, c );
            break;
        case 13:   // flame
        {
            float t = b.m_age / b.m_life;
            boost( 2.2f * ( 1 - t ) );
            sprite( T_SMOKE, b.m_pos, r * ( 3.0f + 6.0f * t ), mixColor( { 255, 240, 180, 255 }, c, t ), b.m_age * 300.0f );
            break;
        }
        case 14:   // spark
        case 15:   // star
            boost( 2.6f );
            sprite( T_SPARK, b.m_pos, r * 4.0f, c, m_time * 400.0f );
            break;
        case 16:   // ripple
            boost( 2.2f );
            sprite( T_RING, b.m_pos, r * ( 3.0f + b.m_age * 8.0f ), c );
            break;
        case 19:   // petal
            boost( 2.4f );
            sprite( T_SHARD, b.m_pos, r * 3.0f, c, angleOf( dir ) + 90.0f );
            break;
        default:   // pulse, bolt, needle_p
            boost( 2.4f );
            sprite( T_STREAK, b.m_pos, r * 2.6f, c, 0, b.m_sprite == 9 ? 3.5f : 2.0f, dir );
            boost( 3.0f );
            sprite( T_STREAK, b.m_pos, r * 1.1f, WHITE, 0, b.m_sprite == 9 ? 4.0f : 2.5f, dir );
            break;
        }
    }
    // The pilots' shields when they take a hit, their barrier, the hit circle.
    for ( const Player &p : w.m_players )
    {
        if ( !p.m_active || !p.m_alive ) continue;
        if ( p.m_barrier > 0 )
        {
            boost( 2.0f );
            sprite( T_HEX, p.m_pos, 70.0f, { 140, 220, 255, 200 }, m_time * 60.0f );
        }
        if ( m_showHitbox )
        {
            boost( 3.0f );
            float r = p.m_ship ? p.m_ship->m_radius : 9.0f;
            sprite( T_CORE, p.m_pos, r * 2.0f, { 255, 255, 255, 220 } );
        }
    }
    // The ghost: the best flight of the same seed, a pale ring where it flew at this moment.
    if ( m_ghostOn )
    {
        boost( 1.2f );
        sprite( T_SOFT, m_ghost, 64.0f, { 110, 190, 255, 60 } );
        sprite( T_RING, m_ghost, 44.0f + 4.0f * std::sin( m_time * 5.0f ), { 150, 215, 255, 150 } );
    }
    rlDrawRenderBatchActive();
    EndBlendMode();
    EndShaderMode();
}

void Renderer::draw( const World &w, const Catalog &cat )
{
    followGround( w, cat );
    const Look &L = m_terrain.look();
    m_cam.position = { m_center.x + m_shakeOff.x, CamHeight, m_center.y + m_shakeOff.y };
    m_cam.target = { m_center.x + m_shakeOff.x, 0, m_center.y + m_shakeOff.y };
    // What flies casts its shadow first, into a picture of its own that the ground reads.
    drawShadows( w, cat );
    drawMarks( w, cat );
    BeginTextureMode( m_hdr );
    ClearBackground( L.m_sky );
    rlSetClipPlanes( 10.0, 12000.0 );   // before BeginMode3D: it builds the projection
    BeginMode3D( m_cam );
    rlDisableBackfaceCulling();
    setLights( w );
    // The ground has its own shader; it is lit by the same lights and darkened under what flies.
    GroundFrame gf;
    gf.m_camPos = m_cam.position;
    gf.m_lightCount = m_lightN;
    gf.m_lightPos = m_lightPos;
    gf.m_lightCol = m_lightCol;
    gf.m_shadowTex = L.m_space ? 0 : m_shadow.texture.id;
    gf.m_shadowRect = m_shadowRect;
    gf.m_shadowY = -GroundDepth;
    gf.m_marksTex = L.m_space ? 0 : m_marks.texture.id;
    gf.m_marksRect = m_marksRect;
    m_terrain.setFrame( gf );
    m_terrain.draw( g.m_mat, m_scroll, m_time );
    float spec = 0.4f;
    SetShaderValue( g.m_lit, g.m_locSpec, &spec, SHADER_UNIFORM_FLOAT );
    float detail = m_quality == 0 ? 0.0f : 1.0f;
    SetShaderValue( g.m_lit, g.m_locDetail, &detail, SHADER_UNIFORM_FLOAT );
    // On the ground. The Forge's faces know their outside: what turns away from the camera need not be drawn.
    rlEnableBackfaceCulling();
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || !e.m_ground ) continue;
        const FoeDress dress = foeDress( e );
        if ( dress.m_hide ) continue;
        const ModelMesh &mm = s_forge.get( cat, dress.m_def->m_model );
        Vector3          at = groundPoint( e.m_pos, m_scroll );
        at.y -= dress.m_down * e.m_def->m_radius * 0.8f;
        // Houses belong to the landscape; what shoots keeps more of its light, so it is seen.
        bool    house = dress.m_def->m_scenery && dress.m_def->m_fire.empty();
        float   gl = L.m_space ? 1.0f : L.m_groundLight;
        // The landmark keeps a little more of the light than the houses round it.
        float   own = !house ? 1.0f : e.m_def->m_site.empty() ? 0.86f * m_terrain.dusk() : 0.98f * std::sqrt( m_terrain.dusk() );
        Vector4 stand = { at.y, lerpf( 1.0f, gl, !house ? 0.35f : e.m_def->m_site.empty() ? 0.8f : 0.68f ) * own, house ? 0.82f : 1.0f, 1.0f };
        SetShaderValue( g.m_lit, g.m_locStand, &stand, SHADER_UNIFORM_VEC4 );
        // The houses are many and far below: their finest detail only at the highest setting.
        float fine = m_quality == 2 || ( m_quality == 1 && !house ) ? 1.0f : 0.0f;
        SetShaderValue( g.m_lit, g.m_locDetail, &fine, SHADER_UNIFORM_FLOAT );
        m_harmNow = harmOf( e, mm );
        drawModel( mm, at, e.m_face, 0, dress.m_scale, e.m_flash, e.m_head, WHITE );
        if ( !e.m_def->m_parts.empty() ) drawStumps( w, cat, (size_t)( &e - w.m_enemies.data() ), at );
    }
    drawScene( w );
    Vector4 flies = { 0, 1, 1, 0 };
    SetShaderValue( g.m_lit, g.m_locStand, &flies, SHADER_UNIFORM_VEC4 );
    SetShaderValue( g.m_lit, g.m_locDetail, &detail, SHADER_UNIFORM_FLOAT );
    rlDisableBackfaceCulling();
    m_terrain.drawOver( m_scroll, m_time );
    m_deep.draw( { g.m_noise, g.m_tex[T_SOFT], g.m_tex[T_STREAK], g.m_tex[T_RING], g.m_tex[T_SMOKE], smokeLight(),
                   Vector3Scale( Vector3Add( v3( L.m_ambUp, 0.7f ), v3( L.m_sunColor, L.m_sunPower * 0.55f ) ), 0.32f + 0.8f * L.m_groundLight ) } );
    // What flies.
    rlEnableBackfaceCulling();
    for ( const Enemy &e : w.m_enemies )
    {
        if ( e.m_dead || e.m_gone || e.m_ground ) continue;
        const ModelMesh &mm = s_forge.get( cat, e.m_def->m_model );
        float            bob = e.m_def->m_kind == EnemyKindE::OBSTACLE ? 0.0f : std::sin( m_time * 2.0f + e.m_id ) * 2.0f;
        float            pitch = e.m_def->m_face == "spin" ? 0.0f : 0.0f;
        Color            tint = WHITE;
        m_harmNow = harmOf( e, mm );
        if ( e.m_rise > 0 )
        {
            float   k = 1.0f - e.m_rise / RiseTime;
            k = k * k * ( 3.0f - 2.0f * k );
            Vector3 gp = groundPoint( e.m_pos, m_scroll );
            Vector3 at = { gp.x + ( e.m_pos.x - gp.x ) * k, gp.y * ( 1.0f - k ), gp.z + ( e.m_pos.y - gp.z ) * k };
            drawModel( mm, at, e.m_face, 0, e.m_def->m_scale * ( GroundFactor + ( 1.0f - GroundFactor ) * k ), e.m_flash, e.m_head, tint );
            continue;
        }
        // A phaser faded out of reach flickers as a ghost.
        if ( w.phased( e ) && std::sin( m_time * 37.0f + e.m_id ) < 0.55f ) continue;
        const FoeDress dress = foeDress( e );
        if ( dress.m_hide ) continue;
        if ( dress.m_down > 0.01f )
        {
            // Dived: down there under the field, darker and smaller with the depth.
            float         y = -GroundDepth * 0.75f * dress.m_down, k = ( CamHeight - y ) / CamHeight;
            unsigned char l = (unsigned char)( 255.0f * ( 1.0f - 0.65f * dress.m_down ) );
            drawModel( mm, { m_center.x + ( e.m_pos.x - m_center.x ) * k, y, m_center.y + ( e.m_pos.y - m_center.y ) * k }, e.m_face, e.m_bank, dress.m_scale, e.m_flash, e.m_head, { l, l, l, 255 } );
            continue;
        }
        drawModel( mm, { e.m_pos.x, bob + e.m_lift, e.m_pos.y }, e.m_face, e.m_bank, dress.m_scale, e.m_flash, e.m_head, tint, pitch );
        if ( !e.m_def->m_parts.empty() ) drawStumps( w, cat, (size_t)( &e - w.m_enemies.data() ), { e.m_pos.x, bob + e.m_lift, e.m_pos.y } );
    }
    m_harmNow = {};
    for ( int pi = 0; pi < 2; ++pi )
    {
        const Player &p = w.m_players[pi];
        if ( !p.m_active || !p.m_alive || !p.m_ship ) continue;
        if ( p.m_invuln > 0 && std::fmod( p.m_invuln, 0.2f ) < 0.08f ) continue;
        const ModelMesh &mm = dressed( p, cat );
        m_harmNow = harmOf( p, pi );
        m_recoilNow = { m_kick[pi].x * m_kick[pi].x * 2.6f, m_kick[pi].y * m_kick[pi].y * 2.0f };
        m_paintNow = { m_paint[pi].r / 255.0f, m_paint[pi].g / 255.0f, m_paint[pi].b / 255.0f, m_paintAmount[pi] };
        drawModel( mm, { p.m_pos.x, 10, p.m_pos.y }, 180.0f, p.m_bank, 1.0f, 0, 180.0f, WHITE, -p.m_vel.y * 0.0006f );
        m_harmNow = {};
        m_recoilNow = { 0, 0 };
        for ( const Sidekick &s : p.m_side )
            if ( s.m_def )
            {
                const ModelMesh &sm = s_forge.get( cat, s.m_def->m_model );
                float            charge = s.m_def->m_charge > 0 ? s.m_charge / s.m_def->m_charge : 0.0f;
                drawModel( sm, { s.m_pos.x, 8, s.m_pos.y }, 180.0f, p.m_bank * 0.5f, 1.0f, charge >= 1.0f ? 0.3f : 0.0f, 180.0f, WHITE );
            }
        m_paintNow = { 0, 0, 0, 0 };
    }
    // Debris.
    for ( const Debris &d : m_debris )
    {
        Matrix m = MatrixMultiply( MatrixMultiply( MatrixScale( d.m_size, d.m_size, d.m_size ), MatrixRotate( d.m_axis, d.m_rot * Deg ) ),
                                   MatrixTranslate( d.m_pos.x, d.m_pos.y, d.m_pos.z ) );
        const Debris &piece = d;
        (void)piece;
        static ModelMesh cube;
        static bool      made = false;
        if ( !made )
        {
            ModelDef md;
            md.m_name = "_debris";
            Line b;
            b.m_key = "box";
            b.m_kv = { { "w", "1" }, { "h", "0.6" }, { "d", "1.4" }, { "color", "#5a5a64" } };
            md.m_parts.push_back( b );
            cube = Forge::build( md );
            made = true;
        }
        DrawMesh( cube.m_base, g.m_mat, m );
    }
    rlDisableBackfaceCulling();
    // Last of the world: what passes between the camera and the field, over the ships and under the bullets.
    Terrain::ForeFrame ff;
    ff.m_center = m_center;
    ff.m_halfH = m_halfH;
    ff.m_halfW = m_halfH * m_w / (float)std::max( 1, m_h );
    for ( const Player &p : w.m_players )
        if ( p.m_active && p.m_alive && ff.m_pilotN < 2 ) ff.m_pilots[ff.m_pilotN++] = p.m_pos;
    ff.m_amount = m_foreAmount;
    ff.m_light = m_quality == 0;
    m_terrain.drawFore( m_scroll, m_time, ff );
    EndMode3D();
    // Light: sprites in the field's pixels.
    drawSprites( w, cat );
    EndTextureMode();
    post();
    // raylib keeps no stack of targets: go back to the one around us.
    if ( s_outer ) BeginTextureMode( *s_outer );
}

void Renderer::post()
{
    const Look &L = m_terrain.look();
    Texture2D   src = m_hdr.texture;
    float       threshold = 1.0f;
    Vector2     texel = { 1.0f / src.width, 1.0f / src.height };
    BeginTextureMode( m_bloom[0] );
    SetShaderValue( g.m_prefilter, GetShaderLocation( g.m_prefilter, "texel" ), &texel, SHADER_UNIFORM_VEC2 );
    SetShaderValue( g.m_prefilter, GetShaderLocation( g.m_prefilter, "threshold" ), &threshold, SHADER_UNIFORM_FLOAT );
    fullscreen( g.m_prefilter, src, m_bloom[0].texture.width, m_bloom[0].texture.height );
    EndTextureMode();
    for ( size_t i = 1; i < m_bloom.size(); ++i )
    {
        Texture2D from = m_bloom[i - 1].texture;
        texel = { 1.0f / from.width, 1.0f / from.height };
        BeginTextureMode( m_bloom[i] );
        SetShaderValue( g.m_down, GetShaderLocation( g.m_down, "texel" ), &texel, SHADER_UNIFORM_VEC2 );
        fullscreen( g.m_down, from, m_bloom[i].texture.width, m_bloom[i].texture.height );
        EndTextureMode();
    }
    for ( size_t i = m_bloom.size() - 1; i > 0; --i )
    {
        Texture2D from = m_bloom[i].texture;
        texel = { 1.0f / from.width, 1.0f / from.height };
        BeginTextureMode( m_bloom[i - 1] );
        BeginBlendMode( BLEND_ADDITIVE );
        SetShaderValue( g.m_up, GetShaderLocation( g.m_up, "texel" ), &texel, SHADER_UNIFORM_VEC2 );
        fullscreen( g.m_up, from, m_bloom[i - 1].texture.width, m_bloom[i - 1].texture.height );
        EndBlendMode();
        EndTextureMode();
    }
    BeginTextureMode( m_out );
    Shader &f = g.m_final;
    float   exposure = L.m_exposure, bloom = L.m_bloom * 0.55f;
    Vector2 fa = toPixels( { 0, 0 } ), fb = toPixels( { FieldW, FieldH } );
    Vector4 field = { fa.x / m_w, fa.y / m_h, fb.x / m_w, fb.y / m_h };
    SetShaderValue( f, GetShaderLocation( f, "exposure" ), &exposure, SHADER_UNIFORM_FLOAT );
    SetShaderValue( f, GetShaderLocation( f, "bloom" ), &bloom, SHADER_UNIFORM_FLOAT );
    SetShaderValue( f, GetShaderLocation( f, "hurt" ), &m_hurt, SHADER_UNIFORM_FLOAT );
    SetShaderValue( f, GetShaderLocation( f, "fade" ), &m_fade, SHADER_UNIFORM_FLOAT );
    SetShaderValue( f, GetShaderLocation( f, "field" ), &field, SHADER_UNIFORM_VEC4 );
    Vector4 waves[6];
    int     nWave = 0;
    for ( const Wave &v : m_waves )
    {
        if ( nWave >= 6 ) break;
        float   t = v.m_age / v.m_life, e = 1.0f - ( 1.0f - t ) * ( 1.0f - t );
        Vector2 at = toPixels( v.m_pos );
        waves[nWave++] = { at.x / m_w, 1.0f - at.y / m_h, v.m_size * e * m_scale / m_h, 0.02f * v.m_power * ( 1.0f - t ) * ( 1.0f - t ) };
    }
    float aspect = m_w / (float)std::max( 1, m_h );
    SetShaderValue( f, GetShaderLocation( f, "waveCount" ), &nWave, SHADER_UNIFORM_INT );
    if ( nWave ) SetShaderValueV( f, GetShaderLocation( f, "waves" ), waves, SHADER_UNIFORM_VEC4, nWave );
    SetShaderValue( f, GetShaderLocation( f, "aspect" ), &aspect, SHADER_UNIFORM_FLOAT );
    BeginShaderMode( f );
    SetShaderValueTexture( f, GetShaderLocation( f, "bloomTex" ), m_bloom[0].texture );
    DrawTexturePro( src, { 0, 0, (float)src.width, (float)-src.height }, { 0, 0, (float)m_w, (float)m_h }, { 0, 0 }, 0, WHITE );
    EndShaderMode();
    EndTextureMode();
}

void Renderer::present( Rectangle dst ) const
{
    DrawTexturePro( m_out.texture, { 0, 0, (float)m_out.texture.width, (float)-m_out.texture.height }, dst, { 0, 0 }, 0, WHITE );
}

}   // namespace zenith
