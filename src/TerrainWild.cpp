/**
 * @file TerrainWild.cpp
 * @brief Grounds nobody built: regolith, canyon lands, a mine's steps, pack ice, ice needles, tundra, tidal flats,
 *        reefs, columns, splinters, bones, geodes, cloud decks, the sun's face, things that grow. (The quarry, the
 *        salt pans, the paddies and the kelp farms are here too: they follow the land.)
 * @author Rene Weller
 */
#include "TerrainMore.h"

namespace zenith
{

using namespace ground;

namespace
{

float ih( int x, int y, uint32_t seed ) { return hashf( x, y, seed ); }
int   ifloor( float v ) { return (int)std::floor( v ); }

/** @brief Boulders of the ground's own stone. */
void boulders( PropPlace &p, int n, float r0, float r1, Color c )
{
    for ( int i = 0; i < n; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y ), r = p.m_rng.range( r0, r1 );
        float   k = p.m_rng.range( 0.7f, 1.15f ), q = p.m_rng.unit();
        if ( h <= p.m_wet + 0.5f ) continue;
        p.m_b.dome( p.at( w, h - r * 0.2f ), r, r * 0.75f, withAlpha( scaleColor( c, k ), 0 ), M_PLANT, q );
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Regolith: craters of every size, bright rays round the young ones, wheel tracks. form: craters, rays, tracks.
// ---------------------------------------------------------------------------------------------------------------

float regolithH( float x, float g, const SurfaceShape &s )
{
    float R = s.m_relief, h = fbm( x * 0.0035f, g * 0.0035f, s.m_seed, 4 ) * R * 0.5f;
    for ( int k = 0; k < 2; ++k )
    {
        float C = k ? 120.0f : 300.0f;
        int   cx = ifloor( x / C ), cz = ifloor( g / C );
        for ( int dz = -1; dz <= 1; ++dz )
            for ( int dx = -1; dx <= 1; ++dx )
            {
                int ix = cx + dx, iz = cz + dz;
                if ( ih( ix, iz, s.m_seed + 40u + k ) > s.m_form[0] ) continue;
                float ox = ( ix + 0.2f + 0.6f * ih( ix, iz, s.m_seed + 42u + k ) ) * C, oz = ( iz + 0.2f + 0.6f * ih( ix, iz, s.m_seed + 44u + k ) ) * C;
                float r = C * ( 0.13f + 0.27f * ih( ix, iz, s.m_seed + 46u + k ) );
                float d = exact::hypot( x - ox, g - oz ) / r;
                if ( d < 1.0f ) h -= ( 1.0f - d * d * d ) * r * 0.42f - 0.12f * r * d;
                else if ( d < 1.7f ) h += ( 1.7f - d ) / 0.7f * ( 1.7f - d ) / 0.7f * r * 0.12f;
            }
    }
    return h;
}

const char *RegolithFs = R"(
float fine( vec2 p )
{
    // Small craters, each inside its own cell.
    float h = 0.0;
    for ( int k = 0; k < 2; ++k )
    {
        float C = k == 0 ? 41.0 : 17.0;
        vec2 q = p / C + float( k ) * 3.7, c = floor( q ), a = h22( c + 7.0 ), b = h22( c + 91.0 );
        float r = 0.1 + 0.2 * b.x * b.x, d = length( q - c - ( 0.3 + 0.4 * a ) ) / r;
        if ( b.y < form.x ) h += ( d < 1.0 ? -( 1.0 - d * d ) * 0.75 + 0.18 * d : 0.18 * max( 0.0, 1.0 - ( d - 1.0 ) * 1.8 ) ) * r * C * 0.6;
    }
    return h;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    relief2( s, gp, 0.8, 9.0, 3.0 );
    float n = fbm3( gp / 60.0 );
    vec3 c = mix( band0, band2, 0.25 + 0.75 * smoothstep( 0.25, 0.75, n ) );
    c *= 0.86 + 0.2 * vn( gp / 2.6 ) + 0.08 * vn( gp / 9.0 );
    // The great craters: dark floors, bright rims, and the rays of the youngest.
    ivec2 c0 = ivec2( floor( gp / 300.0 ) );
    float ray = 0.0;
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            ivec2 i = c0 + ivec2( dx, dz );
            float has = ihs( i, 40u );
            if ( has > form.x ) continue;
            vec2 q = gp - ( vec2( i ) + 0.2 + 0.6 * vec2( ihs( i, 42u ), ihs( i, 44u ) ) ) * 300.0;
            float r = 300.0 * ( 0.13 + 0.27 * ihs( i, 46u ) ), d = length( q ) / r;
            c = mix( c, band0 * 0.75, ( 1.0 - smoothstep( 0.55, 0.8, d ) ) * 0.7 );
            c = mix( c, band3, smoothstep( 0.8, 1.0, d ) * ( 1.0 - smoothstep( 1.0, 1.25, d ) ) * 0.55 );
            if ( ihs( i, 48u ) < form.y )
            {
                float a = atan( q.y, q.x );
                float beam = smoothstep( 0.5, 0.8, vn( vec2( a * 5.0 + has * 90.0, d * 0.35 ) ) ) + 0.5 * smoothstep( 0.55, 0.8, vn( vec2( a * 13.0, has * 40.0 ) ) );
                ray = max( ray, beam * smoothstep( 0.9, 1.3, d ) * ( 1.0 - smoothstep( 1.6, 5.2, d ) ) );
            }
        }
    c = mix( c, band3 * 1.1, ray * 0.55 );
    // Two ruts winding along the flight, and one crossing now and then.
    float tx = 360.0 + 230.0 * sin( gp.y * 0.0031 + 1.0 ) + 60.0 * sin( gp.y * 0.011 );
    float t1 = abs( abs( gp.x - tx ) - 5.5 ), ty = mod( gp.y + 70.0 * sin( gp.x * 0.009 ), 730.0 ) - 365.0, t2 = abs( abs( ty ) - 5.5 );
    float rut = max( 1.0 - smoothstep( 1.4, 2.4, t1 ), 1.0 - smoothstep( 1.4, 2.4, t2 ) );
    float tread = 0.6 + 0.4 * step( 0.45, fract( ( t1 < t2 ? gp.y : gp.x ) / 3.2 ) );
    c *= 1.0 - 0.5 * rut * tread * step( 0.02, form.z );
    s.alb = c;
    s.ao *= mix( 0.65, 1.0, smoothstep( -relief * 0.8, relief * 0.2, h ) );
}
)";

void regolithProps( PropPlace &p ) { boulders( p, 10, 1.5f, 4.5f, p.m_high ); }

// ---------------------------------------------------------------------------------------------------------------
// Canyon lands: a plateau cut by branching gorges whose walls show their layers. form: how wide, how many steps.
// ---------------------------------------------------------------------------------------------------------------

float canyonH( float x, float g, const SurfaceShape &s )
{
    float wx = x + 60.0f * vnoise( x * 0.006f, g * 0.006f, s.m_seed + 5u ), wg = g + 60.0f * vnoise( x * 0.006f, g * 0.006f, s.m_seed + 6u );
    float n = std::fabs( fbm( wx * 0.0021f, wg * 0.0015f, s.m_seed, 4 ) ) * 3.1f;
    float t = clampf( ( n - 0.1f * s.m_form[0] ) / ( 0.25f + 0.55f * s.m_form[0] ), 0.0f, 1.0f );
    float N = 3.0f + std::floor( s.m_form[1] * 5.0f );
    float st = std::floor( t * N ), f = t * N - st;
    float h = ( st + smooth( 0.62f, 1.0f, f ) ) / N;
    return ( h * 1.7f - 1.0f + 0.06f * fbm( x * 0.02f, g * 0.02f, s.m_seed + 9u, 2 ) ) * s.m_relief;
}

const char *CanyonFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // The layers lie level: each a tone of its own, a ledge of hard rock now and then.
    float steep = smoothstep( 0.12, 0.45, 1.0 - s.n.y );
    float z = h + 3.0 * ( fbm3( gp / 30.0 ) - 0.5 );
    float L = z / 7.0, id = floor( L ), f = fract( L );
    float k = h12( vec2( id, 5.0 ) );
    vec3 rock = mix( band0, band2, k );
    rock = mix( rock, band1 * vec3( 1.25, 0.8, 0.62 ), step( 0.7, h12( vec2( id, 11.0 ) ) ) * 0.6 );
    rock = mix( rock, band3, step( 0.86, h12( vec2( id, 17.0 ) ) ) * 0.7 );
    rock *= 0.72 + 0.35 * smoothstep( 0.0, 0.3, f ) - 0.25 * smoothstep( 0.85, 1.0, f );
    rock *= 0.8 + 0.35 * vn( vec2( ( gp.x + gp.y ) / 5.0, L * 2.0 ) );   // gullies down the face
    // The level ground: gravel, slickrock with rings of weathering, scrub.
    float w = z * 0.9 + 14.0 * fbm3( gp / 70.0 );
    vec3 top = mix( band1, band3, 0.35 + 0.4 * fbm3( gp / 85.0 + 4.0 ) ) * ( 0.94 + 0.08 * sin( w * 2.2 ) );
    s.n = bump( s.n, gp / 6.0, 0.35 * detail );
    top *= 0.86 + 0.24 * vn( gp / 3.0 );
    cells( gp / 13.0, 0.9 );
    float tuft = ( 1.0 - smoothstep( 0.08, 0.17, cF1 ) ) * step( h12( cId + 5.0 ), 0.3 ) * smoothstep( 0.45, 0.6, fbm3( gp / 120.0 + 8.0 ) );
    top = mix( top, treeCol * 0.7, tuft * 0.8 );
    vec3 c = mix( top, rock, steep );
    // The floors: pale sand the floods left, their braids.
    float floorK = 1.0 - smoothstep( -relief * 0.95, -relief * 0.7, h );
    float braid = fline( fbm3( vec2( gp.x / 26.0, gp.y / 90.0 ) ) - 0.5, 1.6 );
    c = mix( c, mix( band2, band3, 0.5 ) * ( 0.8 + 0.2 * vn( gp / 7.0 ) ) * ( 1.0 - 0.4 * braid ), floorK * ( 1.0 - steep ) * 0.75 );
    s.alb = c;
    s.ao = mix( 0.55, 1.0, smoothstep( -relief, relief * 0.5, h ) );
}
)";

void canyonProps( PropPlace &p ) { boulders( p, 12, 2.0f, 6.0f, p.m_mid ); }

// ---------------------------------------------------------------------------------------------------------------
// A mine's steps: pits as wide as the view, a haul road winding down each. form: step width, water in the pits.
// ---------------------------------------------------------------------------------------------------------------

/** @brief Where a point lies in its pit: the distance to its middle (ragged) and the angle. */
void pitOf( float x, float g, uint32_t seed, float &d, float &a, int &id )
{
    const float C = 760.0f;
    int         iz = ifloor( g / C );
    d = 1e9f;
    a = 0.0f;
    id = 0;
    for ( int k = -1; k <= 1; ++k )
    {
        float cx = 360.0f + ( ( ( iz + k ) & 1 ) ? 1.0f : -1.0f ) * ( 90.0f + 170.0f * ih( iz + k, 3, seed ) ), cg = ( iz + k + 0.5f ) * C;
        float q = exact::hypot( ( x - cx ) * 0.86f, g - cg );
        if ( q < d ) d = q, a = exact::atan2( g - cg, x - cx ), id = iz + k;
    }
    d += 55.0f * vnoise( x * 0.0075f, g * 0.0075f, seed + 3u );
}

float quarryH( float x, float g, const SurfaceShape &s )
{
    float d, a;
    int   id;
    pitOf( x, g, s.m_seed, d, a, id );
    float W = 24.0f + 26.0f * s.m_form[0], lv = d / W + a / 6.2831853f;   // a spiral: the step climbs one with each turn
    float st = std::min( std::floor( lv ), std::floor( 330.0f / W ) );
    float top = std::floor( 330.0f / W );
    if ( st >= top ) return s.m_relief * ( 0.35f + 0.25f * fbm( x * 0.01f, g * 0.01f, s.m_seed + 7u, 3 ) );
    return s.m_relief * ( 0.35f - 1.55f * ( 1.0f - st / top ) );
}

const char *QuarryFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    int iz = int( floor( gp.y / 760.0 ) ), pit = 0;
    float d = 1e9, a = 0.0;
    for ( int k = -1; k <= 1; ++k )
    {
        vec2 q = gp - vec2( 360.0 + ( ( ( iz + k ) & 1 ) == 1 ? 1.0 : -1.0 ) * ( 90.0 + 170.0 * ih( ivec2( iz + k, 3 ) ) ), ( float( iz + k ) + 0.5 ) * 760.0 );
        float l = length( q * vec2( 0.86, 1.0 ) );
        if ( l < d ) { d = l; a = atan( q.y, q.x ); pit = iz + k; }
    }
    d += 55.0 * cn( gp * 0.0075, 3u );
    float W = 24.0 + 26.0 * form.x, lv = d / W + a / 6.2831853, top = floor( 330.0 / W );
    float st = floor( lv ), f = fract( lv );
    vec3 c;
    if ( st < top )
    {
        // Benches: the ore's colours change with the depth; the face below each lip, ruts on the way, drill holes.
        float k = h12( vec2( st, float( pit ) + 3.0 ) );
        c = mix( band0, band2, 0.3 + 0.6 * k );
        c = mix( c, glowCol * 0.55, step( 0.72, h12( vec2( st, float( pit ) + 40.0 ) ) ) * 0.4 );
        c *= 0.8 + 0.3 * fbm3( gp / 17.0 ) + 0.1 * vn( gp / 2.3 );
        float inW = f * W;
        float face = 1.0 - smoothstep( 4.0, 7.5, inW );   // the wall up from the step below stands at the step's inner edge
        vec3 wall = band0 * ( 0.45 + 0.25 * vn( vec2( a * d / 3.0, st ) ) );
        c = mix( c, wall, face );
        c = mix( c, band3 * 1.05, ( 1.0 - smoothstep( 0.6, 1.8, abs( inW - 8.0 ) ) ) * 0.4 );
        float ruts = max( wline( inW - W * 0.52, 1.1 ), wline( inW - W * 0.7, 1.1 ) );
        c *= 1.0 - 0.32 * ruts;
        float along = a * d, hole = length( vec2( mod( along, 9.0 ) - 4.5, inW - W * 0.88 ) );
        c *= 1.0 - 0.6 * ( 1.0 - smoothstep( 0.9, 1.6, hole ) ) * step( 0.5, h12( vec2( floor( along / 90.0 ), st ) ) );
        // Lamps along the haul road.
        float lamp = length( vec2( mod( along, 52.0 ) - 26.0, inW - 10.5 ) );
        s.emit += vec3( 1.0, 0.8, 0.5 ) * ( 1.0 - smoothstep( 0.7, 1.7, lamp ) ) * ( 0.25 + night ) * 0.9;
        s.ao = mix( 0.5, 1.0, smoothstep( 0.0, 14.0, inW ) ) * mix( 0.7, 1.0, st / top );
    }
    else
    {
        // The plateau: spoil tipped in fans, tracks all over it.
        vec2 id, rel;
        vec2 f2 = near2( gp / 62.0, 0.9, id, rel );
        float cone = max( 0.0, 1.0 - f2.x * 2.1 ) * smoothstep( 0.0, 0.12, f2.y - f2.x );
        slope( s, gp, cone * 26.0 * step( h12( id + 2.0 ), 0.55 ), 1.0 );
        c = mix( band1, band3, 0.2 + 0.5 * h12( id + 9.0 ) ) * ( 0.78 + 0.35 * fbm3( gp / 11.0 ) );
        float rut = fline( fbm3( gp / 110.0 + 3.0 ) - 0.47, 1.0 ) + fline( fbm3( gp / 110.0 + 3.0 ) - 0.52, 1.0 );
        c *= 1.0 - 0.3 * clamp( rut, 0.0, 1.0 );
    }
    s.alb = c;
    if ( waterH > -1e5 && waterH - raw > 0.0 && st < top )
    {
        // A lake of the minerals' colour at the bottom.
        s.alb = mix( band0, waterCol, 0.5 );
        clearWater( s, gp, waterH - raw + 2.0, 5.0 );
        s.alb = mix( s.alb, band3, ( 1.0 - smoothstep( 0.0, 5.0, f * W ) ) * 0.3 );
    }
}
)";

void quarryProps( PropPlace &p ) { boulders( p, 6, 2.0f, 5.0f, p.m_high ); }

// ---------------------------------------------------------------------------------------------------------------
// Pack ice: great plates, ridges of rubble where they press, light in the cracks. form: plate size, open cracks, light.
// ---------------------------------------------------------------------------------------------------------------

float packiceH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.004f, g * 0.004f, s.m_seed, 4 ) * s.m_relief * 0.8f; }

const char *PackiceFs = R"(
float plate( vec2 p, float P, out vec2 id )
{
    vec2 rel, q = p / P + ( vec2( vn( p / 45.0 ), vn( p / 45.0 + 7.0 ) ) - 0.5 ) * 0.22;
    vec2 f = near2( q, 0.95, id, rel );
    return ( f.y - f.x ) * P * 0.6;
}
float ridge( vec2 p, float e, vec2 id )
{
    float lump = vn( p / 4.5 ) * 0.7 + vn( p / 2.1 ) * 0.3;
    return ( 1.0 - smoothstep( 2.0, 15.0, e + 5.0 * vn( p / 9.0 ) ) ) * ( 3.0 + 9.0 * lump ) + h12( id ) * 3.0;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float P = 90.0 + 150.0 * form.x;
    vec2 id, id2;
    float e = plate( gp, P, id ), hh = ridge( gp, e, id );
    vec2 to = gp + sunP * 6.0;
    float e2 = plate( to, P, id2 );
    slope( s, gp, hh, 0.8 );
    shadowFrom( s, hh, ridge( to, e2, id2 ), 6.0 );
    float k = h12( id + 3.0 );
    // Snow in streaks along the wind on the plates, old blue ice where it is blown off, thin new cracks.
    float streak = vn( vec2( gp.x / 6.0, gp.y / 46.0 ) + fbm3( gp / 60.0 ) * 2.0 );
    float bare = smoothstep( 0.5, 0.72, fbm3( gp / 44.0 + k * 9.0 ) + 0.25 * ( k - 0.5 ) );
    vec3 snow = mix( band2, band3, 0.35 + 0.5 * streak ), ice = mix( band0, band1, 0.4 + 0.5 * vn( gp / 13.0 ) );
    vec3 c = mix( snow, ice, bare );
    float cr = fline( fbm3( gp / 38.0 + 11.0 ) - 0.5, 0.5 ) * smoothstep( 0.4, 0.7, vn( gp / 80.0 ) );
    c = mix( c, band3, cr * bare * 0.5 );
    // The cracks between the plates: some open, black water or light in them.
    float open = step( h12( id + 21.0 ), form.y ), gap = 1.0 - smoothstep( 1.2, 3.4 + 2.5 * vn( gp / 14.0 ), e );
    c = mix( c, band0 * 0.18, gap * ( 0.45 + 0.55 * open ) );
    float beat = 0.7 + 0.3 * sin( time * 0.7 + gp.y * 0.012 + k * 5.0 );
    s.emit += glowCol * ( gap * 0.55 + exp( -max( e - 2.0, 0.0 ) / 7.0 ) * 0.1 ) * form.z * beat * ( 0.35 + 0.65 * smoothstep( 0.35, 0.7, vn( gp / 120.0 + 5.0 ) ) );
    s.alb = c;
    s.spec = mix( 0.07, 0.5, bare );
    s.gloss = mix( 12.0, 70.0, bare );
    s.ao *= mix( 0.8, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Ice needles: fields of blades leaning to the sun, lanes of firn between them. form: how dense, how tall.
// ---------------------------------------------------------------------------------------------------------------

float needlesH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.003f, g * 0.003f, s.m_seed, 4 ) * s.m_relief; }

const char *NeedlesFs = R"(
float field( vec2 p ) { return smoothstep( 0.62 - 0.35 * form.x, 0.74 - 0.35 * form.x, vn( p / 130.0 ) * 0.7 + vn( p / 41.0 ) * 0.3 ); }
float fine( vec2 p )
{
    float k = field( p );
    float h = 0.0;
    for ( int i = 0; i < 2; ++i )
    {
        vec2 q = ( i == 0 ? p : p + vec2( 5.0, 13.0 ) ) / vec2( 12.0, 27.0 );
        q.x += 0.35 * sin( p.y / 23.0 );
        q.y += h12( vec2( floor( q.x ), 3.0 + float( i ) ) );
        vec2 c = floor( q ), f = q - c - 0.5;
        float r = h12( c + float( i ) * 31.0 );
        h = max( h, ( 0.35 + 0.65 * r ) * ( 1.0 - 2.4 * abs( f.x ) ) * ( 1.0 - 3.6 * f.y * f.y ) );
    }
    return max( h, 0.0 ) * k * ( 8.0 + 20.0 * form.y );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float fh = relief2( s, gp, 0.9, 26.0, 1.0 ), top = 8.0 + 20.0 * form.y, k = field( gp );
    float t = clamp( fh / top, 0.0, 1.0 );
    vec3 firn = mix( band2, band3, 0.4 + 0.5 * vn( vec2( gp.x / 26.0, gp.y / 7.0 ) ) ) * ( 0.92 + 0.1 * vn( gp / 3.0 ) );
    vec3 blade = mix( band0, band1, smoothstep( 0.0, 0.35, t ) );
    blade = mix( blade, band3 * 1.12, smoothstep( 0.3, 0.85, t ) );
    vec3 c = mix( firn, blade, k );
    s.alb = c;
    // Light seeps through the thin tips.
    s.emit += glowCol * k * smoothstep( 0.45, 0.9, t ) * 0.05;
    s.spec = 0.3 * k + 0.06;
    s.gloss = 46.0;
    s.ao *= mix( 1.0, 0.45 + 0.55 * t, k );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Tundra: polygons the frost has drawn, ponds in many of them. form: size, ponds.
// ---------------------------------------------------------------------------------------------------------------

float tundraH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0026f, g * 0.0026f, s.m_seed, 4 ) * s.m_relief; }

const char *TundraFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float P = 44.0 + 60.0 * form.x;
    vec2 id, rel, q = gp / P + ( vec2( vn( gp / 30.0 ), vn( gp / 30.0 + 5.0 ) ) - 0.5 ) * 0.25;
    vec2 f = near2( q, 0.8, id, rel );
    float e = ( f.y - f.x ) * P * 0.6, k = h12( id + 5.0 );
    float rim = smoothstep( 1.5, 5.0, e ) * ( 1.0 - smoothstep( 6.0, 15.0, e ) );
    slope( s, gp, rim * 4.5 + vn( gp / 5.0 ) * 1.2, 1.0 );
    // Moss, sedge and lichen in patches wider than the polygons.
    float w = fbm3( gp / 120.0 );
    vec3 c = mix( treeCol, band2, smoothstep( 0.35, 0.65, w + 0.25 * ( k - 0.5 ) ) );
    c = mix( c, band1 * vec3( 1.2, 0.85, 0.6 ), smoothstep( 0.55, 0.75, fbm3( gp / 70.0 + 20.0 ) ) * 0.6 );
    c *= 0.72 + 0.5 * vn( gp / 2.7 ) * vn( gp / 8.0 + 3.0 ) + 0.1;
    c = mix( c, band3 * 0.85, rim * 0.35 * vn( gp / 4.0 ) );
    // The frost cracks: a wet dark line, wider where the wedges have thawed.
    float thaw = smoothstep( 0.5, 0.7, vn( gp / 140.0 + 9.0 ) );
    c = mix( c, band0 * 0.5, 1.0 - smoothstep( 0.6, 1.6 + 2.0 * thaw, e ) );
    // Ponds.
    float shore = e - ( 13.0 + 8.0 * vn( gp / 11.0 ) + 10.0 * k );
    float pond = step( h12( id + 33.0 ), form.y ) * smoothstep( 0.0, 1.2, shore ) + ( 1.0 - smoothstep( 0.4, 2.6, e ) ) * thaw;
    pond = clamp( pond, 0.0, 1.0 );
    if ( pond > 0.0 )
    {
        vec3 wn = waveNormal( gp, 0.25 );
        vec3 wc = mix( waterCol * 1.6 + band1 * 0.15, waterCol, smoothstep( 0.0, 14.0, shore ) );
        s.n = normalize( mix( s.n, wn, pond ) );
        c = mix( c, wc, pond );
        s.spec = 0.5 * pond;
        s.gloss = 160.0;
    }
    c = mix( c, band3, smoothstep( 0.62, 0.74, fbm3( gp / 85.0 + 40.0 ) ) * ( 1.0 - pond ) * 0.7 );   // old snow
    s.alb = c;
    s.ao = mix( 0.78, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Tidal flats: channels branching through mud, the sky in the wet. form: how wet, how many creeks.
// ---------------------------------------------------------------------------------------------------------------

float mudflatH( float x, float g, const SurfaceShape &s )
{
    float wx = x + 45.0f * vnoise( x * 0.008f, g * 0.008f, s.m_seed + 5u ), wg = g + 45.0f * vnoise( x * 0.008f, g * 0.008f, s.m_seed + 6u );
    float a = std::fabs( fbm( wx * 0.0024f, wg * 0.0012f, s.m_seed, 4 ) ) * 2.6f, b = std::fabs( fbm( wx * 0.007f, wg * 0.006f, s.m_seed + 31u, 3 ) ) * 2.2f;
    return ( std::min( std::sqrt( a ) * 1.1f, 0.35f + b * 0.9f + a * 0.5f ) - 0.55f ) * s.m_relief;
}

const char *MudflatFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float up = clamp( raw / relief + 0.55, 0.0, 1.3 );   // 0 in the channels .. 1 on the banks
    // Creeks: fine branches that run together towards the channels.
    vec2 w = vec2( vn( gp / 34.0 ), vn( gp / 34.0 + 8.0 ) ) - 0.5;
    float n1 = cfbm2( gp / 74.0 + w * 1.5, 3u ), n2 = cfbm2( gp / 35.0 - w * 2.0, 5u );
    float creek;
    // Wide soft gutters by the channels, thin ones up on the banks.
    float wide = 0.05 + 0.1 * ( 1.0 - clamp( up, 0.0, 1.0 ) );
    creek = 1.0 - smoothstep( wide * 0.25, wide, abs( n1 ) );
    creek = max( creek, ( 1.0 - smoothstep( wide * 0.2, wide * 0.9, abs( n2 ) ) ) * 0.7 * smoothstep( 1.0, 0.5, up ) );
    creek *= smoothstep( 1.25, 0.75, up ) * step( 0.02, form.y );
    slope( s, gp, -creek * 2.6, 0.7 );
    float w2 = dot( gp, vec2( 0.3, 0.95 ) ) * 1.15 + 9.0 * fbm3( gp / 24.0 );
    float flatK = ( 1.0 - creek ) * smoothstep( 0.2, 0.5, up );
    s.n = normalize( s.n + vec3( 0.3, 0.0, -0.95 ) * cos( w2 ) * 0.2 * flatK );
    vec3 c = mix( band0, band1, smoothstep( 0.1, 0.7, up ) );
    c = mix( c, band2, smoothstep( 0.65, 1.05, up + 0.3 * ( fbm3( gp / 40.0 ) - 0.5 ) ) );
    c *= 0.86 + 0.2 * fbm3( gp / 13.0 ) + 0.05 * sin( w2 );
    // Eel grass on the high banks, shell banks on their edges.
    float grass = smoothstep( 0.8, 1.0, up ) * smoothstep( 0.45, 0.6, fbm3( gp / 66.0 + 2.0 ) );
    c = mix( c, treeCol * ( 0.6 + 0.7 * vn( vec2( gp.x / 1.8, gp.y / 6.0 ) ) ), grass * 0.8 );
    cells( gp / 5.0, 0.95 );
    c = mix( c, band3, ( 1.0 - smoothstep( 0.1, 0.25, cF1 ) ) * smoothstep( 0.6, 0.75, fbm3( gp / 31.0 + 17.0 ) ) * 0.6 );
    // The wet: a mirror of the sky.
    float wet = clamp( smoothstep( 0.75, 0.3, up + 0.25 * ( vn( gp / 18.0 ) - 0.5 ) ) * form.x * 1.4 + creek, 0.0, 1.0 );
    c = mix( c, c * 0.45 + ambUp * 0.22, wet );
    s.spec = 0.08 + 0.55 * wet;
    s.gloss = 20.0 + 110.0 * wet;
    s.alb = c;
    s.ao = 1.0 - 0.15 * creek;
    clearWater( s, gp, waterH - raw, 4.0 );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Reefs: atolls and coral gardens under clear water. form: rings, coral, islands above the water.
// ---------------------------------------------------------------------------------------------------------------

float reefH( float x, float g, const SurfaceShape &s )
{
    float R = s.m_relief, h = -0.75f + 0.75f * fbm( x * 0.0034f, g * 0.0034f, s.m_seed, 4 );
    float wx = x + 50.0f * vnoise( x * 0.009f, g * 0.009f, s.m_seed + 5u ), wg = g + 50.0f * vnoise( x * 0.009f, g * 0.009f, s.m_seed + 6u );
    float C = 470.0f;
    int   cx = ifloor( x / C ), cz = ifloor( g / C );
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            int ix = cx + dx, iz = cz + dz;
            if ( ih( ix, iz, s.m_seed + 11u ) > s.m_form[0] ) continue;
            float ox = ( ix + 0.25f + 0.5f * ih( ix, iz, s.m_seed + 12u ) ) * C, oz = ( iz + 0.25f + 0.5f * ih( ix, iz, s.m_seed + 13u ) ) * C;
            float r = 90.0f + 95.0f * ih( ix, iz, s.m_seed + 14u );
            float qx = ( wx - ox ) / r, qz = ( wg - oz ) / ( r * ( 0.7f + 0.5f * ih( ix, iz, s.m_seed + 15u ) ) ), d = exact::hypot( qx, qz );
            float ring = 1.0f - smooth( 0.0f, d < 1.0f ? 0.3f : 0.38f, std::fabs( d - 1.0f ) );
            float a = exact::atan2( qz, qx ), high = 0.12f + 0.55f * s.m_form[2] * smooth( 0.0f, 0.8f, exact::sin( a * 2.0f + 6.0f * ih( ix, iz, s.m_seed + 16u ) ) );
            h = std::max( h, lerpf( d < 1.0f ? -0.2f : -0.9f, high - 0.1f, ring ) );
        }
    return h * R;
}

const char *ReefFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float depth = waterH - raw;
    // The bed: pale sand in ripples, coral in heads and branching gardens.
    float w = dot( gp, vec2( 0.8, 0.6 ) ) * 0.8 + 8.0 * fbm3( gp / 28.0 );
    vec3 sand = band2 * ( 0.9 + 0.06 * sin( w ) + 0.12 * fbm3( gp / 19.0 ) );
    vec2 id, rel;
    vec2 f = near2( gp / 11.0, 0.9, id, rel );
    float k = h12( id + 4.0 );
    float patchy = smoothstep( 0.56 - 0.25 * form.y, 0.66 - 0.2 * form.y, fbm3( gp / 74.0 + 5.0 ) + 0.18 * vn( gp / 9.0 ) - 0.09 );
    float head = ( 1.0 - smoothstep( 0.3 + 0.2 * k, 0.42 + 0.2 * k, f.x ) ) * patchy;
    float dome = sqrt( max( 0.0, 1.0 - f.x * f.x * 3.5 ) );
    vec3 coral = k < 0.3 ? band0 : k < 0.55 ? mix( band1, glowCol, 0.35 ) : k < 0.8 ? mix( band0, treeCol, 0.7 ) : band1;
    coral *= 0.7 + 0.5 * dome + 0.35 * step( 0.5, fract( ( f.x * 5.0 + atan( rel.y, rel.x ) * 0.8 ) * 2.0 ) ) * step( 0.55, k );
    vec3 c = mix( sand, coral, head );
    s.n = normalize( s.n + vec3( rel.x, 0.0, -rel.y ) * 1.8 * head );
    // Spurs and grooves down the outer slope.
    float drop = smoothstep( 6.0, 20.0, depth ) * ( 1.0 - smoothstep( 26.0, 50.0, depth ) );
    c = mix( c, band0 * 0.8, drop * smoothstep( 0.45, 0.6, vn( vec2( gp.x / 6.0, gp.y / 6.0 ) + 2.0 * fbm3( gp / 40.0 ) ) ) * 0.6 );
    s.alb = c;
    s.spec = 0.03;
    if ( depth > 0.0 )
    {
        clearWater( s, gp, depth, 24.0 );
        // Surf on the crests that nearly break the water.
        float fn = vn( gp / 8.0 + time * 0.25 );
        float surf = ( 1.0 - smoothstep( 0.0, 2.5 + 3.5 * fn, depth ) ) * ( 0.45 + 0.55 * sin( time * 1.1 + fn * 5.0 + ( gp.x - gp.y ) * 0.03 ) );
        s.alb = mix( s.alb, vec3( 0.7, 0.76, 0.78 ), clamp( surf, 0.0, 1.0 ) * 0.75 * smoothstep( 0.1, 0.5, waves ) );
    }
    else
    {
        // What stands out of it: a beach and palms.
        float up = -depth;
        s.alb = mix( band2 * ( 0.8 + 0.2 * smoothstep( 0.0, 2.0, up ) ), sand, smoothstep( 0.0, 3.0, up ) );
        canopy( s, gp, 8.0, treeCol, smoothstep( 3.0, 6.0, up + 3.0 * vn( gp / 17.0 ) ) );
    }
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Basalt columns: six-sided pillars in steps, water or melt between the low ones. form: how high, how broken.
// ---------------------------------------------------------------------------------------------------------------

float columnsH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0042f, g * 0.0042f, s.m_seed, 3 ) * s.m_relief * 1.1f; }

const char *ColumnsFs = R"(
float pillar( vec2 p, out float e, out ivec2 id )
{
    vec2 rel;
    e = hexes( p + ( vec2( vn( p / 60.0 ), vn( p / 60.0 + 4.0 ) ) - 0.5 ) * 7.0, 23.0, id, rel );
    vec2 c = p - rel;
    float n = vn( c / 95.0 ) * 0.75 + vn( c / 37.0 ) * 0.25;
    return ( floor( n * 9.0 ) + ( ihs( id, 61u ) < form.y * 0.5 ? 0.6 : 0.0 ) + 0.35 * ihs( id, 62u ) ) * ( 3.0 + 6.0 * form.x );
}
float fine( vec2 p )
{
    float e;
    ivec2 id;
    float h = pillar( p, e, id );
    return h - 3.0 * ( 1.0 - smoothstep( 0.4, 1.8, e ) );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float e;
    ivec2 id;
    float ph = pillar( gp, e, id ), step1 = 3.0 + 6.0 * form.x;
    relief2( s, gp, 0.8, 24.0, 1.0 );
    float k = ihs( id, 63u ), lv = ph / ( step1 * 9.0 );
    vec3 c = mix( band0, band2, clamp( 0.1 + lv * 0.9 + 0.3 * ( k - 0.5 ), 0.0, 1.0 ) );
    c *= 0.78 + 0.3 * vn( gp / 3.0 ) + 0.12 * vn( gp / 11.0 );
    c = mix( c, band3, ( 1.0 - smoothstep( 1.4, 3.2, e ) ) * smoothstep( 0.35, 0.8, lv ) * 0.35 );
    c *= 1.0 - 0.6 * ( 1.0 - smoothstep( 0.3, 1.3, e ) );
    c = mix( c, treeCol * ( 0.7 + 0.5 * vn( gp / 2.0 ) ), smoothstep( 0.55, 0.75, fbm3( gp / 50.0 + 7.0 ) ) * smoothstep( 0.35, 0.6, lv ) * 0.65 );   // moss
    s.alb = c;
    s.spec = 0.16;
    s.gloss = 26.0;
    s.ao *= mix( 0.45, 1.0, smoothstep( 0.05, 0.6, lv ) );
    // The lowest stand in the flood.
    float depth = step1 * 3.1 + 2.0 * sin( time * 0.6 + gp.x * 0.02 ) - ph;
    if ( waterH > -1e5 && depth > 0.0 )
    {
#if FLUID == F_LAVA
        cells( gp / 14.0 + vec2( 0.0, time * 0.05 ), 0.9 );
        float seam = 1.0 - smoothstep( 0.02, 0.2, cEdge );
        s.alb = band0 * 0.3;
        s.emit = lavaRamp( 0.2 + 0.5 * seam ) * ( 0.12 + 0.65 * seam ) * waterGlow;
#else
        clearWater( s, gp, depth, 9.0 );
        float foam = ( 1.0 - smoothstep( 0.0, 2.2, depth ) ) + 0.7 * ( 1.0 - smoothstep( 0.0, 1.0 + 2.5 * vn( gp / 6.0 + time * 0.3 ), e ) );
        s.alb = mix( s.alb, vec3( 0.68, 0.74, 0.78 ), clamp( foam, 0.0, 1.0 ) * 0.5 * min( 1.0, waves ) );
#endif
    }
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Splinters: long shards of black glass lying over each other. form: how long, how much light inside.
// ---------------------------------------------------------------------------------------------------------------

float shardsH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0036f, g * 0.0036f, s.m_seed, 4 ) * s.m_relief; }

const char *ShardsFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Three sheets of splinters, each lying its own way; the upper ones have gaps.
    float best = -1.0;
    vec3 c = band0 * ( 0.35 + 0.3 * fbm3( gp / 9.0 ) );
    vec3 nn = s.n;
    float lit = 0.0, shade = 0.0;
    vec2 warp = ( vec2( vn( gp / 340.0 ), vn( gp / 340.0 + 6.0 ) ) - 0.5 ) * 40.0;
    for ( int i = 0; i < 3; ++i )
    {
        float a = 0.5 + float( i ) * 1.15;
        vec2 q = turn2( gp + warp, a ), size = vec2( 46.0 + 70.0 * form.x, 15.0 ) * ( i == 2 ? 1.5 : 1.0 );
        vec2 id, rel;
        vec2 f = near2( q / size + float( i ) * 17.3, 0.95, id, rel );
        float k = h12( id + float( i ) * 7.0 ), e = ( f.y - f.x ) * size.y * 0.55;
        float there = i == 0 ? 1.0 : step( k, 0.5 );
        // The shadow of the sheet above falls beside it.
        if ( there > 0.5 && e > 0.25 )
        {
            vec2 t = ( h22( id + 11.0 + float( i ) ) - 0.5 ) * vec2( 0.7, 1.5 );
            float side = sign( rel.y + 0.15 * ( k - 0.5 ) );   // a splinter is a roof: two faces along its length
            vec2 tl = t + vec2( 0.0, side * 0.55 );
            vec2 tw = turn2( tl, -a );
            nn = normalize( vec3( tw.x, 1.0, -tw.y ) );
            float facet = clamp( 0.5 + tw.x * 0.7 + tw.y * 0.5, 0.0, 1.0 );
            c = mix( band0 * 0.6, band2, facet * facet * facet ) * ( 0.6 + 0.6 * k );
            c += band3 * 0.3 * smoothstep( 0.86, 1.0, facet );
            c = mix( c, band3, ( 1.0 - smoothstep( 0.4, 1.3, e ) ) * 0.4 );
            c = mix( c, band3 * 0.8, wline( rel.y * size.y, 0.35 ) * 0.35 );
            lit = step( h12( id + 51.0 ), form.y * 0.4 );
            s.emit = glowCol * lit * ( 0.05 + 0.22 * smoothstep( 2.0, 0.3, abs( rel.y ) * size.y ) ) * ( 0.75 + 0.25 * sin( time * 1.1 + k * 40.0 ) );
            shade = 0.0;
        }
        else if ( i > 0 && e > -1.0 && there > 0.5 ) shade = 0.6;
    }
    s.n = normalize( mix( s.n, nn, 0.85 ) );
    s.alb = c * ( 1.0 - shade );
    s.spec = 0.7;
    s.gloss = 60.0;
    s.ao *= 1.0 - 0.5 * shade;
}
)";

void shardsProps( PropPlace &p )
{
    // Tall splinters standing in clusters.
    for ( int i = 0; i < 9; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        int     n = 2 + p.m_rng.below( 4 );
        for ( int j = 0; j < n; ++j )
        {
            Vector2 q = { w.x + p.m_rng.range( -11, 11 ), w.y + p.m_rng.range( -11, 11 ) };
            float   r = p.m_rng.range( 2.5f, 6.0f ), h = r * p.m_rng.range( 3.0f, 7.0f );
            Color   c = withAlpha( mixColor( p.m_low, p.m_high, p.m_rng.unit() ), 0 );
            p.m_b.cylinder( p.at( q, p.m_height( q.x, q.y ) - 2 ), r, r * 0.12f, h, 5, c, scaleColor( c, 1.4f ), M_METAL, M_METAL, p.m_rng.unit(), p.m_rng.range( 0, 6.28f ) );
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Bones: the skeletons of beasts as long as a street, half buried. form: how many, how old (worn).
// ---------------------------------------------------------------------------------------------------------------

float bonesH( float x, float g, const SurfaceShape &s )
{
    float w = ( x * 0.35f + g * 0.94f ) / 130.0f + fbm( x * 0.004f, g * 0.004f, s.m_seed + 3u, 2 ) * 1.4f;
    return ( fbm( x * 0.003f, g * 0.003f, s.m_seed, 4 ) + 0.16f * exact::sin( w * 6.2831853f ) ) * s.m_relief;
}

const char *BonesFs = R"(
const float BC = 372.0;
float tube( float d, float r ) { return d < r ? sqrt( r * r - d * d ) : -max( d - r, 0.0 ) * 0.5; }
// One beast in a cell: the spine a bow, ribs both ways, a skull at one end, the tail dwindling.
float beast( vec2 p, ivec2 i )
{
    if ( ihs( i, 71u ) > form.x ) return -9.0;
    vec2 o = ( vec2( i ) + 0.42 + 0.16 * vec2( ihs( i, 72u ), ihs( i, 73u ) ) ) * BC;
    vec2 q = turn2( p - o, ihs( i, 74u ) * 6.2831853 );
    float L = 105.0 + 45.0 * ihs( i, 75u ), u = q.x / L;
    q.y -= 26.0 * ( u * u - 0.3 ) * ( ihs( i, 76u ) - 0.3 ) * 2.0;
    if ( abs( u ) > 1.35 ) return -9.0;
    float h = -9.0, taper = 1.0 - smoothstep( -0.2, 1.05, u );
    // Vertebrae.
    if ( abs( u ) < 1.05 ) h = tube( length( vec2( mod( q.x, 8.0 ) - 4.0, q.y * 0.8 ) ), 2.6 + 2.6 * taper );
    // Ribs, longest in the middle of the chest, bent towards the tail.
    float chest = 1.0 - pow( clamp( abs( u + 0.32 ) / 0.5, 0.0, 1.0 ), 3.0 ), reach = 54.0 * chest;
    float ay = abs( q.y ), bend = q.x - ay * ay * 0.007;
    if ( chest > 0.0 && ay < reach ) h = max( h, tube( abs( mod( bend, 14.0 ) - 7.0 ), 2.5 * sqrt( 1.0 - ay / reach ) ) );
    // The skull: a wedge with two hollows.
    vec2 k = q - vec2( -L * 1.12, 0.0 );
    float w = 17.0 + k.x * 0.45;
    if ( abs( k.x ) < 22.0 && abs( k.y ) < w ) h = max( h, 7.0 * sqrt( max( 0.0, 1.0 - k.y * k.y / ( w * w ) ) ) * ( 1.0 - 0.3 * abs( k.x ) / 22.0 ) - 8.0 * ( 1.0 - smoothstep( 3.0, 5.5, length( vec2( k.x - 6.0, abs( k.y ) - 8.5 ) ) ) ) );
    return h;
}
float fine( vec2 p )
{
    float h = beast( p, ivec2( floor( p / BC ) ) );
    // Loose bones everywhere between.
    vec2 c = floor( p / 47.0 ), q = turn2( p - ( c + 0.3 + 0.4 * h22( c + 5.0 ) ) * 47.0, h12( c + 9.0 ) * 6.28 );
    if ( h12( c + 14.0 ) < 0.45 ) h = max( h, max( tube( line2( q, vec2( -8.0, 0.0 ), vec2( 8.0, 0.0 ) ), 1.7 ), tube( length( vec2( abs( q.x ) - 8.0, abs( q.y ) - 1.3 ) ), 2.2 ) ) );
    float cover = 3.0 * ( vn( p / 31.0 ) * 1.7 - 0.6 ) * ( 0.4 + form.y );   // the sand has blown over them
    return max( h, cover );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float fh = relief2( s, gp, 0.8, 14.0, 6.0 );
    float cover = 3.0 * ( vn( gp / 31.0 ) * 1.7 - 0.6 ) * ( 0.4 + form.y );
    float bone = smoothstep( 0.05, 0.5, fh - cover );
    float w = dot( gp, vec2( 0.35, 0.94 ) ) * 0.95 + 8.0 * fbm3( gp / 26.0 );
    vec3 sand = bands( h, ( fbm3( gp / 60.0 ) - 0.5 ) * 0.3 ) * ( 0.9 + 0.05 * sin( w ) + 0.16 * fbm3( gp / 21.0 ) );
    s.n = normalize( s.n + vec3( 0.35, 0.0, -0.94 ) * cos( w ) * 0.13 * ( 1.0 - bone ) * detail );
    vec3 b = mix( band3 * 1.12, vec3( lum3( band3 ) ) * vec3( 1.15, 1.08, 0.95 ), 0.6 );
    b *= 0.78 + 0.25 * vn( gp / 2.2 ) + 0.1 * vn( gp / 9.0 );
    b *= 1.0 - 0.35 * smoothstep( 0.6, 0.8, fbm3( gp / 6.0 + 3.0 ) );
    s.alb = mix( sand, b, bone );
    s.spec = 0.05 + 0.1 * bone;
    s.ao *= mix( 0.75, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Geodes: a crust with great bubbles in it, broken open: agate rings, crystals inside. form: how many, their light.
// ---------------------------------------------------------------------------------------------------------------

float geodesH( float x, float g, const SurfaceShape &s )
{
    float C = 216.0f, h = fbm( x * 0.005f, g * 0.005f, s.m_seed, 4 ) * s.m_relief * 0.7f;
    int   ix = ifloor( x / C ), iz = ifloor( g / C );
    if ( ih( ix, iz, s.m_seed + 81u ) > s.m_form[0] ) return h;
    float r = 46.0f + 46.0f * ih( ix, iz, s.m_seed + 84u );
    float ox = ( ix + 0.45f + 0.1f * ih( ix, iz, s.m_seed + 82u ) ) * C, oz = ( iz + 0.45f + 0.1f * ih( ix, iz, s.m_seed + 83u ) ) * C;
    float d = exact::hypot( x - ox, g - oz ) / r;
    if ( d < 1.0f ) return lerpf( -s.m_relief * 1.3f, h, d * d * d * d );
    return h + ( d < 1.4f ? ( 1.4f - d ) * r * 0.2f : 0.0f );
}

const char *GeodesFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    ivec2 i = ivec2( floor( gp / 216.0 ) );
    bool has = ihs( i, 81u ) < form.x;
    float r = 46.0 + 46.0 * ihs( i, 84u ), k = ihs( i, 85u );
    vec2 q = gp - ( vec2( i ) + 0.45 + 0.1 * vec2( ihs( i, 82u ), ihs( i, 83u ) ) ) * 216.0;
    float a = atan( q.y, q.x ), d = length( q ) + 9.0 * ( fbm3( gp / 22.0 ) - 0.5 ) * 2.0;
    if ( !has || d > r + 5.0 )
    {
        // The crust: knobs like a melon's skin, the cracks of its cooling.
        vec2 id, rel;
        vec2 f = near2( gp / 15.0, 0.9, id, rel );
        s.n = normalize( s.n + vec3( rel.x, 0.0, -rel.y ) * 1.1 * ( 1.0 - f.x ) );
        s.n = bump( s.n, gp / 4.0, 0.3 );
        vec3 c = mix( band0, band2, 0.2 + 0.5 * h12( id + 3.0 ) ) * ( 0.8 + 0.3 * fbm3( gp / 27.0 ) );
        c *= 0.6 + 0.4 * smoothstep( 0.0, 0.25, f.y - f.x );
        float crack = fline( fbm3( gp / 64.0 + 8.0 ) - 0.5, 1.1 );
        c *= 1.0 - 0.7 * crack;
        s.emit += glowCol * crack * smoothstep( 0.55, 0.75, vn( gp / 90.0 ) ) * form.y * 0.35;
        s.alb = c;
        s.ao = 0.75 + 0.25 * f.y;
        return;
    }
    float t = d / r;
    vec3 tint = k < 0.4 ? glowCol : k < 0.7 ? glowCol2 : mix( glowCol, band3, 0.6 );
    if ( t > 0.72 )
    {
        // Agate: thin bands, some of them milk, some dark, some the colour of the crystals.
        float L = ( t - 0.72 ) * r / 2.6 + 1.5 * vn( vec2( a * 4.0, k * 30.0 ) ), id = floor( L ), f = fract( L );
        float u = h12( vec2( id, k * 90.0 ) );
        vec3 c = u < 0.3 ? band3 : u < 0.6 ? band1 * 0.7 : mix( tint * 0.45, band2, 0.4 );
        s.alb = c * ( 0.85 + 0.2 * f );
        s.spec = 0.45;
        s.gloss = 60.0;
        return;
    }
    // Crystals pointing at the middle: facets of light and dark, brighter tips.
    vec2 id, rel, f = near2( gp / 7.5, 0.95, id, rel );
    vec2 dir = normalize( h22( id + 5.0 ) - 0.5 - q / r * 0.8 );
    float side = step( 0.0, rel.x * dir.y - rel.y * dir.x );
    vec2 tl = dir * 0.8 + vec2( dir.y, -dir.x ) * ( side - 0.5 ) * 1.4;
    s.n = normalize( vec3( tl.x, 0.9, -tl.y ) );
    float face = clamp( 0.45 + 0.6 * dot( tl, sunP ), 0.0, 1.0 );
    vec3 c = mix( tint * 0.12, tint * 0.6, face * face ) + band3 * 0.18 * smoothstep( 0.85, 1.0, face );
    c *= 0.45 + 0.55 * smoothstep( 0.0, 0.2, f.y - f.x );
    s.alb = c;
    float tw = step( 0.93, h12( id + 60.0 ) ) * smoothstep( 0.6, 1.0, sin( time * 1.4 + h12( id ) * 40.0 ) );
    s.emit += tint * ( ( 1.0 - t ) * 0.13 + tw * 0.4 * ( 1.0 - smoothstep( 0.1, 0.3, f.x ) ) ) * form.y;
    s.spec = 0.8;
    s.gloss = 50.0;
    s.ao = 0.4 + 0.6 * t;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Cloud decks of a gas giant: bands that shear past each other, cyclones with eyes. form: bands, cyclones, depth.
// ---------------------------------------------------------------------------------------------------------------

float cloudsH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0022f, g * 0.0022f, s.m_seed, 3 ) * s.m_relief; }

const char *CloudsFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // The cyclones wind the bands about them.
    vec2 p = gp;
    float eye = 0.0, wall = 0.0;
    ivec2 c0 = ivec2( floor( gp / 520.0 ) );
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            ivec2 i = c0 + ivec2( dx, dz );
            if ( ihs( i, 91u ) > form.y ) continue;
            vec2 o = ( vec2( i ) + 0.25 + 0.5 * vec2( ihs( i, 92u ), ihs( i, 93u ) ) ) * 520.0;
            float R = 90.0 + 130.0 * ihs( i, 94u );
            vec2 q = ( gp - o ) * vec2( 0.8, 1.0 );
            float l = length( q ) / R, k = exp( -l * l * 1.6 );
            float turn = ( ihs( i, 95u ) < 0.7 ? 1.0 : -1.0 ) * ( 6.5 * k + time * 0.05 * k );
            p += turn2( gp - o, turn ) - ( gp - o );
            eye = max( eye, 1.0 - smoothstep( 0.1, 0.2, l ) );
            wall = max( wall, smoothstep( 0.14, 0.24, l ) * ( 1.0 - smoothstep( 0.3, 0.75, l ) ) );
        }
    // Long streamers along the bands, billows on them.
    float shear = vn( vec2( 3.0, p.y / 150.0 ) ) - 0.5;
    vec2 q = vec2( p.x / 260.0 + shear * time * 0.05 + p.y * 0.0006, p.y / ( 100.0 - 50.0 * form.x ) );
    vec2 w = vec2( fbm3( q * 1.3 + 3.0 ), fbm3( q * 1.3 + 9.0 ) ) - 0.5;
    float n = fbm3( q + w * vec2( 1.4, 0.8 ) + vec2( 0.0, time * 0.004 ) );
    float b = fbm3( p / 46.0 + w * 3.0 + vec2( time * 0.02, 0.0 ) );
    float t = clamp( ( n - 0.22 ) * 1.7 + ( b - 0.5 ) * 0.35 + wall * 0.25, 0.0, 1.0 );
    slope( s, gp, t * 40.0 + b * 9.0, 0.55 );
    vec3 c = mix( band0, band1, smoothstep( 0.0, 0.35, t ) );
    c = mix( c, band2, smoothstep( 0.3, 0.65, t ) );
    c = mix( c, band3, smoothstep( 0.62, 0.95, t ) * 0.85 );
    float bandK = smoothstep( 0.35, 0.65, vn( vec2( 9.0, p.y / 210.0 + w.y * 0.5 ) ) );
    c = mix( c, c * mix( vec3( 1.0 ), glowCol / max( lum3( glowCol ), 0.1 ), 0.5 ) * 0.8, bandK * form.x * 0.6 );
    // Down the eyes and through the rents one sees the dark below, lightning in it.
    float hole = max( eye, ( 1.0 - smoothstep( 0.04, 0.16, t ) ) * form.z );
    c = mix( c, band0 * 0.3, hole );
    float cell = h12( floor( gp / 170.0 ) + floor( time * 1.7 ) * 7.0 );
    float fl = step( 0.965, cell ) * exp( -fract( time * 1.7 ) * 6.0 ) * ( 1.0 - smoothstep( 0.0, 0.7, length( fract( gp / 170.0 ) - 0.5 ) * 1.5 ) );
    s.emit += mix( glowCol, vec3( 0.7, 0.75, 1.0 ), 0.5 ) * fl * ( 0.12 + 0.3 * hole ) * form.z;
    s.alb = c;
    s.spec = 0.0;
    s.ao = 0.55 + 0.45 * t;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// The sun's face: granules, spots with their feathered rims, loops of plasma standing over them. form: spots, loops.
// ---------------------------------------------------------------------------------------------------------------

float sunfaceH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.002f, g * 0.002f, s.m_seed, 2 ) * s.m_relief * 0.3f; }

const char *SunfaceFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // All of it is kept dark: bullets must read on it.
    float t = time;
    cells( gp / 12.0 + vec2( vn( gp / 40.0 + t * 0.03 ), vn( gp / 40.0 + 5.0 - t * 0.02 ) ) * 1.4, 0.95 );
    float gran = 0.35 + 0.65 * smoothstep( 0.0, 0.4, cEdge ) * ( 0.7 + 0.3 * sin( t * 0.6 + h12( cId ) * 6.28 ) );
    gran *= 0.55 + 0.75 * smoothstep( 0.3, 0.7, fbm3( gp / 75.0 + t * 0.01 ) );
    float act = fbm3( gp / 260.0 + vec2( t * 0.006, 0.0 ) );
    vec3 e = band0 + band1 * gran * ( 0.35 + 0.55 * act );
    e += band2 * smoothstep( 0.55, 0.8, act ) * 0.16;
    float loops = 0.0;
    ivec2 c0 = ivec2( floor( gp / 430.0 ) );
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            ivec2 i = c0 + ivec2( dx, dz );
            vec2 o = ( vec2( i ) + 0.25 + 0.5 * vec2( ihs( i, 102u ), ihs( i, 103u ) ) ) * 430.0;
            vec2 q = gp - o;
            float d2 = dot( q, q ), R = 40.0 + 52.0 * ihs( i, 104u );
            if ( d2 > 78400.0 ) continue;   // neither spot nor loop reaches that far
            if ( d2 < R * R * 2.1 && ihs( i, 101u ) < form.x )
            {
                float a = atan( q.y, q.x ), l = length( q * vec2( 0.85, 1.0 ) ) + R * 0.35 * ( fbm3( gp / 40.0 + float( i.x ) ) - 0.5 );
                // Umbra, and the fibres round it that all point inwards.
                float um = 1.0 - smoothstep( R * 0.42, R * 0.52, l ), pen = 1.0 - smoothstep( R * 0.92, R * 1.05, l );
                float bent = a + 0.25 * ( vn( gp / 17.0 ) - 0.5 );
                float fib = vn( vec2( bent * 21.0, l / 40.0 - t * 0.12 ) ) * 0.45 + vn( vec2( bent * 53.0, l / 21.0 - t * 0.2 ) ) * 0.3 + vn( gp / 5.0 ) * 0.25;
                e = mix( e, band0 * 0.6 + band1 * 0.7 * smoothstep( 0.3, 0.8, fib ), pen * 0.9 );
                e = mix( e, band0 * 0.14, um );
            }
            if ( ihs( i, 106u ) < form.y )
            {
                // Loops from one pole to the other: arcs side by side, matter raining along them.
                vec2 z = turn2( q - vec2( R, 0.0 ), ihs( i, 107u ) * 6.28 );
                float flick = 0.4 + 0.6 * vn( gp / 13.0 + t * 0.2 );
                for ( int j = 0; j < 4 && z.y >= -4.0; ++j )
                {
                    float W = 34.0 + 13.0 * float( j ) + 14.0 * ihs( i, 108u ), v = z.y / ( W * 1.35 ) - 0.0, u = z.x / W;
                    float arc = abs( length( vec2( u, v - 0.12 * float( j ) * 0.5 ) ) - 1.0 ) * W;
                    if ( arc > 40.0 ) continue;
                    float run = 0.45 + 0.55 * smoothstep( 0.35, 0.8, vn( vec2( atan( v, abs( u ) ) * 6.0 + t * 0.9, float( j ) * 7.0 ) ) );
                    loops = max( loops, ( exp( -arc * arc / 3.4 ) * 0.7 + exp( -arc / 7.0 ) * 0.3 ) * run * flick );
                }
            }
        }
    e += band3 * loops * 0.42;
    s.emit = e * glowAmount;
    s.alb = vec3( 0.0 );
    s.spec = 0.0;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Hot springs: pools ringed in colours, terraces of sinter, warm runnels. form: how many, how colourful.
// ---------------------------------------------------------------------------------------------------------------

float springsH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.003f, g * 0.003f, s.m_seed, 4 ) * s.m_relief; }

const char *SpringsFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // The distance to the nearest pool's shore, ragged.
    float best = 1e9, bk = 0.0, br = 1.0;
    vec2 bq = vec2( 1.0 );
    ivec2 c0 = ivec2( floor( gp / 270.0 ) );
    for ( int dz = -1; dz <= 1; ++dz )
        for ( int dx = -1; dx <= 1; ++dx )
        {
            ivec2 i = c0 + ivec2( dx, dz );
            if ( ihs( i, 111u ) > form.x ) continue;
            vec2 q = gp - ( vec2( i ) + 0.2 + 0.6 * vec2( ihs( i, 112u ), ihs( i, 113u ) ) ) * 270.0;
            float r = 22.0 + 62.0 * ihs( i, 114u ), d = length( q ) - r;
            if ( d < best ) { best = d; bk = ihs( i, 115u ); br = r; bq = q; }
        }
    float d = best + 26.0 * ( fbm3( gp / 44.0 ) - 0.5 ) + 7.0 * ( vn( gp / 11.0 ) - 0.5 );
    float a = atan( bq.y, bq.x );
    // Sinter: pale scalloped terraces, stained where the runnels go.
    float L = d / ( 7.0 + 0.05 * max( d, 0.0 ) ) + 0.8 * vn( gp / 9.0 ), f = fract( L );
    float tr = 1.0 - smoothstep( 60.0, 130.0, d );
    slope( s, gp, -( floor( L ) + smoothstep( 0.75, 1.0, f ) ) * 2.2 * tr + 3.0 * vn( gp / 8.0 ), 0.8 );
    vec3 c = mix( band1, band3, 0.35 + 0.5 * fbm3( gp / 33.0 ) ) * ( 0.85 + 0.15 * vn( gp / 2.6 ) );
    c = mix( c, bands( h, 0.0 ) * ( 0.8 + 0.3 * fbm3( gp / 16.0 ) ), smoothstep( 70.0, 150.0, d ) );
    c *= 1.0 - 0.3 * tr * smoothstep( 0.8, 1.0, f );
    float run = smoothstep( 0.55, 0.72, vn( vec2( a * br / 13.0, bk * 40.0 ) + vec2( 0.6 * vn( gp / 24.0 ), 0.0 ) ) ) * ( 1.0 - smoothstep( 30.0, 105.0, d ) );
    // The mats of colour round the water, each living at its own heat.
    vec3 hot = mix( glowCol, band2, 0.2 ), warm = mix( glowCol2, band2, 0.2 );
    vec3 mat = mix( warm * 0.7, hot * 0.75, smoothstep( 3.0, 18.0, d ) );
    mat = mix( mat, band0 * vec3( 1.5, 0.75, 0.5 ), smoothstep( 20.0, 44.0, d ) );
    float matK = max( 1.0 - smoothstep( 26.0, 52.0, d ), run ) * form.y;
    c = mix( c, mat * ( 0.75 + 0.45 * vn( gp / 4.0 ) ), clamp( matK, 0.0, 1.0 ) * 0.85 );
    s.spec = 0.1 + 0.35 * matK;
    s.gloss = 60.0;
    if ( d < 0.0 )
    {
        float depth = -d;
        c = mix( mix( warm * 0.7, waterCol * 1.9, smoothstep( 0.0, 9.0, depth ) ), waterCol * 0.55, smoothstep( 9.0, 30.0 + br * 0.4, depth ) );
        s.n = waveNormal( gp, 0.2 );
        s.spec = 0.5;
        s.gloss = 190.0;
        // Bubbles rising in the hottest.
        vec2 bp = gp / 7.0, bc = floor( bp );
        float bub = 1.0 - smoothstep( 0.12, 0.2, abs( length( fract( bp ) - 0.5 ) - 0.42 * fract( time * 0.5 + h12( bc ) ) ) );
        c += bub * step( 0.85, h12( bc + 3.0 ) ) * smoothstep( 12.0, 25.0, depth ) * 0.08;
    }
    c = mix( c, band3 * 1.05, ( 1.0 - smoothstep( 0.6, 1.8, abs( d ) ) ) * 0.5 );
    s.alb = c;
    s.ao = mix( 0.8, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Dunes the lightning has melted: mirrors of glass in the hollows, branching scars, beds of crystal sown in
// spirals. form: how much glass, how many scars, how many beds.
// ---------------------------------------------------------------------------------------------------------------

float glassH( float x, float g, const SurfaceShape &s )
{
    float w = ( x * 0.75f + g * 0.66f ) / 118.0f + fbm( x * 0.0045f, g * 0.0045f, s.m_seed + 23u, 2 ) * 1.5f, f = w - std::floor( w );
    float p = f < 0.74f ? f / 0.74f : ( 1.0f - f ) / 0.26f;
    p = p * p * ( 3 - 2 * p );
    return ( ( p - 0.5f ) * 0.55f + 0.7f * fbm( x * 0.003f, g * 0.003f, s.m_seed, 3 ) ) * s.m_relief;
}

const char *GlassFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float w = dot( gp, vec2( 0.75, 0.66 ) ) * 0.85 + 8.0 * fbm3( gp / 25.0 );
    vec3 sand = bands( h, ( fbm3( gp / 70.0 ) - 0.5 ) * 0.25 ) * ( 0.92 + 0.05 * sin( w ) + 0.12 * fbm3( gp / 23.0 ) );
    vec3 n0 = s.n;
    s.n = normalize( s.n + vec3( 0.75, 0.0, -0.66 ) * cos( w ) * 0.15 * detail );
    vec3 c = sand;
    // Glass lies where the hollows are.
    float lv = -h / relief + 0.35 * ( fbm3( gp / 58.0 + 3.0 ) - 0.5 );
    float g1 = smoothstep( 0.32 - 0.5 * form.x, 0.36 - 0.5 * form.x, lv );
    if ( g1 > 0.0 )
    {
        cells( gp / 62.0, 0.9 );
        vec2 t = h22( cId + 3.0 ) - 0.5;
        float ce = cEdge * 62.0;
        float sky = clamp( 0.5 + t.x * 1.1 + 0.4 * vn( gp / 50.0 + t * 9.0 ), 0.0, 1.0 );
        vec3 gl = mix( waterCol * 0.5, waterCol * 1.5 + ambUp * 0.12, sky * sky );
        gl += band3 * 0.12 * smoothstep( 0.86, 1.0, vn( vec2( dot( gp, vec2( 0.7, -0.7 ) ) / 16.0, t.y * 40.0 ) ) );
        gl = mix( gl, band3 * 0.8, wline( ce, 0.5 ) * 0.5 );
        gl = mix( gl, sand * 0.8, smoothstep( 0.55, 0.75, fbm3( gp / 15.0 + 9.0 ) ) * 0.7 );   // sand blown over it
        c = mix( c, gl, g1 );
        s.n = normalize( mix( s.n, normalize( n0 + vec3( t.x, 0.0, t.y ) * 0.25 ), g1 ) );
        s.spec = 0.8 * g1;
        s.gloss = 120.0;
        c = mix( c, band3, ( 1.0 - smoothstep( 0.0, 0.03, abs( lv - 0.335 + 0.5 * form.x ) ) ) * 0.4 );
    }
    // Where a bolt struck: glass in branching arms from one point.
    ivec2 i = ivec2( floor( gp / 230.0 ) );
    if ( ihs( i, 121u ) < form.y )
    {
        vec2 q = gp - ( vec2( i ) + 0.4 + 0.2 * vec2( ihs( i, 122u ), ihs( i, 123u ) ) ) * 230.0;
        float l = length( q ), a = atan( q.y, q.x ) + 0.7 * ( fbm3( gp / 21.0 ) - 0.5 ) * 2.0;
        float N = 5.0 * exp2( floor( log2( 1.0 + l / 17.0 ) ) ), arm = abs( fract( a / 6.2831853 * N + ihs( i, 124u ) ) - 0.5 ) / N * 6.2831853 * l;
        float k = ( 1.0 - smoothstep( 0.6, 1.7 - l * 0.008, arm ) ) * ( 1.0 - smoothstep( 70.0, 96.0, l ) ) * step( vn( vec2( a * 3.0, 5.0 ) ), 0.72 );
        k = max( k, 1.0 - smoothstep( 4.0, 7.0, l ) );
        c = mix( c, waterCol * 1.3 + band3 * 0.12, k * 0.85 );
        s.spec = max( s.spec, 0.7 * k );
        s.emit += glowCol * k * ( 0.1 + 0.3 * smoothstep( 0.8, 1.0, sin( time * 1.3 - l * 0.09 + ihs( i, 125u ) * 6.0 ) ) );
    }
    // Beds of crystal, planted by the golden angle.
    ivec2 b = ivec2( floor( ( gp + 57.0 ) / 190.0 ) );
    if ( ihs( b, 131u ) < form.z )
    {
        vec2 q = gp + 57.0 - ( vec2( b ) + 0.5 ) * 190.0;
        float l = length( q ), R = 34.0 + 24.0 * ihs( b, 132u );
        if ( l < R + 6.0 )
        {
            float dd = 1e9, bn = 0.0, n0i = floor( l * l / 9.0 );
            for ( float n = max( 1.0, n0i - 34.0 ); n < n0i + 35.0; n += 1.0 )
            {
                float rr = sqrt( n ) * 3.0;
                if ( rr > R ) break;
                float dn = length( q - rr * vec2( cos( n * 2.3999632 ), sin( n * 2.3999632 ) ) );
                if ( dn < dd ) { dd = dn; bn = n; }
            }
            float tip = 1.0 - smoothstep( 0.6, 1.9 + 0.9 * l / R, dd );
            c = mix( c, band0 * 0.8, ( 1.0 - smoothstep( R, R + 5.0, l ) ) * 0.55 );
            vec3 tint = mix( glowCol, glowCol2, step( 0.5, fract( bn * 0.137 ) ) );
            c = mix( c, tint * 0.5, tip );
            s.emit += tint * tip * ( 0.1 + 0.25 * smoothstep( 0.7, 1.0, sin( time * 1.1 - bn * 0.16 ) ) );
        }
    }
    s.alb = c;
    s.ao = mix( 0.75, 1.0, smoothstep( -relief * 0.5, relief * 0.4, h ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// The ice edge: floes and bergs in black water. form: how closed, how large.
// ---------------------------------------------------------------------------------------------------------------

float floesH( float x, float g, const SurfaceShape &s ) { return -s.m_relief + 0.0f * ( x + g ); }

const char *FloesFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float P = 60.0 + 90.0 * form.y;
    vec2 drift = vec2( 3.0 * sin( time * 0.05 ), 0.0 ), id, rel, q = ( gp + drift ) / P + ( vec2( vn( gp / 27.0 ), vn( gp / 27.0 + 5.0 ) ) - 0.5 ) * 0.16;
    vec2 f = near2( q, 0.9, id, rel );
    float k = h12( id + 3.0 ), e = ( f.y - f.x ) * P * 0.6;
    float lead = mix( 20.0, 3.0, form.x ) * ( 0.4 + 1.2 * k ) + 34.0 * ( 1.0 - form.x ) * smoothstep( 0.5, 0.7, vn( gp / 260.0 + 4.0 ) );
    float d = e - lead;   // inside a floe where positive
    // The water, brash ice and slush in it.
    vec3 c = mix( waterCol, waterCol * 0.5, vn( gp / 60.0 + time * 0.03 ) );
    s.n = waveNormal( gp, waves );
    s.spec = 0.4;
    s.gloss = 180.0;
    c = mix( c, waterCol * 1.6 + glowCol2 * 0.22, smoothstep( -9.0, 0.0, d ) );   // the foot of the ice under water
    vec2 id2, rel2, f2 = near2( ( gp + drift * 2.0 ) / 9.0 + vn( gp / 8.0 ), 0.95, id2, rel2 );
    float brash = ( 1.0 - smoothstep( 0.24, 0.34, f2.x ) ) * step( h12( id2 + 8.0 ), 0.75 * smoothstep( 0.4, 0.75, vn( gp / 55.0 + 2.0 ) ) );
    c = mix( c, band2 * ( 0.6 + 0.4 * h12( id2 ) ), brash );
    if ( d > 0.0 )
    {
        float edge = 1.0 - smoothstep( 0.0, 3.0, d );
        float drift2 = fbm3( gp / 24.0 + k * 20.0 );
        float berg = step( 0.8, h12( id + 41.0 ) );
        slope( s, gp, min( d, 4.0 ) * 0.9 + 4.0 * drift2 + berg * 16.0 * smoothstep( 0.0, 26.0, d ) * ( 0.5 + vn( gp / 13.0 ) ), 0.8 );
        s.n = normalize( mix( vec3( 0.0, 1.0, 0.0 ), s.n, 0.75 ) );
        c = mix( band2, band3, 0.3 + 0.6 * drift2 ) * ( 0.93 + 0.08 * vn( vec2( gp.x / 4.0, gp.y / 22.0 ) ) );
        c = mix( c, mix( band1, glowCol2, 0.25 ), smoothstep( 0.62, 0.75, fbm3( gp / 19.0 + 30.0 ) ) * 0.7 );   // melt pools
        c = mix( c, band1 * 1.1, edge * 0.5 );
        float cr = fline( fbm3( gp / 33.0 + 7.0 ) - 0.5, 0.45 );
        c = mix( c, band0, cr * 0.55 );
        s.spec = 0.1;
        s.gloss = 14.0;
    }
    else s.sun *= 1.0 - 0.6 * smoothstep( -5.0, 0.0, d );
    s.alb = c;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// The open sea in a gale: ranges of swell, streaks of foam along the wind. form: how high, how much foam.
// ---------------------------------------------------------------------------------------------------------------

float swellH( float x, float g, const SurfaceShape &s ) { return -s.m_relief + 0.0f * ( x + g ); }

const char *SwellFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float t = time;
    vec2 wd = vec2( 0.42, -0.9 );
    float u = dot( gp, wd ), v = dot( gp, vec2( 0.9, 0.42 ) );
    // Three trains of waves, the crests bent and broken by noise.
    float n = fbm3( gp / 150.0 ) * 5.0;
    float a1 = u / 21.0 + n + 0.7 * sin( v / 95.0 ) - t * 0.75, a2 = ( u * 0.86 + v * 0.5 ) / 11.0 + n * 1.6 - t * 1.2, a3 = ( u * 0.9 - v * 0.42 ) / 6.3 + n * 2.0 - t * 1.9;
    float crest = pow( 0.5 + 0.5 * sin( a1 ), 2.2 );
    float hh = crest * 11.0 + ( 0.5 + 0.5 * sin( a2 ) ) * 3.6 + ( 0.5 + 0.5 * sin( a3 ) ) * 1.1;
    slope( s, gp, hh * ( 0.4 + form.x ), 0.8 );
    s.n = normalize( s.n + ( waveNormal( gp, 0.8 ) - vec3( 0.0, 1.0, 0.0 ) ) );
    vec3 c = mix( waterCol * 0.45, waterCol * 1.35, clamp( hh / 15.0, 0.0, 1.0 ) );
    c = mix( c, glowCol2 * 0.32 + waterCol, pow( crest, 5.0 ) * 0.35 );   // light through the crests
    // Foam: caps where they break, lace behind them, long streaks along the wind.
    float brk = smoothstep( 0.86, 0.99, 0.5 + 0.5 * sin( a1 + 0.35 ) ) * smoothstep( 0.62 - 0.2 * form.y, 0.75, vn( gp / 40.0 + vec2( t * 0.1, 0.0 ) ) );
    float lace = 1.0 - smoothstep( 0.0, 0.05, abs( fbm3( gp / 17.0 + vec2( 0.0, t * 0.12 ) ) - 0.5 ) );
    float streak = smoothstep( 0.6, 0.78, vn( vec2( v / 5.0, u / 75.0 + t * 0.15 ) ) ) * lace;
    float foam = max( brk * ( 0.55 + 0.45 * vn( gp / 3.0 ) ), streak * 0.4 * form.y );
    foam = max( foam, lace * smoothstep( 0.55, 0.75, vn( gp / 95.0 + 13.0 ) ) * 0.35 * form.y );
    c = mix( c, vec3( 0.66, 0.72, 0.76 ), clamp( foam, 0.0, 1.0 ) * 0.8 );
    s.alb = c;
    s.spec = 0.4 * ( 1.0 - foam );
    s.gloss = 120.0;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Slag: plates of cooled glass broken over each other, the heat still in the gaps. form: plate size, sheen, heat.
// ---------------------------------------------------------------------------------------------------------------

float slagH( float x, float g, const SurfaceShape &s )
{
    float n = fbm( x * 0.0034f, g * 0.0034f, s.m_seed, 4 );
    return ( 0.45f - std::fabs( n ) * 1.7f ) * s.m_relief;
}

const char *SlagFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float P = 50.0 + 90.0 * form.x;
    vec2 id, rel, q = gp / P + ( vec2( vn( gp / 52.0 ), vn( gp / 52.0 + 6.0 ) ) - 0.5 ) * 0.5;
    vec2 f = near2( q, 1.0, id, rel );
    float e = ( f.y - f.x ) * P * 0.55, k = h12( id + 5.0 );
    vec2 t = h22( id + 9.0 ) - 0.5;
    // Each plate lies at its own tilt; frozen flow in folds across it, shells where it chipped.
    float fold = fbm3( turn2( gp, k * 6.28 ) / vec2( 16.0, 60.0 ) + k * 30.0 );
    slope( s, gp, fold * 7.0 + min( e, 3.0 ) * 1.3, 0.8 );
    s.n = normalize( s.n + vec3( t.x, 0.0, t.y ) * 0.7 );
    float shell = length( rel - ( t * 0.7 ) ) * P, rib = 0.5 + 0.5 * sin( shell * 0.8 + 3.0 * fold );
    float glassy = smoothstep( 0.45, 0.6, h12( id + 15.0 ) + 0.3 * ( vn( gp / 21.0 ) - 0.5 ) );
    vec3 c = mix( band0, band2, 0.2 + 0.6 * fold ) * ( 0.8 + 0.3 * vn( gp / 3.4 ) );
    // Oil colours on the glass: they turn with the tilt.
    float ph = shell * 0.03 + t.x * 4.0 + fold * 0.8;
    vec3 sheen = 0.5 + 0.5 * cos( 6.2831853 * ( ph + vec3( 0.0, 0.33, 0.67 ) ) );
    vec3 gl = mix( band0 * 0.5, band1, rib * 0.5 ) + sheen * band2 * 0.35 * form.y;
    c = mix( c, gl, glassy );
    c = mix( c, band3, ( 1.0 - smoothstep( 0.5, 1.7, abs( e - 2.0 ) ) ) * 0.25 );
    float gap = 1.0 - smoothstep( 0.6, 2.2, e );
    c *= 1.0 - 0.85 * gap;
    // Bubbles, burst.
    cells( gp / 13.0, 0.9 );
    float pit = ( 1.0 - smoothstep( 0.12, 0.2, cF1 ) ) * step( h12( cId + 3.0 ), 0.25 );
    c *= 1.0 - 0.6 * pit * ( 1.0 - glassy );
    float warm = smoothstep( 0.5, 0.75, vn( gp / 150.0 + 2.0 ) ) * form.z;
    s.emit += glowCol * ( gap * 0.7 + exp( -e / 5.0 ) * 0.12 ) * warm * ( 0.7 + 0.3 * sin( time * 0.9 + k * 20.0 ) );
    s.alb = c;
    s.spec = mix( 0.08, 0.75, glassy );
    s.gloss = mix( 14.0, 70.0, glassy );
    s.ao = mix( 0.7, 1.0, smoothstep( -relief * 0.6, relief * 0.3, h ) );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Dunes over a dead town: walls of rooms, a paved square, columns, whatever the wind leaves bare. form: how bare.
// ---------------------------------------------------------------------------------------------------------------

float ruinsH( float x, float g, const SurfaceShape &s )
{
    float w = ( x * 0.45f + g * 0.89f ) / 104.0f + fbm( x * 0.004f, g * 0.004f, s.m_seed + 23u, 2 ) * 1.5f, f = w - std::floor( w );
    float p = f < 0.76f ? f / 0.76f : ( 1.0f - f ) / 0.24f;
    p = p * p * ( 3 - 2 * p );
    return ( ( p - 0.5f ) * 0.4f + 0.6f * fbm( x * 0.0028f, g * 0.0028f, s.m_seed, 3 ) ) * s.m_relief;
}

const char *RuinsFs = R"(
// The walls: blocks of rooms between streets, many of them broken.
float walls( vec2 p )
{
    vec2 b = floor( p / vec2( 134.0, 118.0 ) ), q = p - b * vec2( 134.0, 118.0 );
    if ( q.x < 20.0 || q.y < 18.0 ) return 0.0;
    q -= vec2( 20.0, 18.0 );
    float kind = h12( b + 3.0 );
    if ( kind < 0.14 )
    {
        // A square with columns round it.
        vec2 e = min( q, vec2( 114.0, 100.0 ) - q );
        float r = min( e.x, e.y ), run = e.x < e.y ? q.y : q.x;
        return r > 5.0 && r < 15.0 ? 13.0 * ( 1.0 - smoothstep( 3.0, 4.0, length( vec2( mod( run, 14.0 ) - 7.0, r - 10.0 ) ) ) ) : 0.0;
    }
    vec2 rs = kind < 0.55 ? vec2( 28.5, 25.0 ) : vec2( 38.0, 33.3 ), r = floor( q / rs ), f = q - r * rs;
    vec2 g = b * 9.0 + r;
    float w = 0.0, gone = vn( p / 9.0 );
    if ( f.x < 3.6 && h12( g + 1.0 ) < 0.86 && abs( f.y - rs.y * 0.5 ) > 3.5 * step( 0.5, h12( g + 5.0 ) ) ) w = 1.0;
    if ( f.y < 3.6 && h12( g + 2.0 ) < 0.86 && abs( f.x - rs.x * 0.5 ) > 3.5 * step( 0.5, h12( g + 6.0 ) ) ) w = 1.0;
    if ( 114.0 - q.x < 3.6 || 100.0 - q.y < 3.6 ) w = 1.0;
    return w * step( 0.3, gone ) * ( 5.0 + 9.0 * gone );
}
float sandOver( vec2 p, float h ) { return ( ( h / relief + 0.95 * ( fbm3( p / 120.0 + 2.0 ) - 0.5 ) * 2.0 ) - ( form.x - 0.5 ) * 0.9 + 0.12 ) * 34.0; }
float g_sand;
float fine( vec2 p ) { return max( walls( p ), g_sand ); }
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    g_sand = max( sandOver( gp, h ), 0.0 );
    float fh = relief2( s, gp, 0.8, 16.0, 1.0 ), wl = walls( gp );
    float w = dot( gp, vec2( 0.45, 0.89 ) ) * 0.9 + 8.0 * fbm3( gp / 26.0 );
    vec3 sand = bands( h, ( fbm3( gp / 70.0 ) - 0.5 ) * 0.25 ) * ( 0.92 + 0.05 * sin( w ) + 0.14 * fbm3( gp / 22.0 ) );
    // Floors: slabs, a mosaic in some rooms, rubble.
    vec2 b = floor( gp / vec2( 134.0, 118.0 ) ), id;
    float pe = tiles( gp, vec2( 11.0, 11.0 ), id );
    vec3 flr = mix( band0, band1, 0.4 + 0.5 * h12( id + b ) ) * ( 1.0 - 0.45 * wline( pe, 0.4 ) );
    vec2 mq = mod( gp, vec2( 134.0, 118.0 ) ) - vec2( 77.0, 68.0 );
    if ( h12( b + 3.0 ) < 0.14 )
    {
        float r = length( mq ), a = atan( mq.y, mq.x );
        float star = step( 0.0, sin( a * 8.0 + r * 0.12 ) ) * step( mod( r, 16.0 ), 11.0 );
        flr = mix( flr, mix( glowCol * 0.45, band3, star ), step( r, 36.0 ) * 0.7 );
    }
    float rub = smoothstep( 0.6, 0.72, vn( gp / 7.0 ) * 0.6 + vn( gp / 3.0 ) * 0.4 );
    flr = mix( flr, band2 * 0.8, rub * 0.6 );
    vec3 wall = mix( band2, band3, 0.4 + 0.4 * vn( gp / 5.0 ) ) * ( 0.8 + 0.2 * step( 0.18, fract( ( gp.x + gp.y ) / 6.5 ) ) );
    vec3 c = wl > g_sand + 0.2 ? wall : mix( flr, sand, smoothstep( 0.0, 2.2, g_sand + 2.0 * ( vn( gp / 6.0 ) - 0.5 ) ) );
    if ( wl <= g_sand && g_sand > 1.0 ) s.n = normalize( s.n + vec3( 0.45, 0.0, -0.89 ) * cos( w ) * 0.14 * detail );
    s.alb = c;
    s.spec = 0.03;
}
)";

void ruinsProps( PropPlace &p )
{
    // Broken pillars, some lying.
    for ( int i = 0; i < 7; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y ), r = p.m_rng.range( 2.6f, 4.2f );
        Color   c = withAlpha( scaleColor( p.m_peak, p.m_rng.range( 0.65f, 0.9f ) ), 0 );
        if ( p.m_rng.chance( 0.55f ) ) p.m_b.cylinder( p.at( w, h - 1 ), r, r * 0.9f, p.m_rng.range( 8, 26 ), 9, c, scaleColor( c, 1.1f ), M_PLANT, M_PLANT, p.m_rng.unit() );
        else
        {
            float a = p.m_rng.range( 0, 6.28f ), l = p.m_rng.range( 12, 26 );
            p.m_b.pipe( p.at( w, h + r * 0.4f ), p.at( { w.x + l * exact::cos( a ), w.y + l * exact::sin( a ) }, h + r * 0.4f ), r, 6, c, p.m_rng.unit() );
        }
    }
}

}   // namespace

const SurfaceKind WildKinds[] = {
    { "regolith", regolithH, RegolithFs, regolithProps },
    { "canyon", canyonH, CanyonFs, canyonProps },
    { "quarry", quarryH, QuarryFs, quarryProps, true },
    { "packice", packiceH, PackiceFs, nullptr },
    { "needles", needlesH, NeedlesFs, nullptr },
    { "tundra", tundraH, TundraFs, nullptr },
    { "mudflat", mudflatH, MudflatFs, nullptr, true },
    { "reef", reefH, ReefFs, nullptr, true },
    { "columns", columnsH, ColumnsFs, nullptr, true },
    { "shards", shardsH, ShardsFs, shardsProps },
    { "bones", bonesH, BonesFs, nullptr },
    { "geodes", geodesH, GeodesFs, nullptr },
    { "clouds", cloudsH, CloudsFs, nullptr, false, true, true },
    { "sunface", sunfaceH, SunfaceFs, nullptr, false, true, true },
    { "springs", springsH, SpringsFs, nullptr, true },
    { "glass", glassH, GlassFs, nullptr },
    { "floes", floesH, FloesFs, nullptr, true },
    { "swell", swellH, SwellFs, nullptr, true },
    { "slag", slagH, SlagFs, nullptr },
    { "ruins", ruinsH, RuinsFs, ruinsProps },
};
const int WildCount = (int)( sizeof( WildKinds ) / sizeof( WildKinds[0] ) );

}   // namespace zenith
