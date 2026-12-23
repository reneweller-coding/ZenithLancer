/**
 * @file TerrainSky.cpp
 * @brief What lies out in deep space under the field (the space themes' "scene"): star clouds, pillars of dust, a
 *        ring from close above, two suns, a graveyard of ships, a comet's tail, bergs of ice, a whirl round a dark
 *        star, a world's edge, a web of crystal, a nebula full of lightning, a galaxy, the solar wind. Each is a piece
 *        of the sky's shader, on layers that pass at their own pace.
 * @author Rene Weller
 */
#include "TerrainMore.h"

namespace zenith
{

const char *SkySceneFs = R"(
vec2 rot2( vec2 p, float a ) { return vec2( p.x * cos( a ) + p.y * sin( a ), -p.x * sin( a ) + p.y * cos( a ) ); }
float lum3( vec3 c ) { return dot( c, vec3( 0.3, 0.59, 0.11 ) ); }
float sbox( vec2 p, vec2 b )
{
    vec2 d = abs( p ) - b;
    return length( max( d, 0.0 ) ) + min( max( d.x, d.y ), 0.0 );
}
vec2 near2( vec2 p, float jit, out vec2 id, out vec2 rel )
{
    vec2 ip = floor( p ), fp = p - ip;
    vec2 f = vec2( 8.0 );
    id = ip;
    rel = vec2( 0.0 );
    for ( int j = -1; j <= 1; ++j )
        for ( int i = -1; i <= 1; ++i )
        {
            vec2 g = vec2( float( i ), float( j ) );
            vec2 r = g + 0.5 + ( h22( ip + g ) - 0.5 ) * jit - fp;
            float d = dot( r, r );
            if ( d < f.x ) { f.y = f.x; f.x = d; id = ip + g; rel = -r; }
            else f.y = min( f.y, d );
        }
    return sqrt( f );
}
)";

namespace
{

// Star clouds with rifts of dust, globular clusters among them. form: how dense, clusters.
const char *ClusterFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 12000.0 );
    vec2 w = vec2( fbm3( p / 300.0 + 2.0 ), fbm3( p / 300.0 + 7.0 ) ) - 0.5;
    float cloud = smoothstep( 0.3, 0.75, fbm3( p / 340.0 + w * 1.6 ) ), rift = smoothstep( 0.46, 0.62, fbm3( p / 150.0 + w * 3.0 + 4.0 ) );
    float k = cloud * ( 1.0 - 0.85 * rift ) * form.x;
    col += mix( nebB, vec3( 1.0, 0.82, 0.62 ), 0.45 ) * k * 0.16;
    vec3 fineS = starLayer( p, 5.0, 0.3 + 0.7 * k, 0.4, 11.0 ) * 0.9 + starLayer( p * 1.37 + 40.0, 4.0, 0.25 + 0.7 * k, 0.33, 12.0 ) * 0.7;
    st += fineS * ( 0.25 + 1.5 * k );
    st *= 1.0 - 0.7 * rift * cloud;
    vec2 q = layer( 9000.0 ), c = floor( q / 330.0 );
    for ( int i = 0; i < 2; ++i )
    {
        vec2 cc = c + vec2( float( i ), 0.0 ), h = h22( cc + 5.0 );
        if ( h12( cc + 9.0 ) > form.y ) continue;
        vec2 d = q - ( cc + 0.2 + 0.6 * h ) * 330.0;
        float r = length( d ) / ( 34.0 + 40.0 * h.x ), g = exp( -r * r * 2.2 );
        vec3 tint = mix( vec3( 1.0, 0.85, 0.65 ), vec3( 0.7, 0.85, 1.0 ), h.y );
        col += tint * ( exp( -r * 3.4 ) * 0.34 + g * 0.05 );
        st += ( starLayer( q * 1.9, 5.0, 0.9, 0.5, 21.0 ) + starLayer( q * 2.6 + 9.0, 5.0, 0.8, 0.5, 22.0 ) ) * g * tint * 1.3;
    }
}
)";

// Pillars of dust before a glowing haze, their edges lit. form: how many, how bright the rims.
const char *PillarsFs = R"(
float dustAt( vec2 p )
{
    vec2 w = vec2( fbm3( p / 210.0 + 3.0 ), fbm3( p / 210.0 + 8.0 ) ) - 0.5;
    float body = fbm3( vec2( p.x / 105.0 + w.x * 1.1, p.y / 460.0 + w.y * 0.6 ) );
    return body + 0.2 * ( fbm3( p / 58.0 + w * 2.0 ) - 0.5 ) + 0.05 * ( vn( p / 14.0 ) - 0.5 );
}
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 3600.0 );
    float glowK = smoothstep( 0.25, 0.8, fbm3( p / 520.0 + 15.0 ) );
    col += mix( nebB, glowA, 0.45 ) * glowK * 0.14;
    float th = 0.6 - 0.14 * form.x, d = dustAt( p ), body = smoothstep( th, th + 0.045, d );
    vec2 L = normalize( vec2( 0.55, 0.85 ) );
    float lit = dustAt( p + L * 13.0 );
    float edge = clamp( ( d - lit ) * 7.0, 0.0, 1.0 ) * smoothstep( th - 0.02, th + 0.03, d ) * ( 1.0 - smoothstep( th + 0.04, th + 0.2, d ) );
    vec3 dust = skyCol * 0.4 + mix( nebA, vec3( 0.09, 0.055, 0.04 ), 0.6 ) * ( 0.12 + 0.5 * smoothstep( th, th + 0.3, d ) * vn( p / 23.0 ) );
    col = mix( col, dust, body * 0.94 );
    col += mix( glowA, vec3( 1.0, 0.85, 0.7 ), 0.25 ) * edge * 0.5 * form.y;
    // Young stars in the tips.
    st *= 1.0 - body;
    st += starLayer( p, 74.0, 0.3 * edge * 4.0, 1.5, 31.0 ) * mix( vec3( 1.0 ), glowA, 0.4 ) * 1.4;
}
)";

// A ring from close above: thousands of bands, gaps, the shadow of its world across them. form: how much of the view, how bright.
const char *RingsFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 30000.0 ), c = vec2( -760.0 - 300.0 * form.x, 260.0 );
    vec2 q = p - c;
    float r = length( q * vec2( 1.0, 0.82 ) );
    float inner = 640.0, outer = 1210.0, u = ( r - inner ) / ( outer - inner );
    if ( u < 0.0 || u > 1.02 ) return;
    float b = vn( vec2( r / 44.0, 0.5 ) ) * 0.5 + vn( vec2( r / 13.0, 3.5 ) ) * 0.3 + vn( vec2( r / 4.2, 7.5 ) ) * 0.2;
    float dens = smoothstep( 0.24, 0.62, b ) * smoothstep( 0.0, 0.03, u ) * ( 1.0 - smoothstep( 0.99, 1.01, u ) );
    dens *= 1.0 - 0.93 * smoothstep( 0.54, 0.555, u ) * ( 1.0 - smoothstep( 0.6, 0.615, u ) );
    dens *= 1.0 - 0.85 * smoothstep( 0.835, 0.84, u ) * ( 1.0 - smoothstep( 0.85, 0.855, u ) );
    vec3 tint = mix( planetCol * 0.65, mix( glowB, vec3( 0.8, 0.76, 0.7 ), 0.6 ), vn( vec2( r / 90.0, 11.5 ) ) );
    // Its world's shadow lies over a part of it.
    float shade = 1.0 - 0.82 * smoothstep( 0.0, 40.0, 130.0 - abs( q.y + 0.24 * q.x - 210.0 ) );
    // Close by it is made of single blocks.
    vec2 g = layer( 7000.0 );
    float grit = 0.72 + 0.5 * h12( floor( g / 2.4 ) ) * vn( g / 9.0 );
    vec3 ring = tint * ( 0.1 + 0.36 * b ) * grit * shade * ( 0.4 + 0.75 * form.y );
    col = mix( col, ring, dens * 0.9 );
    st *= 1.0 - 0.9 * dens;
    st += vec3( 1.0, 0.95, 0.88 ) * step( 0.988, h12( floor( g / 3.0 ) ) ) * dens * shade * ( 0.15 + 0.4 * step( 0.6, sin( time * 2.0 + h12( floor( g / 3.0 ) + 3.0 ) * 40.0 ) ) );
    // Moonlets that comb waves into the edges of the gaps.
    vec2 mo = vec2( 1.0, 0.0 ) * ( inner + 0.578 * ( outer - inner ) );
    float md = length( vec2( r - mo.x, q.y - 40.0 ) );
    col = mix( col, vec3( 0.42, 0.39, 0.36 ) * smoothstep( 6.0, -2.0, md + ( q.y - 40.0 ) * 0.6 ), 1.0 - smoothstep( 4.2, 5.2, md ) );
}
)";

// Two suns, matter falling from the one into a disc round the other. form: where they stand, how bright.
const char *BinaryFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 90000.0 ) - vec2( mix( -190.0, 190.0, form.x ), 90.0 );
    float a = 0.5 + time * 0.012;
    vec2 A = vec2( cos( a ), sin( a ) * 0.62 ) * 118.0, B = -A * 1.25;
    float bright = 0.4 + 0.6 * form.y;
    // The large one: a red giant pulled out of shape towards the other.
    vec2 da = p - A, dir = normalize( B - A );
    float along = dot( da, dir ), side = dot( da, vec2( -dir.y, dir.x ) );
    float R = 86.0 * ( 1.0 + 0.24 * smoothstep( 0.2, 1.0, along / max( length( da ), 1.0 ) ) ), r = length( da ) / R;
    float gran = fbm3( da / 15.0 + time * 0.02 ) * 0.6 + fbm3( da / 41.0 - time * 0.01 ) * 0.6;
    vec3 sunA = glowA * ( 0.22 + 0.45 * gran ) * ( 0.35 + 0.65 * sqrt( max( 0.0, 1.0 - r * r ) ) );
    float disc = 1.0 - smoothstep( 0.985, 1.01, r );
    col = mix( col, sunA * bright, disc );
    st *= 1.0 - disc;
    col += glowA * exp( -max( r - 1.0, 0.0 ) * 5.0 ) * ( 1.0 - disc ) * 0.2 * bright;
    // The stream, and the disc it winds itself into.
    vec2 db = p - B;
    float rb = length( db * vec2( 1.0, 1.7 ) ), an = atan( db.y * 1.7, db.x );
    float spir = fbm3( vec2( an * 2.0 + rb / 21.0 - time * 0.5, rb / 13.0 ) ) ;
    float dk = smoothstep( 15.0, 26.0, rb ) * ( 1.0 - smoothstep( 52.0, 92.0, rb ) );
    col += mix( glowA, glowB, smoothstep( 80.0, 20.0, rb ) ) * dk * ( 0.08 + 0.55 * spir * spir ) * bright;
    float t = clamp( along / length( B - A ), 0.0, 1.0 ), bend = side - 26.0 * sin( t * 3.0 );
    float str = exp( -bend * bend / ( 14.0 + 60.0 * ( 1.0 - t ) ) ) * step( 60.0, along ) * step( along, length( B - A ) - 25.0 );
    col += mix( glowA, glowB, t ) * str * ( 0.18 + 0.3 * vn( vec2( along / 13.0 - time * 1.4, side / 5.0 ) ) ) * bright;
    float s = length( db );
    col += glowB * ( exp( -s * s / 40.0 ) * 1.1 + exp( -s / 24.0 ) * 0.22 ) * bright;
    col += glowB * ( exp( -abs( db.y ) / 1.1 ) * exp( -abs( db.x ) / 70.0 ) + exp( -abs( db.x ) / 1.1 ) * exp( -abs( db.y ) / 45.0 ) ) * 0.2 * bright;
}
)";

// A graveyard: hulks at three depths, dead, a lamp still burning in one or two. form: how many, how large.
const char *GravesFs = R"(
// A hull along x, length 2: cut off, holed; the inside is below 0.
float hulk( vec2 q, float k )
{
    float w = 0.17 + 0.09 * k;
    float d = max( abs( q.y ) - w * ( 1.0 - 0.55 * smoothstep( 0.2, 1.0, abs( q.x + 0.1 ) ) ), abs( q.x ) - 1.0 );
    d = min( d, sbox( q - vec2( -0.55, 0.0 ), vec2( 0.2, w * 1.55 ) ) );                          // engines
    d = min( d, sbox( q - vec2( 0.12, w * ( k < 0.5 ? 1.1 : -1.1 ) ), vec2( 0.17, 0.05 ) ) );       // a tower
    d = max( d, -( vn( q * 5.0 + k * 30.0 ) - 0.66 ) * 0.9 );                                      // bites
    float br = q.x - ( k - 0.5 ) * 0.9 + 0.16 * ( vn( vec2( q.y * 13.0, k * 9.0 ) ) - 0.5 );         // broken in two
    return max( d, 0.035 - abs( br ) );
}
void scene( inout vec3 col, inout vec3 st )
{
    vec3 L = normalize( vec3( 0.6, 0.5, 0.5 ) );
    for ( int i = 0; i < 3; ++i )
    {
        float dep = i == 0 ? 7500.0 : i == 1 ? 3300.0 : 1300.0, C = i == 0 ? 130.0 : i == 1 ? 260.0 : 470.0, fade = i == 0 ? 0.4 : i == 1 ? 0.7 : 1.0;
        vec2 p = layer( dep ) + float( i ) * 71.0, c = floor( p / C ), h = h22( c + 3.0 );
        float k = h12( c + 17.0 );
        if ( k > form.x * ( i == 2 ? 0.7 : 0.95 ) ) continue;
        float S = C * ( 0.3 + 0.16 * h.x ) * ( 0.75 + 0.45 * form.y );
        vec2 q = rot2( p - ( c + 0.5 + ( h - 0.5 ) * 0.2 ) * C, h.y * 6.28 + time * 0.012 * ( k - 0.3 ) ) / S;
        float kk = fract( k * 13.7 ), d = hulk( q, kk ), px = 1.2 / S;
        float in1 = 1.0 - smoothstep( -px, px, d );
        if ( in1 <= 0.0 ) continue;
        vec2 pl = floor( q * vec2( 13.0, 22.0 ) );
        vec3 hullC = mix( nebA, vec3( 0.52, 0.54, 0.6 ), 0.8 ) * ( 0.5 + 0.5 * h12( pl + kk * 50.0 ) );
        float round1 = clamp( 1.0 - abs( q.y ) / 0.26, 0.0, 1.0 ), lit = clamp( 0.35 + 0.9 * rot2( vec2( L.x, L.y ), -h.y * 6.28 ).y * q.y / 0.2, 0.05, 1.0 );
        float rib = step( 0.62, vn( q * 7.0 + kk * 20.0 ) ) * step( 0.5, fract( q.x * 21.0 ) );
        vec3 body = hullC * ( 0.3 + 0.7 * round1 ) * ( 0.12 + 1.5 * lit ) * mix( 1.0, 0.3, rib );
        body += vec3( 0.5, 0.52, 0.56 ) * smoothstep( 0.03, 0.0, -d ) * lit * 0.6;
        float lamp = 1.0 - smoothstep( 0.0, 2.6 / S, length( q - vec2( -0.3 + 0.5 * kk, 0.05 ) ) );
        body += glowA * lamp * step( 0.55, kk ) * step( 0.4, fract( time * 0.33 + kk * 9.0 ) ) * 1.3;
        col = mix( col, mix( skyCol, body, fade ), in1 );
        st *= 1.0 - in1;
    }
}
)";

// A comet's tail across the way, streaming. form: how broad, how bright.
const char *CometFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 26000.0 ), h = vec2( 215.0, 235.0 );
    vec2 q = rot2( p - h, 0.93 );
    q.x = -q.x;                          // along the tail
    float x = max( q.x, 0.0 ), W = 13.0 + ( 0.16 + 0.24 * form.x ) * x, v = q.y / W;
    // Two tails: the dust's broad and bent, the gas's straight and blue.
    float vb = ( q.y + x * x * 0.00042 ) / W;
    float fil = vn( vec2( x / 210.0 - time * 0.16, v * 7.0 ) ) * 0.5 + vn( vec2( x / 95.0 - time * 0.3, v * 19.0 ) ) * 0.32 + vn( vec2( x / 40.0 - time * 0.5, v * 43.0 ) ) * 0.18;
    float on = step( 0.0, q.x );
    float dust = exp( -vb * vb * 1.7 ) * exp( -x / 900.0 ) * on, gas = exp( -v * v * 9.0 ) * exp( -x / 700.0 ) * on;
    float br = 0.35 + 0.65 * form.y;
    col += mix( glowB, vec3( 0.95, 0.88, 0.75 ), 0.5 ) * dust * ( 0.04 + 0.22 * fil * fil * 1.6 ) * br;
    col += glowA * gas * ( 0.03 + 0.5 * pow( fil, 3.0 ) * 1.8 ) * br;
    float d = length( ( p - h ) );
    col += mix( glowA, vec3( 1.0 ), 0.5 ) * ( exp( -d * d / 130.0 ) * 0.7 + exp( -d / 34.0 ) * 0.22 ) * br;
    col = mix( col, vec3( 0.06, 0.06, 0.07 ), 1.0 - smoothstep( 4.0, 5.5, length( rot2( p - h, 0.4 ) * vec2( 1.0, 1.5 ) ) ) );
    // Grains torn from it pass nearer.
    vec2 g = layer( 1500.0 ) + vec2( time * 13.0, time * 21.0 ), gc = floor( g / 26.0 ), gf = rot2( g - ( gc + 0.2 + 0.6 * h22( gc + 5.0 ) ) * 26.0, 0.93 );
    st += glowA * step( h12( gc ), 0.3 ) * exp( -gf.y * gf.y / 0.5 - gf.x * gf.x / 26.0 ) * 0.35;
}
)";

// Bergs of ice, near and far, light in their depths. form: how many, how clear.
const char *BergsFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    for ( int i = 0; i < 3; ++i )
    {
        float dep = i == 0 ? 6500.0 : i == 1 ? 2700.0 : 1000.0, C = i == 0 ? 66.0 : i == 1 ? 130.0 : 252.0, fade = i == 0 ? 0.35 : i == 1 ? 0.65 : 1.0;
        vec2 p = layer( dep ) + float( i ) * 37.0, c = floor( p / C ), h = h22( c + 11.0 );
        float k = h12( c + 29.0 );
        if ( k > form.x * ( i == 2 ? 0.5 : 0.85 ) ) continue;
        float R = C * ( 0.16 + 0.17 * h.x );
        vec2 q = rot2( p - ( c + 0.5 + ( h - 0.5 ) * 0.36 ) * C, h.y * 6.28 + time * 0.02 * ( k - 0.25 ) );
        // An outline of straight cuts.
        float d = length( q ) - R;
        for ( int j = 0; j < 6; ++j )
        {
            float a = 1.05 * float( j ) + 0.9 * h12( c + float( j ) * 3.0 );
            d = max( d, dot( q, vec2( cos( a ), sin( a ) ) ) - R * ( 0.62 + 0.3 * h12( c * 3.0 + float( j ) ) ) );
        }
        float in1 = 1.0 - smoothstep( -0.8, 0.6, d );
        if ( in1 <= 0.0 ) continue;
        vec2 id, rel, f = near2( q / ( R * 0.62 ) + k * 30.0, 0.95, id, rel );
        vec2 t = h22( id + 7.0 + k * 9.0 ) - 0.5;
        float face = clamp( 0.45 + dot( rot2( t, -h.y * 6.28 ), vec2( 0.5, 0.86 ) ) * 1.3, 0.0, 1.0 );
        vec3 ice = mix( nebA * 0.5 + vec3( 0.02, 0.04, 0.06 ), mix( nebB, vec3( 0.75, 0.88, 0.95 ), 0.6 ), face * face * 0.75 );
        ice += vec3( 0.8, 0.92, 1.0 ) * ( 1.0 - smoothstep( 0.0, 0.05, f.y - f.x ) ) * 0.12;
        ice += glowA * form.y * exp( d / ( R * 0.3 ) ) * 0.1 + glowA * form.y * ( 1.0 - smoothstep( 0.0, 0.7, length( q ) / R ) ) * 0.16;
        float crack = 1.0 - smoothstep( 0.01, 0.035, abs( vn( q / R * 2.3 + k * 20.0 ) - 0.5 ) );
        ice = mix( ice, ice * 1.8 + 0.03, crack * 0.4 );
        float glint = step( 0.8, face ) * smoothstep( 0.75, 1.0, sin( time * 0.7 + k * 40.0 + t.x * 9.0 ) );
        ice += vec3( 0.7, 0.85, 1.0 ) * glint * 0.22;
        col = mix( col, mix( skyCol + nebB * 0.05, ice, fade ), in1 );
        st *= 1.0 - in1;
    }
}
)";

// A whirl: light running down into a dark star. form: how far to the side, how bright, how many arms.
const char *VortexFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 60000.0 ) - vec2( mix( -230.0, 230.0, form.x ), 60.0 );
    vec2 q = rot2( p, 0.5 ) * vec2( 1.0, 1.55 );
    float r = length( q ), a = atan( q.y, q.x ), br = 0.35 + 0.65 * form.y, N = 2.0 + floor( form.z * 3.0 );
    float w = log( r + 9.0 ) * 3.1 - time * 0.16;
    float arms = 0.5 + 0.5 * sin( a * N + w * N );
    float n = fbm3( vec2( cos( a + w * 0.8 ), sin( a + w * 0.8 ) ) * ( 2.0 + r / 60.0 ) + 5.0 );
    float fine = vn( vec2( ( a + w ) * 9.0 / 6.2831853 * 6.0, r / 9.0 ) );
    float fall = smoothstep( 24.0, 60.0, r ) * exp( -r / 210.0 );
    vec3 c = mix( glowA, nebB, smoothstep( 60.0, 330.0, r ) );
    col += c * fall * ( pow( arms, 2.5 ) * 0.5 + 0.12 ) * ( 0.35 + 0.9 * n ) * ( 0.65 + 0.5 * fine ) * br * 1.25;
    // The dark, and the ring of light bent round it.
    float hole = 1.0 - smoothstep( 27.0, 33.0, r );
    col *= 1.0 - hole;
    st *= ( 1.0 - hole ) * ( 1.0 - 0.6 * fall );
    float ring = exp( -pow( ( length( p ) - 33.0 ) / 3.0, 2.0 ) );
    col += mix( glowA, vec3( 1.0, 0.95, 0.9 ), 0.55 ) * ring * ( 0.45 + 0.35 * sin( a - time * 0.4 ) ) * br;
    // Jets along the axis.
    vec2 j = rot2( p, 0.5 );
    col += glowB * exp( -abs( j.x ) / ( 2.0 + abs( j.y ) * 0.035 ) ) * exp( -abs( j.y ) / 190.0 ) * step( 30.0, abs( j.y ) ) * 0.3 * br * ( 0.7 + 0.5 * vn( vec2( j.y / 21.0 - sign( j.y ) * time * 1.5, 3.0 ) ) );
}
)";

// A world's edge under the flight. form: which side (0 left, 1 right), what it is (0 sea and cloud, 0.33 bare rock,
// 0.66 night with lights, 1 a giant's bands), how much of it.
const char *LimbFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    float R = 1150.0, sd = form.x < 0.5 ? -1.0 : 1.0;
    vec2 p = layer( 26000.0 ), c = vec2( sd * ( R + 160.0 - 420.0 * form.z ), 330.0 );
    vec2 q = p - c;
    float l = length( q ), r = l / R, disc = 1.0 - smoothstep( R - 0.8, R + 0.8, l );
    vec3 L = normalize( vec3( -sd * 0.75, 0.45, 0.35 ) ), n = vec3( q / R, sqrt( max( 0.0, 1.0 - r * r ) ) );
    float ndl = dot( n, L );
    // The surface turns away under us slowly; near the edge it is seen at a slant.
    vec2 u = q / ( 0.35 + 0.65 * n.z ) + vec2( time * 0.8, 0.0 );
    vec3 surf;
    float lights = 0.0;
    if ( form.y < 0.2 )
    {
        float land = smoothstep( 0.52, 0.56, fbm3( u / 210.0 + 4.0 ) + 0.12 * ( fbm3( u / 40.0 ) - 0.5 ) );
        vec3 sea = mix( planetCol * 0.35, planetCol * 0.6, fbm3( u / 90.0 + 9.0 ) );
        surf = mix( sea, mix( glowB * 0.4, vec3( 0.3, 0.27, 0.2 ), fbm3( u / 37.0 ) ), land );
        vec2 w = vec2( fbm3( u / 170.0 + 1.0 ), fbm3( u / 170.0 + 6.0 ) ) - 0.5;
        float cl = smoothstep( 0.44, 0.74, fbm3( u / 120.0 + w * 2.4 + vec2( time * 0.004, 0.0 ) ) + 0.2 * ( fbm3( u / 19.0 + w * 3.0 ) - 0.5 ) );
        float cs = smoothstep( 0.44, 0.74, fbm3( ( u + 7.0 ) / 120.0 + w * 2.4 + vec2( time * 0.004, 0.0 ) ) );
        surf = mix( surf * ( 1.0 - 0.45 * cs ), vec3( 0.44, 0.48, 0.53 ), cl * 0.85 );
    }
    else if ( form.y < 0.5 )
    {
        surf = planetCol * ( 0.4 + 0.75 * fbm3( u / 130.0 ) ) * ( 0.8 + 0.4 * fbm3( u / 23.0 + 5.0 ) );
        for ( int i = 0; i < 2; ++i )
        {
            float C = i == 0 ? 96.0 : 41.0;
            vec2 cc = floor( u / C ), h = h22( cc + 3.0 + float( i ) * 20.0 ), d = u - ( cc + 0.3 + 0.4 * h ) * C;
            float rr = C * ( 0.1 + 0.2 * h12( cc + 8.0 ) ), x = length( d ) / rr;
            if ( x < 1.25 ) surf *= 1.0 + ( x < 1.0 ? -0.3 + 0.55 * dot( d / rr, vec2( sd * 0.8, -0.5 ) ) : 0.35 * ( 1.25 - x ) / 0.25 );
        }
        float rift = glowThread( fbm3( u / 160.0 + 14.0 ), 40.0 );
        surf = mix( surf, glowA * 0.4, rift * 0.5 );
        lights = rift * 0.2;
    }
    else if ( form.y < 0.85 )
    {
        float land = smoothstep( 0.46, 0.52, fbm3( u / 190.0 + 4.0 ) );
        surf = mix( planetCol * 0.12, planetCol * 0.3, land ) * ( 0.7 + 0.5 * fbm3( u / 30.0 ) );
        float city = smoothstep( 0.5, 0.75, fbm3( u / 62.0 + 21.0 ) ) * land;
        vec2 g = floor( u / 3.2 );
        lights = city * step( 0.45, h12( g ) ) * ( 0.4 + 0.6 * h12( g + 5.0 ) ) + land * ( 1.0 - smoothstep( 0.005, 0.02, abs( fbm3( u / 75.0 + 33.0 ) - 0.5 ) ) ) * 0.35;
    }
    else
    {
        float la = q.y * 0.94 + q.x * 0.3, tw = fbm3( u / 90.0 ) - 0.5;
        float b = fbm3( vec2( la / 60.0 + tw * 0.6, u.x / 420.0 ) );
        surf = mix( planetCol * 0.45, mix( planetCol, glowB, 0.4 ), smoothstep( 0.25, 0.75, b ) ) * ( 0.75 + 0.5 * vn( vec2( la / 9.0 + tw * 4.0, 2.5 ) ) );
    }
    float day = smoothstep( -0.12, 0.5, ndl );
    vec3 pc = surf * ( 0.03 + 0.62 * day );
    vec3 air = mix( nebB, vec3( 0.45, 0.65, 1.0 ), form.y < 0.2 ? 0.5 : 0.0 );
    pc += mix( glowA, vec3( 1.0, 0.8, 0.5 ), 0.4 ) * lights * ( 1.0 - 0.8 * day ) * 0.75;
    pc += air * pow( 1.0 - n.z, 3.0 ) * ( 0.12 + 0.55 * day );
    col = mix( col, pc, disc );
    st *= 1.0 - disc;
    float out1 = max( l - R, 0.0 ), sun = smoothstep( -0.35, 0.6, ndl );
    col += air * ( exp( -out1 / 7.0 ) * 0.5 + exp( -out1 / 34.0 ) * 0.14 ) * ( 1.0 - disc ) * ( 0.15 + 0.85 * sun );
}
)";

// A web of crystal grown through the dark: threads from knot to knot on two layers. form: how dense, light, thickness.
const char *WebFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    for ( int i = 0; i < 2; ++i )
    {
        float dep = i == 0 ? 5200.0 : 1500.0, C = ( i == 0 ? 92.0 : 210.0 ) * ( 1.35 - 0.7 * form.x ), fade = i == 0 ? 0.4 : 1.0;
        vec2 p = layer( dep ) + float( i ) * 59.0, id, rel;
        vec2 w = ( vec2( vn( p / 70.0 ), vn( p / 70.0 + 5.0 ) ) - 0.5 ) * 9.0;
        vec2 f = near2( ( p + w ) / C, 0.9, id, rel );
        float e = ( f.y - f.x ) * C * 0.55, T = ( 1.1 + 3.4 * form.z ) * ( i == 0 ? 0.6 : 1.0 ) * ( 0.6 + 0.8 * vn( p / 31.0 ) );
        float th = 1.0 - smoothstep( T, T + 1.0, e );
        // Facets along the thread, beads of light under way in it.
        float fac = 0.35 + 0.65 * step( 0.5, fract( ( p.x + p.y * 0.6 ) / 9.0 + 0.5 * step( T * 0.4, e ) ) );
        vec3 c = mix( nebA * 0.7, mix( nebB, glowB, 0.4 ), fac ) * 0.55;
        float run = smoothstep( 0.86, 1.0, sin( ( p.x * 0.7 + p.y ) / 27.0 - time * 1.3 + h12( id ) * 6.28 ) );
        c += glowA * run * ( 1.0 - e / ( T + 1.0 ) ) * form.y * 0.9;
        col = mix( col, mix( skyCol, c, fade ), th );
        st *= 1.0 - th;
        col += glowA * exp( -max( e - T, 0.0 ) / ( 5.0 + 6.0 * form.y ) ) * 0.055 * form.y * fade;
        // Knots where three threads meet.
        float kn = smoothstep( 0.62, 0.74, f.x );
        col += mix( glowA, glowB, h12( id + 4.0 ) ) * kn * th * ( 0.3 + 0.25 * sin( time * 0.9 + h12( id ) * 30.0 ) ) * form.y * fade;
    }
}
)";

// A nebula in a storm: billows lit from inside by lightning. form: how thick, how often.
const char *ThunderFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 2300.0 );
    vec2 w = vec2( fbm3( p / 180.0 + time * 0.006 ), fbm3( p / 180.0 + 6.0 ) ) - 0.5;
    float d = fbm3( p / 230.0 + w * 2.0 ), b = fbm3( p / 57.0 + w * 3.0 + 3.0 );
    float thick = smoothstep( 0.62 - 0.35 * form.x, 0.85 - 0.25 * form.x, d + 0.35 * ( b - 0.5 ) );
    float lit = clamp( ( fbm3( ( p + vec2( 9.0, 15.0 ) ) / 57.0 + w * 3.0 + 3.0 ) - b ) * -3.0 + 0.45, 0.0, 1.0 );
    vec3 c = mix( nebA * 0.35, mix( nebA, nebB, b ), lit * 0.8 );
    col = mix( col, c * 0.62, thick * 0.92 );
    st *= 1.0 - 0.95 * thick;
    for ( int i = 0; i < 3; ++i )
    {
        float t = time * 0.55 + float( i ) * 0.37, n = floor( t ), f = fract( t );
        vec2 h = h22( vec2( n, float( i ) * 7.0 ) );
        if ( h12( vec2( n, float( i ) + 40.0 ) ) > form.y ) continue;
        vec2 o = vec2( ( h.x - 0.5 ) * 900.0, layer( 2300.0 ).y - p.y + scroll * 0.41 + ( h.y - 0.5 ) * 640.0 );
        float env = exp( -f * 9.0 ) * ( 0.6 + 0.4 * sin( f * 90.0 ) ), r = length( p - o );
        col += mix( glowA, vec3( 0.8, 0.85, 1.0 ), 0.35 ) * env * exp( -r * r / 16000.0 ) * ( 0.12 + 0.75 * thick * b );
        // The bolt itself, crooked.
        vec2 q = rot2( p - o, h.x * 6.28 );
        float y = q.y - 26.0 * ( vn( vec2( q.x / 26.0, n ) ) - 0.5 ) - 9.0 * ( vn( vec2( q.x / 7.0, n + 5.0 ) ) - 0.5 );
        col += mix( glowA, vec3( 1.0 ), 0.5 ) * env * exp( -abs( y ) / 1.1 ) * ( 1.0 - smoothstep( 40.0, 110.0, abs( q.x ) ) ) * 0.8;
    }
}
)";

// A galaxy seen aslant. form: where, how large, how bright.
const char *GalaxyFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 p = layer( 200000.0 ) - vec2( mix( -170.0, 170.0, form.x ), 70.0 );
    vec2 q = rot2( p, -0.6 ) * vec2( 1.0, 2.1 );
    float S = 0.6 + 0.8 * form.y, r = length( q ) / S, a = atan( q.y, q.x ), br = 0.4 + 0.6 * form.z;
    float w = log( r + 6.0 ) * 3.6 - time * 0.004;
    vec2 n = q / S / 34.0;
    float arm = pow( 0.5 + 0.5 * cos( 2.0 * ( a - w ) ), 1.6 ), arm2 = pow( 0.5 + 0.5 * cos( 2.0 * ( a - w ) - 0.9 ), 5.0 );
    float cloud = fbm3( n * 1.7 + 3.0 ), disk = exp( -r / 78.0 );
    float light = disk * ( 0.15 + 0.95 * arm * ( 0.45 + cloud ) );
    float dust = arm2 * smoothstep( 0.42, 0.65, fbm3( n * 3.0 + 9.0 ) ) * smoothstep( 14.0, 40.0, r );
    vec3 tint = mix( vec3( 1.0, 0.84, 0.62 ), mix( nebB, vec3( 0.65, 0.78, 1.0 ), 0.6 ), smoothstep( 20.0, 110.0, r ) );
    col += tint * light * ( 1.0 - 0.75 * dust ) * 0.36 * br;
    col += glowA * step( 0.93, h12( floor( q / 5.0 ) ) ) * arm * disk * ( 1.0 - smoothstep( 0.0, 2.2, length( mod( q, 5.0 ) - 2.5 ) ) ) * 0.5 * br;
    col += vec3( 1.0, 0.88, 0.7 ) * ( exp( -r * r / 260.0 ) * 0.5 + exp( -r / 22.0 ) * 0.2 ) * br;
    st += starLayer( p * 2.0, 4.0, clamp( disk * arm * 1.6, 0.0, 1.0 ), 0.4, 61.0 ) * 0.7 * br;
}
)";

// The solar wind: the sun's edge ahead, streamers of its breath, petals riding on it. form: how strong, petals.
const char *WindFs = R"(
void scene( inout vec3 col, inout vec3 st )
{
    vec2 v = layer( 90000.0 ) - vec2( 60.0, 900.0 );
    float r = length( v ), a = atan( v.x, -v.y );
    // The corona's rays reach down the whole view.
    float ray = vn( vec2( a * 23.0, time * 0.03 ) ) * 0.45 + vn( vec2( a * 61.0, 4.0 + time * 0.05 ) ) * 0.33 + vn( vec2( a * 140.0, 9.0 ) ) * 0.22;
    float near1 = exp( -max( r - 520.0, 0.0 ) / 210.0 );
    col += mix( glowA, vec3( 1.0, 0.85, 0.6 ), 0.3 ) * near1 * ( 0.12 + 0.5 * ray * ray ) * ( 0.35 + 0.65 * form.x );
    float pro = exp( -pow( ( r - 540.0 - 24.0 * sin( a * 31.0 ) ) / 5.0, 2.0 ) ) * smoothstep( 0.55, 0.7, vn( vec2( a * 17.0, 2.0 ) ) );
    col += glowA * pro * 0.45;
    // Gusts: long threads blowing past on three layers.
    for ( int i = 0; i < 3; ++i )
    {
        vec2 p = layer( i == 0 ? 5000.0 : i == 1 ? 1900.0 : 500.0 );
        p.y += time * ( 60.0 + 70.0 * float( i ) );
        p.x += 13.0 * sin( p.y / 170.0 + float( i ) );
        vec2 C = vec2( 17.0 + 9.0 * float( i ), 210.0 + 90.0 * float( i ) ), c = floor( p / C ), q = p - ( c + 0.5 ) * C;
        float k = h12( c + float( i ) * 17.0 );
        if ( k > form.x * 0.55 ) continue;
        float x = q.x - ( h12( c + 3.0 ) - 0.5 ) * C.x * 0.7;
        st += mix( glowA, glowB, k * 1.6 ) * exp( -x * x / 0.5 ) * ( 1.0 - smoothstep( 0.1, 0.5, abs( q.y ) / C.y ) ) * 0.2 * ( 0.5 + 0.35 * float( i ) );
    }
    // The petals: thin leaves turning, far below.
    vec2 p = layer( 3000.0 );
    p.y += time * 26.0;
    vec2 c = floor( p / 58.0 ), h = h22( c + 71.0 );
    if ( h12( c + 77.0 ) < form.y * 0.8 )
    {
        vec2 q = rot2( p - ( c + 0.25 + 0.5 * h ) * 58.0, h.x * 6.28 + time * 0.3 * ( h.y - 0.5 ) );
        float turn = cos( time * ( 0.5 + h.y ) + h.x * 20.0 ), leaf = length( vec2( q.x / ( 5.5 * max( abs( turn ), 0.12 ) ), q.y / 11.0 ) + vec2( 0.0, 0.0 ) );
        float in1 = 1.0 - smoothstep( 0.9, 1.05, leaf );
        col = mix( col, mix( glowB * 0.5, glowA * 0.75, 0.5 + 0.5 * turn ) * ( 0.35 + 0.5 * abs( turn ) ), in1 * 0.85 );
        st *= 1.0 - in1;
    }
}
)";

const SkyScene Scenes[] = { { "cluster", ClusterFs }, { "pillars", PillarsFs }, { "rings", RingsFs },     { "binary", BinaryFs }, { "graves", GravesFs },
                            { "comet", CometFs },     { "bergs", BergsFs },     { "vortex", VortexFs },   { "limb", LimbFs },     { "web", WebFs },
                            { "thunder", ThunderFs }, { "galaxy", GalaxyFs },   { "wind", WindFs } };

}   // namespace

const SkyScene *skyScene( const std::string &name )
{
    for ( const SkyScene &s : Scenes )
        if ( name == s.m_name ) return &s;
    return nullptr;
}

}   // namespace zenith
