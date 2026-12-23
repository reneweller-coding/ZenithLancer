/**
 * @file Hull.cpp
 * @brief The ships' surfaces and the pilots' mounted gear.
 * @author Rene Weller
 */
#include "Hull.h"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <vector>

namespace zenith
{

const char *hullVs()
{
    return R"(#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;    // the place on its part, in plates (across, along)
in vec2 vertexTexCoord2;   // material + the part's own number; kick (1 front gun, 2 rear gun) + soot
in vec3 vertexNormal;
in vec4 vertexColor;
in vec4 vertexTangent;     // how far the face's four edges are (far when an edge is none)
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
uniform vec2 recoil;       // how far the front and the rear gun are thrown back
uniform vec4 harm;         // see the fragment shader
out vec3 fragPos;
out vec3 fragNormal;
out vec3 fragObj;
out vec4 fragColor;
out vec4 fragEdge;
out vec2 fragUv;
out float fragSoot;
flat out int fragMat;
flat out float fragSeed;
void main()
{
    float kick = floor( vertexTexCoord2.y );
    vec3 p = vertexPosition;
    if ( kick > 1.5 ) p.z -= recoil.y;
    else if ( kick > 0.5 ) p.z += recoil.x;
    // What is left of a part that was shot off: a low, shrunken stump.
    if ( harm.w > 0.5 ) p *= vec3( 0.86, 0.4, 0.86 );
    fragPos = ( matModel * vec4( p, 1.0 ) ).xyz;
    fragNormal = normalize( ( matNormal * vec4( vertexNormal, 0.0 ) ).xyz );
    fragObj = vertexPosition;
    fragColor = vertexColor;
    fragEdge = vertexTangent;
    fragUv = vertexTexCoord;
    fragMat = int( floor( vertexTexCoord2.x + 0.001 ) );
    fragSeed = fract( vertexTexCoord2.x + 0.001 );
    fragSoot = vertexTexCoord2.y - kick;
    gl_Position = mvp * vec4( p, 1.0 );
}
)";
}

const char *hullFs()
{
    return R"(#version 330
in vec3 fragPos;
in vec3 fragNormal;
in vec3 fragObj;
in vec4 fragColor;
in vec4 fragEdge;
in vec2 fragUv;
in float fragSoot;
flat in int fragMat;
flat in float fragSeed;
uniform vec3 sunDir;
uniform vec3 sunColor;
uniform vec3 ambUp;
uniform vec3 ambDown;
uniform vec3 camPos;
uniform int lightCount;
uniform vec4 lightPos[16];
uniform vec4 lightCol[16];
uniform float flash;
uniform vec4 tint;
uniform vec4 paint;
uniform vec4 fogColor;
uniform float emitBoost;
uniform float time;
uniform float specular;
uniform float detail;     // 1: every detail, 0: plates and light only (the fast setting)
uniform vec4 stand;       // what stands on the ground: its foot's height, brightness, saturation, 1 (0: it flies)
uniform vec4 harm;        // how badly it is hurt (0..1), its own number, the size of its scars, 1: a burnt-out stump
uniform float lamps;      // its lamps (a damaged hull's flicker)
uniform int woundCount;
uniform vec4 wounds[6];   // burning places in the model's frame: x, z, radius, strength
out vec4 finalColor;

const int PLAIN = 0, PAINT = 1, METAL = 2, GLASS = 3, DARK = 4, GROWN = 5, CRYSTAL = 6, ROCK = 7, LAMP = 8, LATTICE = 9;

float hash( vec2 p )
{
    vec3 q = fract( vec3( p.xyx ) * 0.1031 );
    q += dot( q, q.yzx + 33.33 );
    return fract( ( q.x + q.y ) * q.z );
}

float noise( vec2 p )
{
    vec2 i = floor( p ), f = p - i;
    f = f * f * ( 3.0 - 2.0 * f );
    return mix( mix( hash( i ), hash( i + vec2( 1, 0 ) ), f.x ), mix( hash( i + vec2( 0, 1 ) ), hash( i + vec2( 1, 1 ) ), f.x ), f.y );
}

// How much of a pixel a line of half width w covers at the distance d, a pixel being px wide: never thinner than a
// pixel, but paler then, so it neither shimmers nor vanishes.
float line( float d, float w, float px )
{
    float h = max( w, px * 0.5 );
    return clamp( ( h - d ) / px + 0.5, 0.0, 1.0 ) * w / h;
}

// The normal of a surface raised by the height h (known only through its slope on the screen).
vec3 raise( vec3 n, float h, float most )
{
    vec3 px = dFdx( fragPos ), py = dFdy( fragPos );
    vec3 rx = cross( py, n ), ry = cross( n, px );
    float det = dot( px, rx );
    if ( abs( det ) < 1e-8 ) return n;
    vec3 g = ( dFdx( h ) * rx + dFdy( h ) * ry ) / det;
    float l = length( g );
    if ( l > most ) g *= most / l;
    return normalize( n - g );
}

// The sky as a polished hull mirrors it: bright overhead, a warm glare towards the sun, dark at the horizon.
vec3 sky( vec3 r, vec3 l )
{
    vec3 c = mix( ambDown * 0.5, ambUp * 1.35 + sunColor * 0.1, smoothstep( -0.35, 0.85, r.y ) );
    return c + sunColor * smoothstep( 0.72, 0.98, dot( r, l ) ) * 0.3;
}

void main()
{
    vec3 n = normalize( fragNormal );
    vec3 v = normalize( camPos - fragPos );
    vec3 l = -sunDir;
    int mat = fragMat;
    float em = fragColor.a;
    vec2 obj = fragObj.xz;
    // A pixel in the model's units: what is smaller than that is left out.
    float px = max( max( length( dFdx( fragObj ) ), length( dFdy( fragObj ) ) ), 1e-4 );
    vec3 albedo = fragColor.rgb * tint.rgb;
    float lum = dot( albedo, vec3( 0.3, 0.59, 0.11 ) );
    // Houses keep out of the light that belongs to ships and bullets: no white roofs.
    bool house = stand.w > 0.5 && stand.z < 0.99;
    if ( house ) albedo *= min( 1.0, 0.4 / max( lum, 0.05 ) );
    // A pilot's paint: the hull's own shading in the paint's colour (what glows, guns and glass keep their own).
    float take = paint.a * ( 1.0 - clamp( em * 4.0, 0.0, 1.0 ) ) * ( mat == METAL || mat == DARK ? 0.25 : mat == GLASS ? 0.0 : 1.0 );
    albedo = mix( albedo, paint.rgb * ( 0.25 + 0.75 * lum ), take );
    // White is a light grey here: only so its plates, its shadows and its soot have room below the shoulder.
    if ( em < 0.1 ) albedo *= mix( 1.0, 0.92, smoothstep( 0.4, 0.9, lum ) );
    vec3 own = fragColor.rgb;
    float spec = 0.4, gloss = 48.0, mirror = 0.0, glow = 1.0, dirt = 1.0;
    vec3 inner = vec3( 0.0 );

    // ---------------------------------------------------------------------------------------------- the plates
    vec2 fw = max( fwidth( fragUv ), vec2( 1e-4 ) );
    vec2 id = vec2( 0.0 );
    float seam = 0.0, seen = 0.0;
    if ( mat == PAINT || mat == METAL || mat == DARK || mat == LATTICE )
    {
        // Rows along the part, each cut into plates of its own width; both flanks alike.
        vec2 p = vec2( abs( fragUv.x ), fragUv.y + fragSeed * 0.5 );
        float row = floor( p.y ), r = hash( vec2( row, fragSeed * 91.0 ) );
        float w = 0.85 + 1.25 * r, x = p.x / w + r * 0.71;
        id = vec2( floor( x ) + 7.0 * floor( fragSeed * 57.0 ), row );
        vec2 f = vec2( fract( x ) * w, fract( p.y ) );
        vec2 q = min( f, vec2( w, 1.0 ) - f );
        // Plates smaller than about three pixels fade.
        vec2 s2 = smoothstep( vec2( 0.42 ), vec2( 0.2 ), fw / vec2( w, 1.0 ) );
        seen = min( s2.x, s2.y );
        seam = max( line( q.x, 0.032, fw.x ) * s2.x, line( q.y, 0.032, fw.y ) * s2.y );
        float h = hash( id + 3.7 ), tone = hash( id );
        float metal = mat == METAL ? 1.0 : 0.0;
        if ( mat != LATTICE )
        {
            albedo *= 1.0 + ( tone - 0.5 ) * mix( 0.2, 0.34, metal ) * seen;
            // Now and then a plate of another make: primer, or bare.
            if ( tone > 0.9 ) albedo = mix( albedo, vec3( dot( albedo, vec3( 0.3, 0.59, 0.11 ) ) ) * vec3( 0.72, 0.74, 0.78 ), 0.55 * seen );
            // Close up: vents, hatches and rivets.
            float near = detail * smoothstep( 0.13, 0.05, max( fw.x, fw.y ) );
            if ( near > 0.0 && em < 0.1 )
            {
                float in_ = min( q.x, q.y );
                if ( h > 0.84 )
                {
                    float slat = smoothstep( 0.25, 0.45, abs( fract( f.y * 6.0 ) - 0.5 ) );
                    float vent = smoothstep( 0.13, 0.16, in_ );
                    albedo *= mix( 1.0, mix( 0.3, 0.85, slat ), vent * near );
                }
                else if ( h > 0.6 )
                {
                    float hatch = line( abs( in_ - 0.2 ), 0.018, max( fw.x, fw.y ) );
                    albedo *= 1.0 - 0.45 * hatch * near;
                    albedo *= 1.0 + 0.1 * near * smoothstep( 0.2, 0.22, in_ );
                }
                else
                {
                    vec2 rv = vec2( q.x < q.y ? f.y : f.x, in_ - 0.09 );
                    rv.x = ( fract( rv.x * 5.0 ) - 0.5 ) / 5.0;
                    albedo *= 1.0 - 0.4 * near * smoothstep( 0.034, 0.02, length( rv ) );
                }
            }
            // A step from plate to plate that the light finds, then the dark gap.
            if ( near > 0.0 ) n = raise( n, ( tone * 0.5 + smoothstep( 0.0, 0.09, min( q.x, q.y ) ) ) * 0.18 * near, 0.22 );
            albedo *= 1.0 - mix( 0.62, 0.5, metal ) * seam;
            if ( em > 0.1 ) glow *= ( 1.0 - 0.6 * seam ) * mix( 1.0, 0.6 + 0.65 * h, seen );
        }
        else
        {
            // Crystal plates: each cell cut into two facets that lean their own way, light in the seams.
            float side = step( f.x / w, f.y ), t2 = hash( id + side * 5.3 );
            float cut = abs( f.x / w - f.y ) * 0.7;
            vec2 lean = vec2( t2 - 0.5, hash( id * 1.7 + side ) - 0.5 );
            n = normalize( n + vec3( lean.x, 0.0, lean.y ) * 0.5 * seen );
            albedo *= mix( 1.0, 0.7 + 0.6 * t2, seen );
            seam = max( seam, line( cut, 0.022, max( fw.x, fw.y ) ) * seen );
            vec3 hue = own / max( max( own.r, max( own.g, own.b ) ), 0.02 );
            inner += hue * seam * 0.4 * ( 0.7 + 0.3 * sin( time * 1.7 + obj.y * 0.12 + fragSeed * 40.0 ) ) * ( em > 0.1 ? 0.0 : 1.0 );
            spec = 0.6; gloss = 90.0; mirror = 0.25;
            glow *= 0.75 + 0.5 * t2 * seen;
        }
        if ( mat == METAL ) { spec = 0.7; gloss = 70.0; mirror = 0.5; }
        if ( mat == DARK ) { spec = 0.18; gloss = 14.0; }
    }
    else if ( mat == GLASS )
    {
        // Dark glass that mirrors the sky, bars across it, the light of the instruments below.
        float bars = max( line( abs( fract( fragUv.y * 1.5 ) - 0.5 ) / 1.5, 0.035, fw.y ), line( abs( abs( fragUv.x ) - 0.5 ), 0.02, fw.x ) ) *
                     smoothstep( 0.4, 0.15, fw.y );
        inner = own * em * emitBoost * 0.12 * ( 1.0 - bars );
        albedo = mix( own * 0.16 + 0.01, vec3( 0.07 ), bars );
        spec = 2.2; gloss = 180.0; mirror = 1.0 - bars; glow = 0.0;
    }
    else if ( mat == GROWN )
    {
        // Shells that overlap like a beetle's, veins and pores, a wet sheen.
        float wob = noise( obj * 0.22 + fragSeed * 31.0 );
        float y = fragUv.y * 0.9 + ( wob - 0.5 ) * 0.5 + abs( fragUv.x ) * 0.12;
        float s = fract( y ), fy = max( fwidth( y ), 1e-4 );
        seen = smoothstep( 0.45, 0.2, fy );
        albedo *= mix( 1.0, mix( 0.62, 1.2, s ), seen );
        seam = line( min( s, 1.0 - s ), 0.04, fy ) * seen;
        albedo *= 1.0 - 0.5 * seam;
        float far = smoothstep( 0.75, 0.3, px * 0.42 );
        float vein = 1.0 - smoothstep( 0.0, 0.05 + px * 0.05, abs( noise( obj * 0.42 + fragSeed * 11.0 ) - 0.5 ) );
        float beat = 0.6 + 0.4 * sin( time * 2.2 - obj.y * 0.15 + fragSeed * 20.0 );
        albedo = mix( albedo, albedo * 0.45 + own * vec3( 0.55, 0.25, 0.4 ) * beat, vein * 0.5 * far );
        if ( detail > 0.5 )
        {
            float pore = noise( obj * 1.5 );
            albedo *= 1.0 + ( pore - 0.5 ) * 0.4 * smoothstep( 0.6, 0.2, px );
            n = raise( n, ( s * ( 1.0 - smoothstep( 0.78, 1.0, s ) ) * 1.6 + vein * 0.3 * far ) * seen, 0.5 );
        }
        glow *= 0.6 + 0.4 * beat - 0.35 * vein;
        spec = 0.4; gloss = 26.0; mirror = 0.1;
    }
    else if ( mat == CRYSTAL )
    {
        // Every facet with a brightness of its own, light that gathers at the tip and runs along the edges.
        float t2 = hash( floor( fragUv.xx ) + fragSeed * 63.0 );
        float along = fragUv.y;
        float inside = 0.5 + 0.5 * sin( along * 9.0 + fragUv.x * 5.0 + fragSeed * 30.0 );
        albedo *= 0.55 + 0.6 * t2;
        glow = mix( 0.95, 0.38, along ) * ( 0.6 + 0.65 * t2 ) + 0.16 * inside * inside;
        glow *= 0.92 + 0.08 * sin( time * 2.0 + fragSeed * 50.0 );
        spec = 1.4; gloss = 120.0; mirror = 0.45;
    }
    else if ( mat == ROCK )
    {
        float a = noise( obj * 0.23 + fragSeed * 17.0 ), b = noise( obj * 0.9 + fragSeed * 5.0 );
        float fine = smoothstep( 0.75, 0.25, px );
        albedo *= 0.62 + 0.55 * a + 0.3 * ( b - 0.5 ) * fine;
        if ( detail > 0.5 ) n = raise( n, a * 3.0 * smoothstep( 1.6, 0.6, px ) + b * 0.8 * fine, 0.7 );
        spec = 0.12; gloss = 12.0;
    }

    // ---------------------------------------------------------------------------------------------- edges and dirt
    float e = min( min( fragEdge.x, fragEdge.y ), min( fragEdge.z, fragEdge.w ) );
    if ( mat != PLAIN && mat != LAMP && mat != ROCK && e < 500.0 )
    {
        // A bevel along every real edge, at least a pixel wide: the light side catches the sun, the other falls dark.
        float bw = max( 0.45, px * 1.15 ), on = 1.0 - smoothstep( 0.0, bw, e );
        if ( on > 0.0 )
        {
            n = normalize( mix( n, raise( n, min( e, bw * 2.0 ), 0.85 ), on ) );
            float thin = min( 1.0, 0.6 / bw );
            if ( mat == CRYSTAL || mat == LATTICE ) inner += own * on * thin * ( 0.35 + em );
            else if ( mat != GLASS && mat != GROWN && em < 0.1 )
            {
                // Paint worn off to the metal, in patches.
                float worn = detail > 0.5 ? smoothstep( 0.35, 0.7, noise( obj * 0.55 + fragSeed * 23.0 ) ) : 0.5;
                albedo = mix( albedo, vec3( 0.5, 0.52, 0.55 ) * ( 0.55 + 0.9 * lum ), on * worn * thin * 0.55 );
            }
        }
    }
    if ( mat == PAINT || mat == METAL || mat == DARK )
    {
        // Streaks along the flight, soot and tempered metal before the nozzles.
        float streak = noise( vec2( obj.x * 0.45, obj.y * 0.07 ) + 3.1 );
        dirt = 1.0 - 0.24 * smoothstep( 0.45, 0.85, streak );
        if ( detail > 0.5 && fragSoot > 0.02 )
        {
            float s = clamp( fragSoot * ( 0.65 + 0.7 * noise( vec2( obj.x * 0.9, obj.y * 0.16 ) + 9.0 ) ), 0.0, 1.0 );
            vec3 heat = mix( vec3( 1.0 ), mix( vec3( 0.95, 0.78, 0.6 ), vec3( 0.55, 0.62, 0.85 ), smoothstep( 0.35, 0.75, s ) ), smoothstep( 0.1, 0.4, s ) );
            albedo *= mix( heat, vec3( 0.3, 0.28, 0.28 ), smoothstep( 0.5, 1.0, s ) );
        }
        else dirt *= 1.0 - 0.5 * fragSoot;
        // The flanks are full of small things.
        dirt *= 1.0 - 0.25 * detail * smoothstep( 0.55, 0.2, abs( n.y ) ) * step( 0.5, fract( fragObj.y * 0.9 ) ) * smoothstep( 0.7, 0.3, px );
        albedo *= dirt;
    }
    if ( house )
    {
        // Roofs neither shine nor mirror much: they belong to the ground.
        spec *= 0.4;
        mirror *= 0.4;
    }
    // Large glowing things are bodies, too: brighter in the middle than at the limb.
    float nv0 = clamp( dot( normalize( fragNormal ), v ), 0.0, 1.0 );   // never above 1: there is no root of less than 0
    if ( em > 0.1 && mat != LAMP && mat != CRYSTAL && mat != GLASS ) glow *= 0.42 + 0.55 * nv0;

)"
           // (two pieces: MSVC takes no longer string)
           R"(
    // ---------------------------------------------------------------------------------------------- scars
    vec3 ember = vec3( 0.0 );
    float burnt = 0.0;
    if ( harm.x > 0.0 )
    {
        vec2 q = ( obj + vec2( fragObj.y * 0.35 ) ) / harm.z + harm.y * vec2( 37.0, 17.0 );
        float f = noise( q ) * 0.62 + noise( q * 2.9 + 5.0 ) * 0.38;
        float fire = 0.0;
        for ( int i = 0; i < woundCount; ++i )
        {
            float d = length( obj - wounds[i].xy ) / wounds[i].z;
            fire = max( fire, wounds[i].w * ( 1.0 - smoothstep( 0.0, 1.0, d ) ) );
        }
        f += fire * 0.42;
        float t = mix( 0.94, 0.68, harm.x );
        float scorch = smoothstep( t - 0.27, t + 0.04, f );
        float torn = smoothstep( t + 0.06, t + 0.06 + max( 0.03, fwidth( f ) ), f );
        // Whole plates blown off where there are plates.
        if ( ( mat == PAINT || mat == METAL ) && harm.w < 0.5 ) torn = max( torn, step( hash( id + harm.y * 19.0 ), harm.x * 0.2 - 0.045 ) * ( 1.0 - seam ) * seen );
        burnt = max( scorch * 0.75, torn );
        float soft = mat == CRYSTAL || mat == LATTICE || mat == GLASS ? 0.6 : 1.0;
        albedo *= mix( 1.0, 0.16, scorch * soft );
        inner *= 1.0 - 0.8 * scorch;
        glow *= 1.0 - 0.75 * scorch;
        spec *= 1.0 - 0.8 * scorch;
        mirror *= 1.0 - 0.9 * scorch;
        // The holes: dark, the frames and cables inside, a rim that still glows.
        float rib = max( line( abs( fract( obj.x * 0.32 ) - 0.5 ), 0.07, px * 0.32 ), line( abs( fract( obj.y * 0.24 ) - 0.5 ), 0.06, px * 0.24 ) );
        vec3 gut = mix( vec3( 0.012, 0.011, 0.014 ), vec3( 0.11, 0.1, 0.1 ), rib );
        albedo = mix( albedo, gut, torn );
        inner *= 1.0 - torn;
        glow *= 1.0 - torn;
        // The torn edge glows in a thin line, the coals in a burning hole in patches.
        float at = t + 0.06, wide = max( 0.018, fwidth( f ) * 1.1 );
        float rim = 1.0 - smoothstep( 0.0, wide, abs( f - at ) );
        float coal = smoothstep( 0.52, 0.85, noise( obj * 4.5 / harm.z + vec2( time * 0.4, harm.y * 60.0 ) ) );
        float lick = 0.55 + 0.45 * noise( vec2( time * 3.0 + obj.x * 0.3, obj.y * 0.3 - time * 2.0 ) );
        vec3 hot = mat == GROWN ? mix( own, vec3( 0.7, 0.9, 0.2 ), 0.4 ) : mat == CRYSTAL || mat == LATTICE ? own * 1.3 : vec3( 1.0, 0.36, 0.08 );
        ember = hot * ( rim * ( 0.04 + 0.6 * fire ) * harm.x + fire * torn * coal * 0.8 ) * lick;
        if ( harm.w > 0.5 )
        {
            // A stump: ragged, charred, a last glow in it.
            float raw = noise( obj / harm.z * 1.5 + harm.y * 9.0 ) * 0.75 + noise( obj / harm.z * 5.0 ) * 0.25;
            if ( raw > 0.64 ) discard;
            albedo = mix( vec3( 0.05, 0.046, 0.046 ), albedo, 0.25 ) * ( 0.5 + raw );
            inner = vec3( 0.0 );
            glow = 0.0;
            ember = vec3( 1.0, 0.32, 0.06 ) * ( smoothstep( 0.57, 0.64, raw ) * 0.6 + coal * 0.25 ) * lick;
        }
    }

    // ---------------------------------------------------------------------------------------------- the light
    float ndl = dot( n, l );
    // The light wraps a little round the hull: a softer terminator.
    float wrap = max( ( ndl + 0.25 ) / 1.25, 0.0 );
    vec3 h = normalize( l + v );
    float nh = clamp( dot( n, h ), 0.0, 1.0 );
    float nv = clamp( dot( n, v ), 0.0, 1.0 );
    // A tight highlight on a broad sheen; the sky mirrored in the hull, strongest at grazing angles.
    float shine = ( pow( nh, gloss ) * 1.5 + pow( nh, 12.0 ) * 0.2 ) * spec * specular * 2.5;
    float fres = 0.05 + 0.95 * pow( 1.0 - nv, 5.0 );
    vec3 r = reflect( -v, n );
    vec3 env = sky( r, l );
    vec3 amb = mix( ambDown, ambUp, n.y * 0.5 + 0.5 );
    vec3 col = albedo * ( amb + sunColor * wrap * 0.92 ) * ( 1.0 - 0.45 * min( mirror, 1.0 ) ) + sunColor * shine * smoothstep( 0.0, 0.3, ndl );
    col += env * fres * specular * 0.8;
    if ( mat == GLASS )
    {
        // The sun's window on the glass.
        float win = smoothstep( 0.86, 0.95, dot( r, normalize( l + vec3( 0.0, 0.5, 0.0 ) ) ) );
        col += ( env * ( 0.11 + 0.5 * fres ) + sunColor * win * 0.45 ) * mirror;
    }
    else col += env * albedo * mirror * 0.9;
    for ( int i = 0; i < lightCount; ++i )
    {
        vec3 L = lightPos[i].xyz - fragPos;
        float d = length( L );
        float att = clamp( 1.0 - d / lightPos[i].w, 0.0, 1.0 );
        att *= att;
        vec3 Ld = L / max( d, 0.001 );
        float nl = max( dot( n, Ld ), 0.0 ) * 0.85 + 0.15;
        col += albedo * lightCol[i].rgb * lightCol[i].a * nl * att;
    }
    if ( stand.w > 0.5 )
    {
        // Part of the landscape: darker towards its foot, dimmed with the ground, a little greyer than what flies.
        col *= mix( 0.5, 1.0, smoothstep( -2.0, 16.0, fragPos.y - stand.x ) ) * stand.y;
        col = mix( vec3( dot( col, vec3( 0.3, 0.59, 0.11 ) ) ), col, stand.z );
    }
    // A rim along the hull's edges, brighter on the side away from the sun (it separates ships from the ground).
    float rim = pow( 1.0 - nv0, 3.0 );
    col += rim * ( ambUp * 0.3 + sunColor * 0.12 ) * ( 0.6 + 0.6 * max( dot( n.xz, -l.xz ), 0.0 ) ) * ( 1.0 - 0.8 * stand.w );
    // Flesh lets a little light through at its edges.
    if ( mat == GROWN ) col += own * rim * 0.5 * ( 1.0 - 0.8 * stand.w );
    // What is only lit (not glowing) stays below the bloom: a soft shoulder from 0.75, at most about 0.95, so
    // white hulls keep their shape instead of blooming into a blot. Lamps, engines and crystals still glow.
    float peak = max( col.r, max( col.g, col.b ) );
    if ( peak > 0.75 ) col *= ( 0.75 + 0.2 * ( 1.0 - exp( -( peak - 0.75 ) * 3.0 ) ) ) / peak;
    col += own * em * emitBoost * glow * lamps * ( 0.9 + 0.1 * sin( time * 6.0 + fragPos.x * 0.05 ) );
    col += inner * lamps * ( stand.w > 0.5 ? stand.y : 1.0 ) + ember * 1.5;
    // A hit lights the hull up in its own shape (a house less than a ship), never a white blot.
    float hit = flash * ( house ? 0.45 : 1.0 ) * ( 1.0 - 0.9 * burnt );
    col = col * ( 1.0 + 1.6 * hit ) + vec3( 0.55, 0.55, 0.62 ) * hit * ( 0.35 + 0.65 * max( n.y, 0.0 ) );
    float depth = max( 0.0, -fragPos.y - 40.0 );
    col = mix( col, fogColor.rgb, 1.0 - exp( -depth * fogColor.a ) );
    finalColor = vec4( col, 1.0 );
}
)";
}

int harmStep( float share )
{
    return share > 0.6f ? 0 : share > 0.4f ? 1 : share > 0.2f ? 2 : 3;
}

namespace
{

/** @brief The shapes a mounted gun comes in; every gun of the workshop finds its own by its sound and its shots. */
enum class GunE : int
{
    PULSE,      ///< barrels side by side, as many as it fires
    LASER,      ///< long slim barrels with a glass tip
    ROTARY,     ///< a bundle of barrels on a drum
    FAN,        ///< short barrels spread from a hub
    FLAME,      ///< a flared nozzle and its tanks
    LAUNCHER,   ///< boxes of rockets
    COIL,       ///< rings round a rod, a ball at its tip
    RAIL,       ///< two long rails with light between them
    LENS,       ///< a wide tube, a glowing lens held by claws
    PLASMA,     ///< a fat chamber in glowing hoops
    MORTAR,     ///< a short wide tube
    ORB,        ///< a cradle with a floating ball
    DISH        ///< curved horns that send waves
};

/** @brief How a gun looks at a level. */
struct GunLook
{
    GunE  m_kind = GunE::PULSE;
    int   m_step = 0;            ///< 0..2: levels 1-3, 4-7, 8-11
    int   m_barrels = 1;
    float m_gap = 6.0f;          ///< half the way between its two outer barrels
    int   m_way = 0;             ///< rear guns: 0 backwards, 1 to the sides, 2 forwards
    Color m_color = WHITE;
};

GunLook lookOf( const WeaponDef &w, int lv )
{
    GunLook g;
    lv = std::clamp( lv, 1, 11 );
    g.m_step = lv <= 3 ? 0 : lv <= 7 ? 1 : 2;
    // Its first line of shots at this level says the most about it.
    const ShotDef *s = nullptr;
    for ( const ShotDef &d : w.m_shots )
        if ( !s && lv >= d.m_from && lv <= d.m_to ) s = &d;
    if ( !s && !w.m_shots.empty() ) s = &w.m_shots.front();
    std::string kind = s ? s->m_kind : "row", sprite = s ? s->m_p.str( "sprite" ) : "";
    const std::string &snd = w.m_sound;
    bool ripples = sprite == "ripple" || kind == "ripple", drops = kind == "bomb" || kind == "seed" || sprite == "bomb" || sprite == "mine";
    if ( kind == "orbit" || kind == "well" ) g.m_kind = GunE::ORB;
    else if ( ripples || kind == "tether" ) g.m_kind = GunE::DISH;
    else if ( snd == "flame" ) g.m_kind = GunE::FLAME;
    else if ( snd == "missile" ) g.m_kind = GunE::LAUNCHER;
    else if ( snd == "chain" ) g.m_kind = GunE::COIL;
    else if ( snd == "rail" || sprite == "rail" ) g.m_kind = GunE::RAIL;
    else if ( snd == "beam" ) g.m_kind = GunE::LENS;
    else if ( drops ) g.m_kind = GunE::MORTAR;
    else if ( snd == "plasma" ) g.m_kind = GunE::PLASMA;
    else if ( kind == "burst" ) g.m_kind = GunE::ROTARY;
    else if ( snd == "spread" ) g.m_kind = GunE::FAN;
    else if ( snd == "laser" ) g.m_kind = GunE::LASER;
    if ( s )
    {
        float t = s->m_to > s->m_from ? ( lv - s->m_from ) / (float)( s->m_to - s->m_from ) : 0.0f;
        g.m_color = s->m_p.color( "color", { 120, 208, 255, 255 } );
        g.m_barrels = std::clamp( (int)std::lround( s->m_p.range( "n", 1 ).at( t ) ), 1, 4 );
        if ( g.m_barrels > 1 && s->m_p.has( "dx" ) ) g.m_gap = clampf( s->m_p.range( "dx", 12 ).at( t ) * ( g.m_barrels - 1 ) * 0.5f, 4.0f, 9.0f );
        g.m_way = kind == "side" ? 1 : 0;
    }
    return g;
}

/** @brief A line of a model from its text ("gun r=1 len=12 color=#445"). */
Line lineOf( const char *text )
{
    Line        l;
    std::string s = text;
    size_t      a = 0;
    while ( a < s.size() )
    {
        size_t      b = std::min( s.find( ' ', a ), s.size() );
        std::string w = s.substr( a, b - a );
        size_t      eq = w.find( '=' );
        if ( l.m_key.empty() ) l.m_key = w;
        else if ( eq != std::string::npos ) l.m_kv[w.substr( 0, eq )] = w.substr( eq + 1 );
        a = b + 1;
    }
    return l;
}

std::string hexOf( Color c )
{
    char t[10];
    snprintf( t, sizeof( t ), "#%02x%02x%02x", c.r, c.g, c.b );
    return t;
}

/** @brief Where a piece of gear sits: its foot on the hull and the way it points (0: the nose). */
struct Place
{
    float m_x = 0, m_y = 0, m_z = 0, m_yaw = 0;
};

/** @brief Puts gear on a hull, piece by piece. */
struct Rig
{
    ModelDef   &m_def;
    Place       m_at;
    float       m_size = 1.0f;       ///< all of the piece larger or smaller
    int         m_kick = 0;          ///< what is put on now recoils with the front (1) or the rear gun (2)
    std::string m_metal, m_dark, m_glow;

    /** @brief A part in the piece's own frame (its foot at 0, forwards -z); @p text as in a model, without colours. */
    void put( const std::string &color, float emit, const char *text, ... )
    {
        char    buf[256];
        va_list va;
        va_start( va, text );
        vsnprintf( buf, sizeof( buf ), text, va );
        va_end( va );
        Line  l = lineOf( buf );
        float x = l.num( "x" ) * m_size, y = l.num( "y" ) * m_size, z = l.num( "z" ) * m_size;
        float c = std::cos( m_at.m_yaw * Deg ), s = std::sin( m_at.m_yaw * Deg );
        auto  set = [&]( const char *k, float v ) {
            char t[32];
            snprintf( t, sizeof( t ), "%.3f", v );
            l.m_kv[k] = t;
        };
        for ( const char *k : { "r", "r2", "rx", "ry", "rz", "len", "wid", "hgt", "w", "h", "d", "thick" } )
            if ( l.has( k ) ) set( k, l.num( k ) * m_size );
        set( "x", m_at.m_x + x * c - z * s );
        set( "y", m_at.m_y + y );
        set( "z", m_at.m_z + x * s + z * c );
        set( "rot", l.num( "rot" ) + m_at.m_yaw );
        l.m_kv["mirror"] = "0";
        l.m_kv["color"] = color;
        if ( emit > 0 ) set( "emit", emit );
        if ( m_kick ) l.m_kv["kick"] = std::to_string( m_kick );
        m_def.m_parts.push_back( l );
    }

    void gun( const GunLook &g, bool pair );
};

/** @brief One gun (or one of a pair) at the rig's place, about 12 long at size 1. */
void Rig::gun( const GunLook &g, bool pair )
{
    const int   st = g.m_step, kick = m_kick;
    const float glow = 0.3f + 0.06f * st;   // small lights in their own colour, not white ones
    auto        still = [&]() { m_kick = 0; };      // what is bolted to the hull
    auto        moves = [&]() { m_kick = kick; };   // what the shot throws back
    switch ( g.m_kind )
    {
    case GunE::PULSE:
        still();
        put( m_dark, 0, "box w=3.6 h=2.4 d=6.5 y=0.8 z=1 taper=0.25" );
        put( m_glow, glow, "box w=2.2 h=0.5 d=1.2 y=2.1 z=%g", 2.4 );
        moves();
        put( m_metal, 0, "gun r=%g len=13 y=1.1 z=-6", 1.15 + 0.12 * st );
        if ( st > 0 ) put( m_dark, 0, "box w=3.4 h=1.8 d=2 y=1.1 z=-4.4" );
        if ( st > 1 ) put( m_glow, glow, "ring r=1.6 thick=0.45 seg=8 pitch=90 y=1.1 z=-9.5" );
        break;
    case GunE::LASER:
        still();
        put( m_dark, 0, "hull len=9 wid=3.4 hgt=3.2 shape=box round=3 y=0.8 z=1.5" );
        moves();
        put( m_metal, 0, "gun r=%g len=15 y=1 z=-7", 0.85 + 0.1 * st );
        put( m_glow, 0.5f, "crystal r=%g len=4.4 y=1 z=-15", 1.0 + 0.2 * st );
        for ( int i = 0; i <= st; ++i ) put( m_glow, glow, "box w=2.2 h=0.5 d=0.9 y=2.3 z=%g", -0.6 + 1.9 * i );
        break;
    case GunE::ROTARY:
        still();
        put( m_dark, 0, "disc r=3.1 h=2.4 y=0.9 z=2.6" );
        put( m_metal, 0, "disc r=1.5 h=3 y=1.2 z=2.6" );
        moves();
        for ( int i = 0; i < 3 + ( st > 1 ? 2 : 0 ); ++i )
        {
            float x = ( i - ( st > 1 ? 2.0f : 1.0f ) ) * 1.15f;
            put( m_metal, 0, "gun r=0.62 len=13 x=%g y=%g z=-6", x, 1.5 - std::fabs( x ) * 0.25 );
        }
        put( m_dark, 0, "box w=%g h=2.4 d=1.6 y=1.1 z=-8.5", st > 1 ? 6.4 : 4.2 );
        put( m_glow, glow, "box w=%g h=0.6 d=0.8 y=2.3 z=-3.4", st > 1 ? 5.6 : 3.6 );
        break;
    case GunE::FAN:
    {
        still();
        put( m_dark, 0, "disc r=%g h=2 y=0.9", 3.2 + 0.4 * st );
        put( m_glow, glow, "disc r=1.4 h=2.7 y=0.9" );
        moves();
        int n = 3 + ( st > 0 ? 2 : 0 );
        for ( int i = 0; i < n; ++i )
        {
            float a = ( i - ( n - 1 ) * 0.5f ) * ( n == 3 ? 20.0f : 17.0f );
            put( m_metal, 0, "gun r=%g len=9 rot=%g x=%g y=1.2 z=%g", 0.95 + 0.08 * st, a, std::sin( a * Deg ) * 6.0, -std::cos( a * Deg ) * 6.0 );
        }
        break;
    }
    case GunE::FLAME:
        still();
        put( m_glow, 0, "hull len=9 wid=3.4 hgt=3.4 shape=cigar x=-2.4 y=0.9 z=3" );
        put( m_glow, 0, "hull len=9 wid=3.4 hgt=3.4 shape=cigar x=2.4 y=0.9 z=3" );
        put( m_metal, 0, "gun r=1 len=9 y=1 z=-4" );
        put( m_dark, 0, "cone r=%g r2=1 len=4.5 rot=180 y=1 z=-9", 2.3 + 0.35 * st );
        put( m_glow, 0.45f, "ring r=%g thick=0.5 pitch=90 y=1 z=-11", 1.9 + 0.35 * st );
        break;
    case GunE::LAUNCHER:
    {
        int n = 2 + st;
        still();
        put( m_dark, 0, "box w=%g h=3 d=9 y=1 z=1", n * 2.1 + 1.0 );
        put( m_metal, 0, "box w=%g h=0.6 d=2.2 y=2.7 z=3.4", n * 2.1 );
        moves();
        for ( int i = 0; i < n; ++i )
        {
            float x = ( i - ( n - 1 ) * 0.5f ) * 2.1f;
            put( m_metal, 0, "gun r=0.85 len=5 x=%g y=1.3 z=-3.2", x );
            put( m_glow, 0.25f, "spike r=0.8 len=3 seg=10 x=%g y=1.3 z=-6.6", x );
            put( m_glow, glow, "box w=1.2 h=0.4 d=0.8 x=%g y=2.6 z=-1.4", x );
        }
        break;
    }
    case GunE::COIL:
        still();
        put( m_dark, 0, "box w=4 h=2.4 d=5 y=0.8 z=2.5 taper=0.2" );
        put( m_metal, 0, "gun r=0.8 len=13 y=1.4 z=-5" );
        for ( int i = 0; i < 3 + st; ++i ) put( m_metal, 0, "ring r=%g thick=0.55 pitch=90 y=1.4 z=%g", 2.3 - 0.22 * i, -1.2 - 2.1 * i );
        put( m_glow, 0.5f, "sphere r=%g y=1.4 z=%g", 1.5 + 0.25 * st, -11.5 );
        break;
    case GunE::RAIL:
        still();
        put( m_dark, 0, "box w=5.4 h=2.6 d=7 y=0.9 z=3 taper=0.2" );
        moves();
        for ( int s : { -1, 1 } ) put( m_metal, 0, "box w=1.2 h=1.8 d=%g x=%g y=1.1 z=%g", 15.0 + 1.5 * st, s * 1.5, -6.5 - 0.7 * st );
        put( m_glow, 0.3f + 0.08f * st, "box w=1.1 h=0.6 d=%g y=1.1 z=%g", 14.0 + 1.5 * st, -6.2 - 0.7 * st );
        for ( int i = 0; i <= st; ++i ) put( m_dark, 0, "box w=4.8 h=2.2 d=1.1 y=1.1 z=%g", -3.5 - 3.6 * i );
        break;
    case GunE::LENS:
        still();
        put( m_dark, 0, "hull len=10 wid=6 hgt=4.4 shape=hex round=3 y=0.8 z=2" );
        put( m_metal, 0, "gun r=%g len=8 y=1.2 z=-4", 1.9 + 0.2 * st );
        put( m_glow, 0.55f, "sphere r=%g y=1.2 z=-9", 1.6 + 0.25 * st );
        put( m_metal, 0, "ring r=%g thick=0.55 pitch=90 y=1.2 z=-7.8", 2.3 + 0.25 * st );
        for ( int s : { -1, 1 } ) put( m_metal, 0, "spike r=0.7 len=6 x=%g y=1.2 z=-10 rot=%g", s * ( 2.4 + 0.25 * st ), -s * 14.0 );
        for ( int i = 0; i < st; ++i ) put( m_glow, glow, "box w=3.4 h=0.5 d=0.8 y=3 z=%g", 1.0 + 2.0 * i );
        break;
    case GunE::PLASMA:
        still();
        put( m_dark, 0, "hull len=10 wid=5 hgt=4.4 shape=cigar round=2.4 y=0.9 z=1.5" );
        for ( int i = 0; i < 2 + st; ++i ) put( m_glow, glow, "ring r=%g thick=0.5 pitch=90 y=0.9 z=%g", 2.35 - 0.1 * i, 3.4 - 2.0 * i );
        moves();
        put( m_metal, 0, "gun r=%g len=8 y=1 z=-6.5", 1.7 + 0.15 * st );
        put( m_glow, 0.4f, "ring r=%g thick=0.4 pitch=90 y=1 z=-10.2", 1.5 + 0.15 * st );
        break;
    case GunE::MORTAR:
        still();
        put( m_dark, 0, "disc r=3.4 h=2 y=0.6" );
        moves();
        put( m_metal, 0, "gun r=%g len=8 y=2 z=-2.6 pitch=16", 2.1 + 0.25 * st );
        put( m_glow, 0.4f, "ring r=%g thick=0.55 pitch=106 y=3.2 z=-6.4", 2.0 + 0.25 * st );
        break;
    case GunE::ORB:
        still();
        put( m_dark, 0, "disc r=3 h=1.6 y=0.4" );
        put( m_metal, 0, "ring r=%g thick=0.6 y=2.4", 3.4 + 0.3 * st );
        for ( int s : { -1, 1 } ) put( m_metal, 0, "spike r=0.7 len=5 x=%g y=2 z=-2.6 rot=%g", s * 2.6, -s * 24.0 );
        put( m_glow, 0.5f, "sphere r=%g y=2.6", 1.6 + 0.3 * st );
        break;
    case GunE::DISH:
        still();
        put( m_dark, 0, "box w=3.4 h=2.4 d=6 y=0.8 z=2 taper=0.25" );
        put( m_metal, 0, "gun r=0.9 len=9 y=1.2 z=-4" );
        moves();
        for ( int i = 0; i <= st; ++i )
        {
            double w = 4.2 + 0.9 * i, z = -5.0 - 2.4 * i;
            put( m_glow, glow, "plate pts=%g,%g;0,%g;%g,%g;%g,%g;0,%g;%g,%g thick=1 y=1.4", -w, z + 1.6, z - 0.4, w, z + 1.6, w * 0.86, z + 3.0, z + 1.0,
                 -w * 0.86, z + 3.0 );
        }
        break;
    }
    (void)pair;
    moves();
}

/** @brief The top of the hull at a place, looked for from it inwards and backwards when there is nothing. */
bool seat( const ModelMesh &bare, float &x, float &z, float zMost, float &y )
{
    for ( int in = 0; in < 6; ++in, x *= 0.82f )
        for ( float at = z; at <= zMost; at += 1.5f )
            if ( Forge::topAt( bare, x, at, y ) )
            {
                z = at;
                return true;
            }
    return false;
}

}   // namespace

std::string dressKey( const Player &p )
{
    if ( !p.m_ship ) return "";
    auto gun = []( const WeaponDef *w, int lv ) {
        if ( !w ) return std::string( "-" );
        GunLook g = lookOf( *w, lv );
        return w->m_name + ":" + std::to_string( g.m_step ) + std::to_string( g.m_barrels );
    };
    std::string k = p.m_ship->m_model + "|" + gun( p.m_front, p.m_load.m_frontLv ) + "|" + gun( p.m_rear, p.m_load.m_rearLv ) + "|";
    k += p.m_gen ? p.m_gen->m_name : "-";
    k += "|" + ( p.m_shieldDef ? p.m_shieldDef->m_name : std::string( "-" ) ) + "|" + ( p.m_special ? p.m_special->m_name : std::string( "-" ) );
    for ( const Sidekick &s : p.m_side ) k += "|" + ( s.m_def ? s.m_def->m_name : std::string( "-" ) );
    return k;
}

ModelDef dressHull( const ModelDef &hull, const ModelMesh &bare, const Player &p )
{
    ModelDef    d = hull;
    const float unit = 1.0f / std::max( hull.m_scale, 0.01f );   // the mesh is scaled, the lines are not
    d.m_name = hull.m_name;
    d.m_parts.clear();
    // The hull's reach, its colour, and where its own guns sit.
    float zNose = 0, zTail = 0, span = 0, gunX = 0, gunZ = 0;
    for ( int i = 0; bare.m_hasBase && i < bare.m_base.vertexCount; ++i )
    {
        const float *v = bare.m_base.vertices + i * 3;
        if ( std::fabs( v[0] ) < 4.0f )
        {
            zNose = std::min( zNose, v[2] );
            zTail = std::max( zTail, v[2] );
        }
        span = std::max( span, std::fabs( v[0] ) );
    }
    const float len = zTail - zNose;
    Color       body = { 150, 160, 172, 255 };
    bool        first = true;
    for ( const Line &l : hull.m_parts )
    {
        if ( l.m_key == "hull" && first )
        {
            body = l.color( "color", body );
            first = false;
        }
        if ( l.m_key == "gun" && p.m_front && l.num( "z" ) < 0 && l.str( "group", "base" ) == "base" )
        {
            // The real gun takes its place.
            if ( gunX == 0 && std::fabs( l.num( "x" ) ) > 1.0f && std::fabs( l.num( "x" ) ) < 9.0f )
            {
                gunX = std::fabs( l.num( "x" ) ) * hull.m_scale;
                gunZ = ( l.num( "z" ) + l.num( "len", 12 ) * 0.4f ) * hull.m_scale;
            }
            continue;
        }
        d.m_parts.push_back( l );
    }
    auto mount = [&]( const char *name ) -> const Line * {
        for ( const Line &m : hull.m_mounts )
            if ( m.m_key == name ) return &m;
        return nullptr;
    };
    // Guns stand out from the hull: light steel on a dark one.
    bool light = ( 0.3f * body.r + 0.59f * body.g + 0.11f * body.b ) < 90.0f;
    Rig  rig = { d, {}, 1.0f, 0, light ? "#949cab" : "#434a57", light ? "#5c6470" : "#282d36", "#80c8ff" };
    const float big = clampf( len / 42.0f, 0.8f, 1.25f );
    auto  sit = [&]( float x, float z, float yaw, float most ) {
        float ax = std::fabs( x ), y = 0;
        bool  ok = seat( bare, ax, z, most, y );
        rig.m_at = { ( x < 0 ? -ax : ax ) * unit, ( ok ? y - 0.3f : 2.0f ) * unit, z * unit, yaw };
    };

    // The front gun: one on the nose or a pair (and more between them) beside the canopy.
    if ( p.m_front )
    {
        GunLook g = lookOf( *p.m_front, p.m_load.m_frontLv );
        rig.m_glow = hexOf( g.m_color );
        rig.m_kick = 1;
        rig.m_size = big * unit * ( 0.76f + 0.07f * g.m_step );
        const Line *at = mount( "front" ), *mid = mount( "centre" );
        bool        rows = g.m_kind == GunE::PULSE || g.m_kind == GunE::LASER || g.m_kind == GunE::RAIL || g.m_kind == GunE::PLASMA ||
                    g.m_kind == GunE::MORTAR;
        int   n = rows ? std::min( g.m_barrels, g.m_kind == GunE::PULSE || g.m_kind == GunE::LASER ? 4 : 2 ) : 1;
        if ( g.m_kind == GunE::LAUNCHER || g.m_kind == GunE::FLAME ) n = 2;
        float x = at ? at->num( "x", 5 ) : gunX > 0 ? std::max( gunX, g.m_gap * 0.8f ) : clampf( g.m_gap, 4.0f, 8.0f );
        float z = at ? at->num( "z", -8 ) : gunX > 0 ? gunZ : zNose + len * 0.34f;
        if ( g.m_kind == GunE::LAUNCHER && !at ) x = std::max( x, span * 0.36f );
        for ( int i = 0; i < n; ++i )
        {
            bool middle = n % 2 == 1 && i == n / 2;
            if ( middle )
                sit( 0.0f, mid ? mid->num( "z", -14 ) : zNose + len * 0.17f, 0, 4 );
            else
            {
                float u = n == 1 ? 1.0f : ( i - ( n - 1 ) * 0.5f ) / ( ( n - 1 ) * 0.5f );   // -1 .. 1
                float k = std::fabs( u ) < 0.5f ? 0.42f : 1.0f;                             // the inner pair of four
                sit( ( u < 0 ? -1.0f : 1.0f ) * x * k, k < 1 ? z - len * 0.06f : z, 0, 8 );
            }
            rig.gun( g, n > 1 );
        }
    }
    // The rear gun: a pair on the aft deck, pointing where it fires.
    if ( p.m_rear )
    {
        GunLook g = lookOf( *p.m_rear, p.m_load.m_rearLv );
        rig.m_glow = hexOf( g.m_color );
        rig.m_kick = g.m_way == 1 ? 0 : 2;
        rig.m_size = big * unit * ( 0.66f + 0.07f * g.m_step );
        const Line *at = mount( "rear" );
        float       x = at ? at->num( "x", 5 ) : std::max( 4.5f, span * 0.27f ), z = at ? at->num( "z", 9 ) : zNose + len * 0.72f;
        bool        ball = g.m_kind == GunE::ORB || g.m_kind == GunE::COIL;
        for ( int s : { -1, 1 } )
        {
            float yaw = g.m_way == 1 ? s * 90.0f : ball ? s * 150.0f : 180.0f - s * 12.0f;
            sit( s * x, z, yaw, zTail );
            rig.gun( g, true );
        }
    }
    rig.m_kick = 0;
    rig.m_size = big * unit;
    // The sidekicks' brackets: a clamp near each wing's tip with a lamp in the sidekick's colour.
    for ( const Sidekick &s : p.m_side )
    {
        if ( !s.m_def ) continue;
        Color c = s.m_def->m_shots.empty() ? Color{ 140, 220, 255, 255 } : s.m_def->m_shots.front().m_p.color( "color", { 140, 220, 255, 255 } );
        rig.m_glow = hexOf( c );
        const Line *at = mount( "side" );
        float       x = at ? at->num( "x", 14 ) : span * 0.74f, z = at ? at->num( "z", 4 ) : 0.0f;
        sit( s.m_side < 0 ? -x : x, z, 0, zTail );
        rig.put( rig.m_dark, 0, "box w=2.2 h=1.8 d=6.4 y=0.5 taper=0.2" );
        rig.put( rig.m_metal, 0, "box w=4.4 h=0.9 d=1.3 x=%g y=0.9", s.m_side < 0 ? -1.6 : 1.6 );
        rig.put( rig.m_glow, 0.4f, "box w=0.9 h=0.5 d=3 y=1.6" );
    }
    // What a tier glows like (generator, shield, special): from cool blue to gold and violet.
    static const char *tiers[] = { "#58c8ff", "#60f0c0", "#a8ff70", "#ffd050", "#ff9050", "#e088ff" };
    auto tier = []( int t ) { return tiers[std::clamp( t, 1, 6 ) - 1]; };
    if ( p.m_gen )
    {
        // On the spine behind the canopy: a coil block, a bar of light for each step.
        const Line *at = mount( "gen" );
        int         t = p.m_gen->m_tier, bars = std::clamp( ( t + 2 ) / 2, 1, 3 );
        sit( at ? at->num( "x" ) : 0.0f, at ? at->num( "z", 5 ) : zNose + len * 0.62f, 0, zTail );
        rig.put( rig.m_dark, 0, "box w=%g h=2.2 d=%g y=0.5 taper=0.25", 3.6 + 0.3 * std::min( t, 5 ), 2.2 + 1.7 * bars );
        for ( int i = 0; i < bars; ++i ) rig.put( tier( t ), 0.32f, "box w=%g h=0.5 d=0.7 y=1.7 z=%g", 2.0 + 0.3 * std::min( t, 5 ), ( i - ( bars - 1 ) * 0.5 ) * 1.7 );
    }
    if ( p.m_shieldDef )
    {
        // Two emitters on the shoulders.
        const Line *at = mount( "shield" );
        int         t = p.m_shieldDef->m_tier;
        for ( int s : { -1, 1 } )
        {
            sit( s * ( at ? at->num( "x", 8 ) : span * 0.46f ), at ? at->num( "z", 2 ) : zNose + len * 0.5f, 0, zTail );
            rig.put( rig.m_metal, 0, "disc r=1.7 h=1 y=0.3" );
            rig.put( tier( t + 1 ), 0.34f, "dome r=%g y=0.6 surf=paint", 0.8 + 0.1 * std::min( t, 5 ) );
            if ( t >= 3 ) rig.put( rig.m_metal, 0, "ring r=1.9 thick=0.35 seg=8 y=0.8" );
        }
    }
    if ( p.m_special )
    {
        // Aft of the generator: a small module by its kind.
        const Line        *at = mount( "special" );
        const std::string &k = p.m_special->m_kind;
        int                t = p.m_special->m_tier;
        float x = at ? at->num( "x" ) : 0.0f, z = at ? at->num( "z", 11 ) : zNose + len * 0.8f, fin = 0, deck = 0;
        // Beside a fin on the spine, not on its edge.
        if ( !at && Forge::topAt( bare, 0.0f, z, fin ) && Forge::topAt( bare, -3.4f, z, deck ) && fin > deck + 2.0f ) x = -3.4f;
        sit( x, z, 0, zTail );
        rig.put( rig.m_dark, 0, "disc r=2.2 h=1.4 seg=8 y=0.3" );
        if ( k == "nova" || k == "mines" || k == "timeslow" ) rig.put( tier( t + 2 ), 0.4f, "sphere r=1.3 y=1.4" );
        else if ( k == "barrier" || k == "shield" || k == "magnet" ) rig.put( tier( t + 2 ), 0.38f, "ring r=1.5 thick=0.45 y=1.2" );
        else if ( k == "lance" ) rig.put( tier( t + 2 ), 0.45f, "crystal r=1.1 len=5 y=1.5" );
        else
            for ( int s : { -1, 1 } ) rig.put( tier( t + 2 ), 0.35f, "box w=0.9 h=0.9 d=2.6 x=%g y=1.2", s * 0.9 );
    }
    return d;
}

}   // namespace zenith
