/**
 * @file TerrainGrown.cpp
 * @brief Grounds that grew or are grown: roots and cables, thorns, folds of a brain, combs with brood, mushroom caps,
 *        lily pads, hedges and a labyrinth, paddies, kelp farms, salt pans, weed on a hull, a mould's threads.
 * @author Rene Weller
 */
#include "TerrainMore.h"

namespace zenith
{

using namespace ground;

namespace
{

// ---------------------------------------------------------------------------------------------------------------
// A tangle over the void: roots or cables in four sheets. form: 0 bark .. 1 sheathed cable, thorns, light running, how close.
// ---------------------------------------------------------------------------------------------------------------

float tangleH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.004f, g * 0.004f, s.m_seed, 3 ) * s.m_relief * 0.6f; }

const char *TangleFs = R"(
// One sheet: the height of its nearest strand over its middle line (below 0: none), its number, where along it.
float strand( vec2 p, int i, out float id, out float along, out float across, out float width )
{
    float a = 0.35 + float( i ) * 0.83 + 0.4 * ihs( ivec2( i, 3 ), 7u );
    float sp = 74.0 - 9.0 * float( i ) - 22.0 * form.w;
    vec2 q = turn2( p, a );
    q.y += 34.0 * sin( q.x / 83.0 + float( i ) * 2.0 ) + 15.0 * sin( q.x / 31.0 + float( i ) * 5.0 ) + 60.0 * ( vn( q / 210.0 + float( i ) * 9.0 ) - 0.5 );
    float L = q.y / sp;
    id = floor( L );
    float k = h12( vec2( id, float( i ) * 13.0 + 2.0 ) );
    width = ( 5.0 + 15.0 * k * k ) * ( 1.0 - 0.12 * float( i ) ) * ( 0.85 + 0.3 * vn( vec2( q.x / 60.0, id ) ) );
    across = ( fract( L ) - 0.5 ) * sp - ( k - 0.5 ) * ( sp - 2.0 * width ) * 0.7;
    along = q.x;
    if ( k < 0.2 ) return -1.0;
    float d = abs( across ) / width;
    float h = d < 1.0 ? sqrt( 1.0 - d * d ) : -1.0;
    if ( form.y > 0.0 )
    {
        // Thorns: triangles out of both sides, alternating.
        float t = along / 17.0 + ( across > 0.0 ? 0.5 : 0.0 ), f = fract( t );
        float sz = form.y * 15.0 * ( 0.6 + 0.6 * h12( vec2( floor( t ), id ) ) );
        float reach = width * 0.8 + sz * ( 1.0 - f ), thick = abs( f - 0.12 );
        if ( abs( across ) < reach && f > 0.05 && d >= 0.7 ) h = max( h, 0.45 * ( 1.0 - f ) + 0.1 );
    }
    return h;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Below: the dark, a far glimmer.
    vec3 c = band0 * 0.12;
    s.emit = glowCol * 0.05 * smoothstep( 0.5, 0.9, fbm3( gp / 130.0 ) ) * form.z;
    s.n = vec3( 0.0, 1.0, 0.0 );
    s.spec = 0.0;
    s.ao = 0.6;
    float over = 0.0;
    bool done = false;
    for ( int i = 0; i < 4; ++i )
    {
        float id, u, v, w, k2 = 1.0 - 0.2 * float( i );
        float hh = strand( gp, i, id, u, v, w );
        if ( hh >= 0.0 && !done )
        {
            done = true;
            float k = h12( vec2( id, float( i ) * 13.0 + 5.0 ) ), d = clamp( v / w, -1.0, 1.0 );
            // Round: the normal turns over the strand.
            float a = 0.35 + float( i ) * 0.83 + 0.4 * ihs( ivec2( i, 3 ), 7u );
            vec2 side = turn2( vec2( 0.0, 1.0 ), -a );
            s.n = normalize( vec3( side.x * d * 1.5, sqrt( max( 0.05, 1.0 - d * d ) ), -side.y * d * 1.5 ) );
            vec3 bark = mix( band1, band2, k ) * ( 0.62 + 0.6 * vn( vec2( u / 24.0, v / 1.7 + k * 40.0 ) ) );
            bark = mix( bark, treeCol, smoothstep( 0.55, 0.75, fbm3( gp / 21.0 + k * 9.0 ) ) * 0.55 );
            // Cable: a ribbed sheath, bands of paint, clamps.
            float rib = 0.5 + 0.5 * sin( u * 1.9 );
            vec3 sheath = mix( band1, band3, 0.25 + 0.5 * k ) * ( 0.7 + 0.35 * rib );
            float clampK = 1.0 - smoothstep( 3.0, 4.2, abs( mod( u, 118.0 + 60.0 * k ) - 50.0 ) );
            sheath = mix( sheath, band3 * 1.05, clampK );
            sheath = mix( sheath, glowCol * 0.5, step( abs( mod( u, 160.0 ) - 100.0 ), 5.0 ) * step( k, 0.5 ) * 0.8 );
            c = mix( bark, sheath, form.x ) * mix( 1.0, 0.34, float( i ) / 3.0 );
            if ( abs( v ) > w ) c = mix( band2, band3, 0.5 ) * k2 * 0.8;   // a thorn
            s.spec = mix( 0.05, 0.3, form.x ) * k2;
            s.gloss = 24.0;
            s.ao = ( 0.55 + 0.45 * sqrt( 1.0 - d * d ) ) * k2;
            // Light running along it: sap, or current.
            float run = smoothstep( 0.82, 1.0, sin( u / ( 38.0 + 30.0 * k ) - time * ( 0.8 + k ) + id * 2.0 ) );
            float vein = form.x > 0.5 ? 1.0 - smoothstep( 0.05, 0.12, abs( d ) ) : glowThread( vn( vec2( u / 40.0, v / 6.0 + k * 20.0 ) ), 26.0 );
            s.emit = glowCol * vein * ( 0.12 + 0.75 * run ) * form.z * step( 0.35, k ) * k2;
            s.sun *= 1.0 - 0.75 * over;
            s.ao *= 1.0 - 0.4 * over;
        }
        else if ( !done )
        {
            // What lies higher throws its shadow down here.
            float id2, u2, v2, w2;
            if ( strand( gp + sunP * ( 11.0 + 3.0 * float( i ) ), i, id2, u2, v2, w2 ) >= 0.0 ) over = max( over, 0.85 );
        }
    }
    s.alb = c;
}
)";

void tangleProps( PropPlace &p )
{
    // Knots: where strands meet.
    for ( int i = 0; i < 7; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   r = p.m_rng.range( 6.0f, 15.0f ), h = p.m_height( w.x, w.y );
        Color   c = withAlpha( scaleColor( mixColor( p.m_mid, p.m_high, p.m_rng.unit() ), 0.85f ), 0 );
        if ( p.m_shape.m_form[0] > 0.5f )
        {
            p.m_b.cylinder( p.at( w, h ), r, r * 0.8f, r * 0.9f, 10, c, scaleColor( c, 0.7f ), M_METAL, M_METAL, p.m_rng.unit() );
            p.m_b.lamp( p.at( { w.x + r * 0.5f, w.y }, h + r * 0.95f ), 1.0f, withAlpha( p.m_glow, 190 ), 0.6f, p.m_rng.unit() );
        }
        else p.m_b.dome( p.at( w, h - 2 ), r, r * 0.8f, c, M_PLANT, p.m_rng.unit(), 12, 4 );
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Folds: a growth like a brain, vessels on it. form: how fine, how wet, light in the furrows.
// ---------------------------------------------------------------------------------------------------------------

float foldsH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0046f, g * 0.0046f, s.m_seed, 3 ) * s.m_relief; }

const char *FoldsFs = R"(
float phase( vec2 p )
{
    // (The noise picture's 256 steps would show as terraces here: the exact one.)
    vec2 q = p / ( 76.0 - 36.0 * form.x );
    q += 0.35 * vec2( sin( q.y * 2.3 ), sin( q.x * 2.9 + 1.0 ) );
    return cn( q, 3u ) * 1.9 + cn( q * 2.1, 4u ) * 0.8;
}
float fine( vec2 p )
{
    float s1 = abs( sin( 3.14159 * phase( p ) ) );
    return pow( s1, 0.5 ) * 11.0;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float fh = relief2( s, gp, 1.0, 11.0, 1.0 ) / 11.0, id = floor( phase( gp ) );
    vec3 c = mix( band1, band3, 0.25 + 0.35 * fbm3( gp / 70.0 ) + 0.15 * h12( vec2( id, 2.0 ) ) );
    c = mix( band0 * 0.45, c, smoothstep( 0.3, 0.85, fh ) );
    c *= 0.86 + 0.2 * vn( gp / 3.0 );
    // Vessels over the crests, branching.
    vec2 w = vec2( vn( gp / 40.0 + 3.0 ), vn( gp / 40.0 + 11.0 ) ) - 0.5;
    float v1 = fline( fbm3( gp / 95.0 + w ) - 0.5, 1.3 ), v2 = fline( fbm3( gp / 37.0 - w + 7.0 ) - 0.5, 0.5 );
    c = mix( c, glowCol2 * 0.4 + band0 * 0.3, max( v1, v2 * 0.6 ) * 0.75 );
    float beat = 0.5 + 0.5 * sin( time * 1.9 - length( gp - vec2( 360.0, floor( gp.y / 700.0 ) * 700.0 ) ) * 0.02 );
    s.emit += glowCol * ( ( 1.0 - smoothstep( 0.0, 0.42, fh ) ) * 0.45 * form.z + v1 * 0.12 * form.z ) * ( 0.35 + 0.65 * beat );
    s.alb = c;
    s.spec = 0.45 * form.y;
    s.gloss = 46.0;
    s.ao *= 0.5 + 0.5 * fh;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Combs: sheets of cells, some capped, some with brood in them, some empty. form: how full, how torn, light of the brood.
// ---------------------------------------------------------------------------------------------------------------

float combH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0038f, g * 0.0038f, s.m_seed, 3 ) * s.m_relief; }

const char *CombFs = R"(
float cellH( vec2 p, out float e, out ivec2 id, out vec2 rel, out float kind )
{
    e = hexes( p, 25.0, id, rel );
    vec2 c = p - rel;
    float k = ihs( id, 141u );
    float full = vn( c / 105.0 ) * 0.75 + 0.25 * k;
    kind = full < 0.62 - 0.42 * form.x ? 0.0 : k < 0.5 ? 1.0 : 2.0;   // empty, capped, brood
    float wall = 1.0 - smoothstep( 1.6, 2.6, e ), r = length( rel );
    float h = kind < 0.5 ? -11.0 : kind < 1.5 ? 1.6 * ( 1.0 - r * r / 150.0 ) : -7.0 + 5.5 * sqrt( max( 0.0, 1.0 - r * r / 60.0 ) );
    return mix( h, 2.0, wall );
}
float torn( vec2 p )
{
    vec2 id, rel, f = near2( p / 210.0 + ( vec2( vn( p / 60.0 ), vn( p / 60.0 + 3.0 ) ) - 0.5 ) * 0.35, 0.9, id, rel );
    return ( f.y - f.x ) * 126.0 - 3.0 - 26.0 * form.y;   // the gap between two combs
}
float fine( vec2 p )
{
    float e, k;
    ivec2 id;
    vec2 rel;
    return cellH( p, e, id, rel, k );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float gap = torn( gp );
    if ( gap < 0.0 )
    {
        // Between the combs: bridges of wax over the dark, workers' lights far below.
        float br = fbm3( vec2( gp.x / 16.0, gp.y / 16.0 ) ) , web = 1.0 - smoothstep( 0.03, 0.07, abs( br - 0.5 ) );
        s.alb = mix( band0 * 0.1, band2 * 0.7, web * smoothstep( -30.0, 0.0, gap ) );
        s.emit += glowCol * step( 0.93, h12( floor( gp / 6.0 ) ) ) * ( 1.0 - smoothstep( 1.0, 2.0, length( mod( gp, 6.0 ) - 3.0 ) ) ) * 0.4 * form.z;
        s.ao = 0.6;
        return;
    }
    relief2( s, gp, 0.8, 12.0, 11.0 );
    float e, kind;
    ivec2 id;
    vec2 rel;
    cellH( gp, e, id, rel, kind );
    float k = ihs( id, 142u ), r = length( rel );
    vec3 wax = mix( band1, band3, 0.35 + 0.4 * fbm3( gp / 55.0 ) ) * ( 0.88 + 0.2 * vn( gp / 3.0 ) );
    vec3 c = wax;
    if ( e > 2.0 )
    {
        if ( kind < 0.5 ) c = mix( band0 * 0.35, band0, r / 12.5 );
        else if ( kind < 1.5 ) c = mix( band2, band3, 0.2 + 0.4 * k ) * ( 0.85 + 0.12 * sin( r * 1.6 ) );
        else
        {
            // Brood: a pale grub curled round, breathing.
            float a = atan( rel.y, rel.x ) + k * 6.28, br = 0.9 + 0.1 * sin( time * 1.6 + k * 30.0 );
            float grub = 1.0 - smoothstep( 2.0 * br, 3.0 * br, abs( r - 4.6 ) );
            grub *= step( 0.12, fract( a / 6.2831853 ) );
            c = mix( band0 * 0.6, mix( band3, glowCol, 0.25 ) * ( 0.75 + 0.25 * sin( a * 9.0 ) ), grub );
            s.emit += glowCol * form.z * ( grub * 0.2 + 0.1 * exp( -r * r / 40.0 ) ) * ( 0.6 + 0.4 * sin( time * 1.1 + k * 20.0 ) );
        }
    }
    c = mix( c, band1 * 0.8, 1.0 - smoothstep( 0.0, 4.0, gap ) );
    s.alb = c;
    s.spec = 0.28;
    s.gloss = 34.0;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Giant mushrooms from above: caps over caps. The largest stand up as things of their own. form: how close, spots, light.
// ---------------------------------------------------------------------------------------------------------------

float capsH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0035f, g * 0.0035f, s.m_seed, 4 ) * s.m_relief; }

const char *CapsFs = R"(
#define OWN_THING
// A cap: gills at its rim, rings of growth, warts. u, v from its middle, R its radius, k its number.
vec3 cap( vec2 q, float R, float k, out float glowK )
{
    float r = length( q ) / R, a = atan( q.y, q.x );
    vec3 tone = k < 0.4 ? mix( band2, band3, k * 2.0 ) : k < 0.7 ? mix( treeCol, band3, 0.35 ) : mix( glowCol * 0.55, band2, 0.45 );
    vec3 c = tone * ( 1.05 - 0.45 * r ) * ( 0.9 + 0.1 * sin( r * 19.0 + 2.0 * vn( vec2( a * 3.0, k * 20.0 ) ) ) );
    c *= 0.86 + 0.24 * vn( vec2( a * 11.0, r * 2.0 + k * 9.0 ) );
    vec2 id, rel, f = near2( q / ( R * 0.24 ) + k * 7.0, 0.9, id, rel );
    float wart = ( 1.0 - smoothstep( 0.2, 0.34, f.x ) ) * step( h12( id + k * 11.0 ), form.y ) * ( 1.0 - smoothstep( 0.8, 0.95, r ) );
    c = mix( c, band3 * 1.15, wart );
    float rim = smoothstep( 0.88, 0.95, r );
    c = mix( c, band0 * ( 0.6 + 0.7 * step( 0.5, fract( a * R * 0.22 ) ) ), rim );
    glowK = rim + wart * 0.7;
    return c;
}
void thing( inout Surf s )
{
    // The standing caps: fragUv from the middle, fragTan.x the radius; their stalks have a radius of 0.
    if ( fragTan.x < 0.5 ) { s.alb = fragColor.rgb * ( 0.6 + 0.5 * vn( fragUv / 3.0 ) ); return; }
    float gk;
    s.alb = cap( fragUv, fragTan.x, fragMat.y, gk );
    s.emit = glowCol * gk * form.z * ( 0.14 + 0.08 * sin( time * 0.9 + fragMat.y * 30.0 ) );
    s.spec = 0.14;
    s.gloss = 22.0;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // The floor: moss and rot, threads of the mycelium.
    vec3 c = mix( band0, band1, fbm3( gp / 25.0 ) ) * ( 0.7 + 0.5 * vn( gp / 2.6 ) );
    float th = glowThread( fbm3( gp / 44.0 + 3.0 ), 60.0 );
    s.emit += glowCol * th * 0.18 * form.z;
    c = mix( c, band2, th * 0.3 );
    s.ao = 0.7;
    // Two generations of small caps, the older over the younger.
    for ( int g = 0; g < 2; ++g )
    {
        float C = g == 0 ? 19.0 : 43.0;
        vec2 ip = floor( gp / C );
        float top = -1.0, shade = 0.0;
        vec2 bq = vec2( 0.0 );
        float bR = 1.0, bk = 0.0;
        for ( int j = -1; j <= 1; ++j )
            for ( int i = -1; i <= 1; ++i )
            {
                vec2 cell = ip + vec2( float( i ), float( j ) ), a = h22( cell + 3.0 + 50.0 * float( g ) ), b = h22( cell + 77.0 + 50.0 * float( g ) );
                if ( b.x > form.x * 0.95 ) continue;
                float R = C * ( 0.26 + 0.42 * b.y );
                vec2 q = gp - ( cell + 0.2 + 0.6 * a ) * C;
                float l = length( q ) / R, hh = a.y + ( l < 1.0 ? 0.5 * sqrt( 1.0 - l * l ) : 0.0 );
                if ( l < 1.0 && hh > top ) { top = hh; bq = q; bR = R; bk = b.x * 1.05; }
                shade = max( shade, 1.0 - smoothstep( 0.75, 1.1, length( q + sunP * R * 0.45 ) / R ) );
            }
        if ( top >= 0.0 )
        {
            float gk, l = length( bq ) / bR;
            c = cap( bq, bR, fract( bk * 7.3 ), gk );
            s.emit = glowCol * gk * form.z * 0.12;
            s.n = normalize( vec3( bq.x / bR, 0.35 + sqrt( max( 0.0, 1.0 - l * l ) ), -bq.y / bR ) );
            s.ao = 0.6 + 0.4 * sqrt( 1.0 - l );
            s.sun = 1.0;
        }
        else s.sun *= 1.0 - 0.7 * shade;
    }
    s.alb = c;
    s.spec = 0.1;
}
)";

void capsProps( PropPlace &p )
{
    // A cap: a low dome whose surface coordinates run from its middle, on a stalk.
    p.cells( 118.0f, 118.0f, [&]( int ix, int iy, Vector2 w ) {
        Rng q;
        q.seed( hash2( ix, iy, p.m_shape.m_seed + 151u ) );
        if ( q.unit() > 0.35f + 0.6f * p.m_shape.m_form[0] ) return;
        w.x += q.range( -30, 30 );
        w.y += q.range( -30, 30 );
        float R = q.range( 24.0f, 62.0f ), hgt = R * q.range( 0.9f, 1.7f ), k = q.unit(), h = p.m_height( w.x, w.y );
        if ( h <= p.m_wet + 1.0f || !p.m_b.stands( w.x, -( w.y - p.m_g0 ) ) ) return;
        const int seg = 22, rings = 6;
        if ( !p.m_b.room( seg * rings + 1 ) ) return;
        p.m_b.cylinder( p.at( w, h - 2 ), R * 0.2f, R * 0.13f, hgt, 8, withAlpha( scaleColor( p.m_peak, 0.7f ), 0 ), p.m_peak, M_PLANT, M_PLANT, k );
        int first = p.m_b.count();
        for ( int j = 0; j < rings; ++j )
        {
            float t = j / (float)rings * Pi * 0.5f, cr = exact::cos( t ), sr = exact::sin( t );
            for ( int i = 0; i < seg; ++i )
            {
                float   a = i / (float)seg * 2 * Pi, rr = R * cr * ( 1.0f + 0.05f * exact::sin( a * 3 + k * 9 ) + 0.03f * exact::sin( a * 7 + k * 20 ) );
                Vector3 n = Vector3Normalize( { exact::cos( a ) * cr, sr * 1.6f + 0.15f, exact::sin( a ) * cr } );
                p.m_b.vert( { w.x + exact::cos( a ) * rr, h + hgt + sr * R * 0.36f, -( w.y - p.m_g0 ) + exact::sin( a ) * rr }, n, p.m_high, exact::cos( a ) * rr, -exact::sin( a ) * rr,
                            M_THING, k, { R, 0, 0, 0 } );
            }
        }
        int top = p.m_b.vert( p.at( w, h + hgt + R * 0.36f ), { 0, 1, 0 }, p.m_high, 0, 0, M_THING, k, { R, 0, 0, 0 } );
        for ( int j = 0; j + 1 < rings; ++j )
            for ( int i = 0; i < seg; ++i )
            {
                int i1 = ( i + 1 ) % seg;
                p.m_b.quad( first + j * seg + i, first + j * seg + i1, first + ( j + 1 ) * seg + i1, first + ( j + 1 ) * seg + i );
            }
        for ( int i = 0; i < seg; ++i ) p.m_b.tri( first + ( rings - 1 ) * seg + i, first + ( rings - 1 ) * seg + ( i + 1 ) % seg, top );
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// Water lilies as wide as a yard, lights drifting in the water between them. form: how close, flowers, the lights.
// ---------------------------------------------------------------------------------------------------------------

float liliesH( float x, float g, const SurfaceShape &s )
{
    // Islets here and there, so that houses find dry land.
    return ( fbm( x * 0.0034f, g * 0.0034f, s.m_seed, 3 ) - 0.12f ) * s.m_relief;
}

const char *LiliesFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float depth = waterH - raw;
    vec3 bank = mix( band0, band1, fbm3( gp / 30.0 ) ) * ( 0.75 + 0.4 * vn( gp / 3.0 ) );
    if ( depth <= 0.0 )
    {
        s.alb = bank;
        canopy( s, gp, 11.0, treeCol, smoothstep( 1.0, 5.0, -depth + 3.0 * vn( gp / 14.0 ) ) );
        return;
    }
    // The stream: dark, a slow current, thoughts of light carried by it.
    vec2 flow = vec2( 0.25 * sin( gp.y / 170.0 ), -1.0 );
    s.n = waveNormal( gp, waves );
    vec3 c = mix( bank * 0.6, mix( waterCol, waterCol * 0.45, vn( gp / 80.0 ) ), smoothstep( 0.0, 4.0, depth ) );
    s.spec = 0.4;
    s.gloss = 180.0;
    for ( int i = 0; i < 2; ++i )
    {
        vec2 q = ( gp + flow * time * ( 14.0 + 9.0 * float( i ) ) + vec2( 6.0 * sin( gp.y / 31.0 + time * 0.6 ), 0.0 ) ) / vec2( 13.0, 21.0 ) + float( i ) * 31.0;
        vec2 cc = floor( q ), f = ( q - cc - 0.3 - 0.4 * h22( cc + 5.0 ) ) * vec2( 13.0, 21.0 );
        float on = step( h12( cc + 9.0 ), 0.3 * form.z );
        float tw = 0.6 + 0.4 * sin( time * 1.7 + h12( cc ) * 40.0 );
        s.emit += mix( glowCol, glowCol2, h12( cc + 3.0 ) ) * on * tw * ( exp( -dot( f, f ) / 1.6 ) * 0.7 + exp( -dot( f, f ) / 30.0 ) * 0.09 );
    }
    // Pads: three sizes, each with its notch, veins and turned-up rim.
    float shade = 0.0;
    for ( int g = 0; g < 3; ++g )
    {
        float C = g == 0 ? 26.0 : g == 1 ? 58.0 : 104.0;
        vec2 ip = floor( gp / C );
        float close = smoothstep( 0.75 - 0.55 * form.x, 0.95 - 0.55 * form.x, vn( gp / 190.0 + float( g ) * 3.0 ) + 0.25 );
        for ( int j = -1; j <= 1; ++j )
            for ( int i = -1; i <= 1; ++i )
            {
                vec2 cell = ip + vec2( float( i ), float( j ) ), a = h22( cell + 13.0 * float( g ) + 3.0 ), b = h22( cell + 13.0 * float( g ) + 91.0 );
                if ( b.x > ( g == 2 ? 0.62 : 0.5 ) * ( 0.35 + close ) ) continue;
                float R = C * ( 0.27 + 0.21 * b.y );
                vec2 q = gp - ( cell + 0.3 + 0.4 * a ) * C + 1.2 * vec2( sin( time * 0.5 + a.x * 9.0 ), cos( time * 0.43 + a.y * 9.0 ) );
                float l = length( q ), an = atan( q.y, q.x ) - a.x * 6.28, na = abs( mod( an + 3.14159, 6.2831853 ) - 3.14159 );
                shade = max( shade, 1.0 - smoothstep( R * 0.92, R * 1.05, length( q + sunP * 4.5 ) ) );
                if ( l > R || na < 0.16 + 0.1 * ( 1.0 - l / R ) ) continue;
                float t = l / R, veins = abs( fract( an * 9.0 / 6.2831853 * 2.0 ) - 0.5 ) * l * 0.35;
                c = mix( treeCol, band2, 0.25 + 0.5 * a.y ) * ( 0.72 + 0.3 * t ) * ( 0.85 + 0.25 * vn( gp / 5.0 ) );
                c = mix( c, c * 1.55, ( 1.0 - smoothstep( 0.25, 0.8, veins ) ) * 0.6 );
                float rim = smoothstep( 0.9, 0.95, t );
                c = mix( c, mix( glowCol * 0.4, band1, 0.5 ), rim * 0.75 );
                s.n = normalize( vec3( -q.x / R * rim * 1.6, 1.0, q.y / R * rim * 1.6 ) );
                s.n = bump( s.n, gp / 5.0, 0.15 );
                s.emit = vec3( 0.0 );
                s.spec = 0.16;
                s.gloss = 28.0;
                shade = 0.0;
                if ( g == 2 && b.y > 1.0 - form.y )
                {
                    // A flower: two rings of petals.
                    vec2 fq = q - vec2( R * 0.3, R * 0.12 );
                    float fr = length( fq ), fa = atan( fq.y, fq.x ), pet = 9.0 + 5.0 * abs( cos( fa * 4.0 ) ), in2 = 5.0 + 3.0 * abs( cos( fa * 4.0 + 0.78 ) );
                    if ( fr < pet ) { c = mix( band3, glowCol, 0.3 ) * ( 0.6 + 0.4 * fr / pet ); s.emit = glowCol * 0.05; }
                    if ( fr < in2 ) c = band3 * ( 0.8 + 0.3 * fr / in2 );
                    if ( fr < 2.2 ) { c = glowCol2; s.emit = glowCol2 * 0.3; }
                }
            }
    }
    s.sun *= 1.0 - 0.6 * shade;
    s.alb = c * ( 1.0 - 0.3 * shade );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// A formal garden: hedges in a labyrinth, beds in curves, pools, avenues of clipped trees. form: hedge height, flowers.
// ---------------------------------------------------------------------------------------------------------------

float gardenH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.002f, g * 0.002f, s.m_seed, 2 ) * s.m_relief * 0.4f; }

const char *GardenFs = R"(
const float GC = 236.0;
float hedge( vec2 p, out int kind )
{
    vec2 b = floor( p / GC ), q = p - ( b + 0.5 ) * GC;
    float k = h12( b + 3.0 ), H = 5.0 + 9.0 * form.x;
    kind = k < 0.3 ? 0 : k < 0.52 ? 1 : k < 0.74 ? 2 : 3;
    vec2 a = abs( q );
    float edge = max( a.x, a.y );
    if ( edge > 104.0 ) return 0.0;   // the avenue
    float frame = edge > 97.0 && min( a.x, a.y ) > 11.0 ? H : 0.0;
    if ( kind == 0 )
    {
        // The labyrinth: each cell has a hedge on its left or its lower side.
        vec2 g = ( q + 97.0 ) / 14.923, c = floor( g ), f = ( g - c ) * 14.923;
        if ( edge > 97.0 ) return frame;
        if ( length( q ) < 24.0 ) return length( q ) > 19.0 && a.x > 5.0 ? H : 0.0;
        bool left = h12( c + b * 31.0 ) < 0.5;
        float w = left ? f.x : f.y;
        float corner = max( f.x, f.y );
        return w < 5.0 || corner < 5.0 ? H : 0.0;
    }
    if ( kind == 1 )
    {
        // Squares in squares, a gate in every one.
        float r = mod( edge, 24.0 ), ring = floor( edge / 24.0 );
        float gate = ihs( ivec2( int( ring ), int( b.x * 7.0 + b.y ) ), 161u ) < 0.5 ? a.x : a.y;
        return max( frame, r < 5.5 && ring > 0.5 && gate > 8.0 ? H * 0.8 : 0.0 );
    }
    if ( kind == 2 )
    {
        // Scrolls: a rose of low box hedge.
        float r = length( q ), an = atan( q.y, q.x ), d = abs( r - 58.0 - 26.0 * cos( an * 8.0 ) );
        float d2 = abs( r - 32.0 - 9.0 * cos( an * 8.0 + 3.14159 ) );
        return max( frame, min( d, d2 ) < 2.6 ? 3.5 : 0.0 );
    }
    return max( frame, abs( edge - 70.0 ) < 3.0 && min( a.x, a.y ) > 9.0 ? H * 0.7 : 0.0 );
}
float fine( vec2 p )
{
    int k;
    float h = hedge( p, k );
    return h * ( 0.88 + 0.2 * vn( p / 2.6 ) );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    int kind;
    float hh = hedge( gp, kind );
    relief2( s, gp, 0.9, 15.0, 1.0 );
    vec2 b = floor( gp / GC ), q = gp - ( b + 0.5 ) * GC, a = abs( q );
    float edge = max( a.x, a.y ), r = length( q ), an = atan( q.y, q.x );
    vec3 gravel = mix( band2, band3, 0.4 ) * ( 0.85 + 0.2 * vn( gp / 1.8 ) );
    vec3 lawn = treeCol * ( 0.85 + 0.12 * step( 0.5, fract( ( q.x + q.y ) / 22.0 ) ) + 0.15 * vn( gp / 2.2 ) );
    vec3 c = gravel;
    if ( hh > 0.0 ) c = treeCol * vec3( 0.62, 0.72, 0.6 ) * ( 0.65 + 0.75 * vn( gp / 2.3 ) );
    else if ( edge > 104.0 )
    {
        // The avenue: a strip of lawn in the middle, borders of stone.
        float mid = min( abs( 118.0 - a.x ), abs( 118.0 - a.y ) );
        c = mix( gravel, lawn, 1.0 - smoothstep( 4.0, 4.6, mid ) );
        c = mix( c, band3 * 1.05, wline( mid - 5.2, 0.6 ) );
    }
    else if ( kind == 2 )
    {
        // Beds between the scrolls: each lobe its own flowers.
        float lobe = floor( ( an / 6.2831853 + 0.5 ) * 8.0 + 0.5 ), inb = r < 58.0 + 26.0 * cos( an * 8.0 ) ? 1.0 : 0.0;
        vec2 id, rel, f = near2( gp / 3.6, 0.9, id, rel );
        float u = h12( vec2( lobe + inb * 9.0, b.x + b.y * 3.0 ) );
        vec3 fl = u < 0.34 ? glowCol : u < 0.67 ? glowCol2 : band3;
        vec3 bed = mix( lawn * 0.55, fl * 0.72, ( 1.0 - smoothstep( 0.25, 0.45, f.x ) ) * form.y );
        c = r < 86.0 && r > 24.0 ? bed : lawn;
    }
    else if ( kind == 3 )
    {
        // Lawn with a round pool, a jet in its middle.
        c = lawn;
        if ( edge > 60.0 && edge < 66.0 ) c = gravel;
        if ( r < 40.0 )
        {
            c = band3 * 0.9;
            if ( r < 35.0 )
            {
                s.n = normalize( waveNormal( gp, 0.4 ) + vec3( q.x, 0.0, -q.y ) / max( r, 1.0 ) * 0.25 * sin( r * 0.9 - time * 4.0 ) * exp( -r / 20.0 ) );
                c = mix( waterCol * 1.2, waterCol, smoothstep( 35.0, 25.0, r ) );
                c = mix( c, vec3( 0.75, 0.8, 0.84 ), ( 1.0 - smoothstep( 1.0, 7.0, r + 2.0 * vn( gp / 1.5 + time * 2.0 ) ) ) * 0.7 );
                s.spec = 0.5;
                s.gloss = 180.0;
            }
        }
    }
    else if ( kind == 1 && mod( edge, 24.0 ) > 14.0 )
    {
        vec2 id, rel, f = near2( gp / 4.2, 0.9, id, rel );
        float ring = floor( edge / 24.0 );
        vec3 fl = mod( ring, 2.0 ) < 0.5 ? glowCol : glowCol2;
        c = mix( lawn * 0.6, fl * 0.68, ( 1.0 - smoothstep( 0.22, 0.42, f.x ) ) * form.y );
    }
    s.alb = c * ( 0.9 + 0.2 * fbm3( gp / 60.0 ) );
}
)";

void gardenProps( PropPlace &p )
{
    // Clipped cones along the avenues, an urn or a statue where they cross.
    p.cells( 236.0f / 6.0f, 236.0f / 6.0f, [&]( int ix, int iy, Vector2 w ) {
        int   mx = ( ix % 6 + 6 ) % 6, my = ( iy % 6 + 6 ) % 6;
        if ( mx != 0 && my != 0 && mx != 5 && my != 5 ) return;
        Vector2 q = p.pattern( w );
        // Onto the avenue's edge.
        float gx = q.x / 236.0f, gy = q.y / 236.0f;
        float ax = ( gx - std::floor( gx ) - 0.5f ) * 236.0f, ay = ( gy - std::floor( gy ) - 0.5f ) * 236.0f;
        if ( std::fabs( ax ) > std::fabs( ay ) ) q.x += ( ax > 0 ? 109.5f : -109.5f ) - ax;
        else q.y += ( ay > 0 ? 109.5f : -109.5f ) - ay;
        if ( std::fabs( std::fabs( ax ) - std::fabs( ay ) ) < 4.0f ) return;
        Vector2 at = p.world( q );
        float   h = p.m_height( at.x, at.y ), k = hashf( ix, iy, p.m_shape.m_seed + 162u );
        Color   c = withAlpha( scaleColor( p.m_tree, 0.6f + 0.35f * k ), 0 );
        if ( k < 0.8f ) p.m_b.cylinder( p.at( at, h ), 6.2f, 0.8f, 15.0f + 7.0f * k, 9, c, c, M_PLANT, M_PLANT, k );
        else p.m_b.dome( p.at( at, h + 3 ), 6.0f, 7.0f, c, M_PLANT, k, 10, 4 );
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// Paddies: steps of water along the slopes, green rows, dikes between. form: how fine the steps, how much is green.
// ---------------------------------------------------------------------------------------------------------------

float paddyLevel( float x, float g, uint32_t seed )
{
    return ( vnoise( x * 0.0042f, g * 0.0042f, seed ) * 0.62f + vnoise( x * 0.0101f, g * 0.0101f, seed + 1u ) * 0.2f ) * 0.5f + 0.5f;
}

float paddiesH( float x, float g, const SurfaceShape &s )
{
    float N = 7.0f + std::floor( s.m_form[0] * 11.0f ), L = paddyLevel( x, g, s.m_seed ) * N, f = L - std::floor( L );
    return ( ( std::floor( L ) + smooth( 0.0f, 0.18f, f ) ) / N - 0.5f ) * 1.6f * s.m_relief;
}

const char *PaddiesFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float N = 7.0 + floor( form.x * 11.0 ), L = ( ( cn( gp * 0.0042, 0u ) * 0.62 + cn( gp * 0.0101, 1u ) * 0.2 ) * 0.5 + 0.5 ) * N;
    float id = floor( L ), f = L - id, g = max( fwidth( L ) / g_upp, 1e-4 ), d = f / g, up = ( 1.0 - f ) / g;   // to the dike below, to the one above
    // Cross dikes cut the steps into fields.
    vec2 q = gp + 14.0 * ( vec2( vn( gp / 47.0 ), vn( gp / 47.0 + 5.0 ) ) - 0.5 );
    float cell = floor( q.x / 74.0 + 0.37 * id ), cx = abs( fract( q.x / 74.0 + 0.37 * id ) - 0.5 ) * 74.0;
    float cross1 = 37.0 - cx;
    float k = h12( vec2( cell, id + 3.0 ) );
    s.n = vec3( 0.0, 1.0, 0.0 );
    vec3 c;
    float dike = min( d, cross1 );
    if ( dike < 3.4 )
    {
        c = mix( treeCol * 0.8, band1, 0.4 + 0.3 * vn( gp / 5.0 ) ) * ( 0.8 + 0.35 * vn( gp / 1.9 ) );
        c = mix( c, band2, ( 1.0 - smoothstep( 0.3, 1.0, abs( dike - 2.0 ) ) ) * 0.6 );   // the path on top
        slope( s, gp, -abs( dike - 1.7 ) * 1.1, 1.0 );
    }
    else
    {
        // Water that mirrors the sky; shoots in rows along the dike, dense or just set out, or stubble.
        vec3 wn = waveNormal( gp, 0.1 );
        c = mix( waterCol, ambUp * 0.5, 0.4 + 0.2 * vn( gp / 60.0 ) + 0.25 * ( k - 0.5 ) );
        c = mix( c, band0 * 0.8, 0.25 );
        s.spec = 0.6;
        s.gloss = 140.0;
        s.n = wn;
        float row = abs( fract( d / 4.6 ) - 0.5 ) * 4.6, run = abs( fract( ( q.x + q.y * 0.4 ) / 3.7 + 0.5 * floor( d / 4.6 ) ) - 0.5 ) * 3.7;
        float tuft = 1.0 - smoothstep( 0.7, 1.7, length( vec2( row - 0.0, run ) ) );
        float grown = smoothstep( 1.0 - form.y, 1.05 - form.y, k );
        vec3 green = mix( treeCol * 1.25, band2, h12( vec2( cell, id + 9.0 ) ) * 0.45 );
        c = mix( c, green * ( 0.8 + 0.3 * vn( gp / 9.0 + time * 0.12 ) ), tuft * mix( 0.55, 1.0, grown ) );
        c = mix( c, green * ( 0.72 + 0.4 * vn( gp / 2.4 ) ), grown * 0.72 );
        if ( k < 0.12 ) { c = band1 * ( 0.8 + 0.25 * vn( gp / 3.0 ) + 0.12 * step( 0.5, fract( d / 5.0 ) ) ); s.spec = 0.05; }
        s.spec *= 1.0 - 0.8 * grown;
        s.sun *= 1.0 - 0.45 * ( 1.0 - smoothstep( 3.4, 8.0, up ) );   // the next step's bank above throws a shade
    }
    s.alb = c;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Kelp farms: fields of lines in deep water, fronds waving on them. form: how dense, how grown.
// ---------------------------------------------------------------------------------------------------------------

float kelpH( float x, float g, const SurfaceShape &s )
{
    float n = fbm( x * 0.0028f, g * 0.0028f, s.m_seed, 4 );
    return ( n - 0.42f ) * s.m_relief;
}

const char *KelpFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float depth = waterH - raw;
    vec3 bed = mix( band1, band2, fbm3( gp / 40.0 ) ) * ( 0.85 + 0.2 * vn( gp / 4.0 ) );
    s.alb = bed;
    if ( depth <= 0.0 )
    {
        s.alb = mix( band2, bed, smoothstep( 0.0, 3.0, -depth ) );
        canopy( s, gp, 8.0, treeCol, smoothstep( 3.0, 7.0, -depth + 3.0 * vn( gp / 15.0 ) ) );
        return;
    }
    clearWater( s, gp, depth, 16.0 );
    if ( depth < 6.0 ) return;
    // Fields side by side, each with its lines a little its own way; lanes between them.
    vec2 F = vec2( 188.0, 236.0 ), b = floor( gp / F ), q = gp - ( b + 0.5 ) * F;
    float k = h12( b + 5.0 );
    if ( k > 0.35 + 0.65 * form.x ) return;
    vec2 a = F * 0.5 - 12.0 - abs( q );
    float in1 = min( a.x, a.y );
    if ( in1 < 0.0 ) return;
    vec2 r = turn2( q, ( k - 0.5 ) * 0.5 );
    float sp = 11.5, sway = 2.0 * sin( r.y / 23.0 + time * 0.7 ) + 1.2 * sin( r.y / 9.0 - time * 1.1 );
    float L = ( r.x + sway ) / sp, id = floor( L ), v = ( fract( L ) - 0.5 ) * sp;
    // Fronds: blades to both sides of the line, longer where the field is old.
    float len = ( 2.4 + 3.4 * form.y ) * ( 0.6 + 0.6 * vn( vec2( r.y / 26.0, id * 3.0 ) ) );
    float bl = fract( ( r.y + abs( v ) * 0.9 ) / 3.4 + 0.5 * step( 0.0, v ) + h12( vec2( id, 4.0 ) ) );
    float frond = ( 1.0 - smoothstep( len * 0.75, len, abs( v ) ) ) * ( 0.45 + 0.55 * smoothstep( 0.15, 0.4, bl ) * ( 1.0 - smoothstep( 0.7, 0.95, bl ) ) );
    vec3 leaf = mix( treeCol, band0, 0.3 * h12( vec2( id, k * 50.0 ) ) ) * ( 0.7 + 0.5 * vn( gp / 6.0 + time * 0.1 ) );
    leaf = mix( leaf, waterCol, 0.12 );
    s.alb = mix( s.alb, leaf, frond * smoothstep( 0.0, 5.0, in1 ) * smoothstep( 6.0, 12.0, depth ) );
    s.spec *= 1.0 - 0.6 * frond;
    // The rope, floats on it, the field's frame.
    s.alb = mix( s.alb, band2 * 0.7, wline( v, 0.3 ) * 0.7 );
    float buoy = length( vec2( v, mod( r.y + id * 7.0, 29.0 ) - 14.5 ) );
    s.alb = mix( s.alb, mix( glowCol, band3, step( 0.5, fract( id * 0.5 ) ) ) * 0.8, 1.0 - smoothstep( 1.2, 1.8, buoy ) );
    float fr = wline( in1 - 1.5, 0.8 );
    s.alb = mix( s.alb, band3 * 0.8, fr );
    float post = length( vec2( in1 - 1.5, mod( a.x < a.y ? q.y : q.x, 33.0 ) - 16.5 ) );
    s.alb = mix( s.alb, band3, 1.0 - smoothstep( 2.0, 2.8, post ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Salt pans: basins in many tints between dikes, heaps of salt, sluices. form: how small, how colourful.
// ---------------------------------------------------------------------------------------------------------------

float saltpanH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0018f, g * 0.0018f, s.m_seed, 2 ) * s.m_relief * 0.35f; }

const char *SaltpanFs = R"(
// The basin at p: the distance to its dike, its number.
float basin( vec2 p, out vec2 id )
{
    vec2 F = vec2( 196.0, 158.0 ) * ( 1.35 - 0.6 * form.x );
    p.x += 40.0 * sin( floor( p.y / F.y ) * 1.7 );
    vec2 b = floor( p / F ), q = p - b * F, sz = F;
    id = b * 8.0;
    for ( int i = 0; i < 3; ++i )
    {
        // Halved the longer way, now and then left whole.
        float k = h12( id + float( i ) * 3.0 );
        if ( k > 0.86 - 0.15 * float( i ) ) break;
        float cut = 0.38 + 0.24 * fract( k * 7.0 );
        if ( sz.x > sz.y ) { float c = sz.x * cut; if ( q.x > c ) { q.x -= c; sz.x -= c; id.x += exp2( float( 2 - i ) ); } else sz.x = c; }
        else { float c = sz.y * cut; if ( q.y > c ) { q.y -= c; sz.y -= c; id.y += exp2( float( 2 - i ) ); } else sz.y = c; }
    }
    vec2 e = min( q, sz - q );
    return min( e.x, e.y );
}
float fine( vec2 p )
{
    vec2 id;
    float e = basin( p, id );
    return 2.6 * ( 1.0 - smoothstep( 2.4, 4.6, e ) );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 id;
    float e = basin( gp, id );
    relief2( s, gp, 0.8, 7.0, 1.0 );
    float k = h12( id + 21.0 ), k2 = h12( id + 33.0 );
    // From new brine (blue-green) through algae (rose, rust) to white crust.
    vec3 tint = k < 0.2 ? waterCol * 1.4 : k < 0.38 ? mix( waterCol, glowCol2, 0.5 ) : k < 0.56 ? glowCol * 0.62 : k < 0.72 ? mix( glowCol, band1, 0.6 ) * 0.7 : k < 0.86 ? band2 : band3;
    tint = mix( vec3( lum3( tint ) ), tint, 0.35 + 0.65 * form.y );
    vec3 c = tint * ( 0.82 + 0.25 * fbm3( gp / 33.0 + k * 20.0 ) );
    float wet = k < 0.72 ? 1.0 : 0.0;
    // Crust growing in from the dikes and in flakes on the brine.
    vec2 ci, cr, f = near2( gp / 9.0, 0.9, ci, cr );
    float flake = smoothstep( 0.5, 0.74, fbm3( gp / 27.0 + k2 * 30.0 + 0.6 * vn( gp / 9.0 ) ) + 0.3 * k2 - 0.1 );
    float crust = clamp( 1.0 - smoothstep( 2.0, 9.0 + 12.0 * k2, e + 5.0 * vn( gp / 7.0 ) ) + flake * 0.7, 0.0, 1.0 );
    c = mix( c, band3 * ( 0.78 + 0.22 * smoothstep( 0.0, 0.2, f.y - f.x ) ), crust * ( wet > 0.5 ? 0.65 : 1.0 ) );
    if ( wet < 0.5 )
    {
        // Dry: raked into rows.
        float row = abs( fract( ( k2 < 0.5 ? gp.x : gp.y ) / 13.0 ) - 0.5 );
        c *= 0.8 + 0.4 * smoothstep( 0.1, 0.4, row );
        s.n = normalize( s.n + ( k2 < 0.5 ? vec3( 1.0, 0.0, 0.0 ) : vec3( 0.0, 0.0, -1.0 ) ) * sign( fract( ( k2 < 0.5 ? gp.x : gp.y ) / 13.0 ) - 0.5 ) * 0.25 );
    }
    s.spec = 0.5 * wet * ( 1.0 - crust );
    s.gloss = 150.0;
    if ( e < 4.4 )
    {
        c = band1 * ( 0.8 + 0.3 * vn( gp / 3.0 ) );
        c = mix( c, band2, ( 1.0 - smoothstep( 0.4, 1.2, abs( e ) ) ) * 0.5 );
        s.spec = 0.03;
    }
    s.alb = c;
}
)";

void saltpanProps( PropPlace &p )
{
    // White cones in rows, where the harvest waits.
    for ( int i = 0; i < 3; ++i )
    {
        Vector2 w = p.pattern( { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) } );
        int     n = 3 + p.m_rng.below( 5 );
        float   r = p.m_rng.range( 4.5f, 8.0f );
        bool    across = p.m_rng.chance( 0.5f );
        for ( int j = 0; j < n; ++j )
        {
            Vector2 at = p.world( across ? Vector2{ w.x + j * r * 2.5f, w.y } : Vector2{ w.x, w.y + j * r * 2.5f } );
            Color   c = withAlpha( scaleColor( p.m_peak, p.m_rng.range( 0.85f, 1.05f ) ), 0 );
            p.m_b.cylinder( p.at( at, p.m_height( at.x, at.y ) ), r, r * 0.06f, r * 1.05f, 9, c, c, M_PLANT, M_PLANT, p.m_rng.unit() );
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Mould: threads spreading in rings from many points, fruiting where they meet. form: how dense, light at the fronts.
// ---------------------------------------------------------------------------------------------------------------

float mouldH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.003f, g * 0.003f, s.m_seed, 4 ) * s.m_relief; }

const char *MouldFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Each colony grows round its own seed; where two meet they wall themselves off.
    vec2 id, rel, q = gp / 150.0 + ( vec2( vn( gp / 40.0 ), vn( gp / 40.0 + 6.0 ) ) - 0.5 ) * 0.16;
    vec2 f = near2( q, 0.95, id, rel );
    float k = h12( id + 3.0 ), r = f.x * 150.0, e = ( f.y - f.x ) * 90.0, a = atan( rel.y, rel.x );
    float N = 9.0 * exp2( floor( log2( 1.0 + r / 9.0 ) ) );
    float arm = abs( fract( a / 6.2831853 * N + 0.35 * sin( r / 7.0 + k * 20.0 ) + k ) - 0.5 ) / N * 6.2831853 * r;
    float th = 1.0 - smoothstep( 0.3, 1.5, arm + 0.6 * vn( gp / 3.0 ) );
    float zone = 0.5 + 0.5 * sin( r * 0.33 + 2.0 * vn( gp / 20.0 ) + k * 9.0 );
    slope( s, gp, zone * 3.0 + th * 1.6 + ( 1.0 - smoothstep( 0.0, 5.0, e ) ) * 5.0, 0.7 );
    vec3 tone = k < 0.34 ? band2 : k < 0.67 ? mix( treeCol, band2, 0.4 ) : mix( glowCol2 * 0.35, band1, 0.5 );
    vec3 c = mix( band0, tone, 0.35 + 0.45 * zone ) * ( 0.85 + 0.25 * vn( gp / 2.4 ) );
    c = mix( c, band3, th * 0.5 * smoothstep( 1.0, 0.2, form.x * 0.2 + r / 160.0 ) );
    c = mix( c, band0 * 0.5, ( 1.0 - smoothstep( 1.0, 3.0, abs( e - 5.5 ) ) ) * 0.7 );
    // Fruit: beads along the walls.
    vec2 bi, br, bf = near2( gp / 6.5, 0.8, bi, br );
    float bead = ( 1.0 - smoothstep( 0.24, 0.36, bf.x ) ) * ( 1.0 - smoothstep( 6.0, 16.0, e ) ) * step( h12( bi ), 0.7 * form.x + 0.2 );
    c = mix( c, mix( glowCol, band3, 0.5 ) * 0.7, bead );
    s.n = normalize( s.n + vec3( br.x, 0.0, -br.y ) * 2.0 * bead );
    float wave = smoothstep( 0.92, 1.0, sin( r * 0.045 - time * 0.55 + k * 9.0 ) );
    s.emit += glowCol * ( th * wave * 0.5 + bead * ( 0.08 + 0.1 * sin( time + h12( bi ) * 30.0 ) ) ) * form.y;
    s.alb = c;
    s.spec = 0.12 + 0.3 * bead;
    s.gloss = 30.0;
    s.ao = mix( 0.75, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
)";

void mouldProps( PropPlace &p )
{
    // Stalks with heads.
    for ( int i = 0; i < 16; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y ), t = p.m_rng.range( 8, 26 ), r = p.m_rng.range( 1.6f, 4.0f ), k = p.m_rng.unit();
        Color   c = withAlpha( scaleColor( p.m_high, p.m_rng.range( 0.6f, 1.0f ) ), 0 );
        p.m_b.cylinder( p.at( w, h ), 0.8f, 0.6f, t, 5, c, c, M_PLANT, M_PLANT, k );
        p.m_b.dome( p.at( w, h + t - r * 0.3f ), r, r * 1.2f, withAlpha( mixColor( p.m_glow, p.m_peak, 0.6f ), 14 ), M_PLANT, k, 9, 4 );
    }
}

}   // namespace

const SurfaceKind GrownKinds[] = {
    { "tangle", tangleH, TangleFs, tangleProps },
    { "folds", foldsH, FoldsFs, nullptr },
    { "comb", combH, CombFs, nullptr },
    { "caps", capsH, CapsFs, capsProps },
    { "lilies", liliesH, LiliesFs, nullptr, true },
    { "garden", gardenH, GardenFs, gardenProps },
    { "paddies", paddiesH, PaddiesFs, nullptr },
    { "kelp", kelpH, KelpFs, nullptr, true },
    { "saltpan", saltpanH, SaltpanFs, saltpanProps },
    { "mould", mouldH, MouldFs, mouldProps },
};
const int GrownCount = (int)( sizeof( GrownKinds ) / sizeof( GrownKinds[0] ) );

}   // namespace zenith
