/**
 * @file TerrainWorks.cpp
 * @brief Places where work is done: a container port, a rail yard, solar fields, pipe districts, glasshouses, a
 *        board of circuits, settling tanks, a tank farm, a gorge with built walls, the arcs of a great ring, a skin of
 *        scales, halls of sleepers' pods.
 * @author Rene Weller
 */
#include "TerrainMore.h"

namespace zenith
{

using namespace ground;

namespace
{

float levelH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0024f, g * 0.0024f, s.m_seed, 2 ) * s.m_relief * 0.25f; }

// ---------------------------------------------------------------------------------------------------------------
// A container port: piers and basins, stacks of boxes, rails for the cranes, ships alongside. form: how full, colour, light.
// ---------------------------------------------------------------------------------------------------------------

constexpr float PierLen = 560.0f, PierW = 330.0f;   ///< a pier and its basin, and the pier's share of it

float portH( float x, float g, const SurfaceShape &s )
{
    float y = g - std::floor( g / PierLen ) * PierLen;
    (void)x;
    return y < PierW ? 4.0f : -s.m_relief;
}

const char *PortFs = R"(
#define OWN_THING
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float pi = floor( gp.y / 560.0 ), y = gp.y - pi * 560.0;
    vec3 warm = mix( vec3( 1.0, 0.8, 0.5 ), glowCol, 0.35 );
    vec3 c;
    s.n = vec3( 0.0, 1.0, 0.0 );
    if ( y > 330.0 )
    {
        // The basin: harbour water, oil on it, ships along both quays.
        float w = y - 330.0;
        s.n = waveNormal( gp, waves );
        c = mix( waterCol, waterCol * 0.5, vn( gp / 60.0 + time * 0.02 ) );
        float oil = smoothstep( 0.6, 0.8, fbm3( gp / 55.0 + 7.0 ) );
        c += oil * 0.05 * ( 0.5 + 0.5 * cos( 6.28 * ( fbm3( gp / 17.0 ) * 2.0 + vec3( 0.0, 0.33, 0.67 ) ) ) );
        s.spec = 0.4;
        s.gloss = 150.0;
        c *= 0.55 + 0.45 * smoothstep( 0.0, 14.0, min( w, 230.0 - w ) );
        for ( int k = 0; k < 2; ++k )
        {
            // A ship: 210 long, containers in its hold, the bridge aft.
            float side = k == 0 ? w - 27.0 : 230.0 - w - 27.0, x = gp.x + 350.0 * h12( vec2( pi, float( k ) ) ), si = floor( x / 262.0 ), u = x - ( si + 0.5 ) * 262.0;
            float kk = h12( vec2( si, pi * 2.0 + float( k ) + 30.0 ) );
            if ( kk > form.x * 0.9 ) continue;
            float bow = u > 60.0 ? 1.0 - pow( ( u - 60.0 ) / 46.0, 2.0 ) : 1.0, W = 19.0 * sqrt( max( bow, 0.0 ) );
            float ds = abs( u ) < 106.0 ? abs( side ) - W : 9.0;
            if ( ds < 0.0 )
            {
                s.n = vec3( 0.0, 1.0, 0.0 );
                s.spec = 0.12;
                c = mix( mix( band1, glowCol2, 0.35 ), glowCol, step( 0.5, kk ) * 0.35 ) * 0.7;
                c = mix( c, band3, 1.0 - smoothstep( 0.6, 1.5, -ds ) );
                vec2 bc = vec2( floor( ( u + 100.0 ) / 21.0 ), floor( ( side + 17.0 ) / 6.8 ) ), bf = vec2( mod( u + 100.0, 21.0 ), mod( side + 17.0, 6.8 ) );
                if ( u > -72.0 && u < 74.0 && abs( side ) < W - 2.0 )
                {
                    float t = h12( bc + vec2( si * 11.0, pi ) );
                    vec3 box = t < 0.25 ? glowCol * 0.6 : t < 0.5 ? glowCol2 * 0.55 : t < 0.7 ? band3 * 0.8 : t < 0.85 ? band1 : treeCol;
                    c = mix( band2, box, 0.35 + 0.65 * form.y ) * ( 0.8 + 0.2 * step( 0.4, fract( bf.x / 1.8 ) ) );
                    c *= 1.0 - 0.6 * step( min( bf.x, bf.y ), 0.9 );
                }
                else if ( u < -78.0 && u > -96.0 && abs( side ) < 15.0 )
                {
                    c = band3 * 0.95;
                    s.emit += warm * step( abs( abs( side ) - 10.0 ), 3.0 ) * step( abs( u + 80.0 ), 1.0 ) * 0.7 * form.z;
                }
            }
            else c *= 1.0 - 0.4 * ( 1.0 - smoothstep( 0.0, 5.0, ds ) );
        }
    }
    else
    {
        float q = min( y, 330.0 - y );   // from the quay inland
        vec2 id;
        float pe = tiles( gp, vec2( 22.0, 22.0 ), id );
        c = mix( band0, band1, 0.45 + 0.4 * h12( id ) ) * ( 1.0 - 0.3 * wline( pe, 0.35 ) ) * ( 0.8 + 0.3 * fbm3( gp / 21.0 ) );
        // The quay: a kerb, bollards, the crane's two rails, lanes for the carriers.
        c = mix( c, mix( vec3( 0.45, 0.35, 0.07 ), vec3( 0.05 ), step( 0.5, fract( ( gp.x + gp.y ) / 9.0 ) ) ), step( abs( q - 3.0 ), 1.6 ) * 0.85 );
        float bol = length( vec2( q - 8.0, mod( gp.x, 34.0 ) - 17.0 ) );
        c = mix( c, band0 * 0.5, 1.0 - smoothstep( 1.7, 2.4, bol ) );
        c = mix( c, band3 * 0.9, wline( q - 14.0, 0.7 ) + wline( q - 48.0, 0.7 ) );
        float lane = wline( q - 60.0, 0.4 ) + wline( q - 73.0, 0.4 );
        c = mix( c, glowCol * 0.7, clamp( lane, 0.0, 1.0 ) * step( 0.4, fract( gp.x / 12.0 ) ) );
        // The stacks' plots, painted.
        if ( q > 78.0 )
        {
            vec2 g = vec2( mod( gp.x, 86.0 ), mod( y - 78.0, 58.0 ) );
            float plot = max( abs( g.x - 47.0 ) - 36.0, abs( g.y - 26.0 ) - 23.0 );
            c = mix( c, band3 * 0.7, wline( plot, 0.5 ) );
            c *= plot < 0.0 ? 0.8 : 1.0;
        }
        // Flood lights: broad pools.
        vec2 lp = vec2( mod( gp.x + 60.0, 172.0 ) - 86.0, q - 66.0 );
        s.emit += warm * exp( -dot( lp, lp ) / 1500.0 ) * 0.1 * form.z * ( 0.3 + night );
        // Carriers under way.
        float x = gp.x / 90.0 + ( y < 165.0 ? 1.0 : -1.0 ) * time * 0.22, ci = floor( x ), cf = ( x - ci - 0.5 ) * 90.0;
        float cart = step( abs( cf ), 6.5 ) * step( abs( q - 66.5 ), 2.6 ) * step( h12( vec2( ci, pi ) ), 0.6 );
        c = mix( c, mix( glowCol * 0.7, band3, h12( vec2( ci, 3.0 ) ) ), cart );
        s.spec = 0.06;
        s.ao = 0.9;
    }
    s.alb = c;
}
void thing( inout Surf s )
{
    // A container: ribs along its sides, its doors, rust.
    vec3 base = fragColor.rgb;
    float rib = step( 0.45, fract( fragUv.x / 1.7 ) );
    s.alb = base * ( 0.78 + 0.22 * rib ) * ( 0.85 + 0.3 * vn( fragUv / 5.0 + fragMat.y * 40.0 ) );
    if ( s.n.y > 0.6 )
    {
        vec2 e = fragTan.xy - abs( fragUv );
        s.alb = mix( s.alb, base * 0.5, 1.0 - smoothstep( 0.3, 0.8, min( e.x, e.y ) ) );
        float cell = fragTan.y > 4.5 ? mod( fragUv.y + fragTan.y, fragTan.y * 0.6667 ) : 9.0;
        s.alb *= 1.0 - 0.55 * ( 1.0 - smoothstep( 0.2, 0.7, cell ) );
    }
    s.spec = 0.12;
}
)";

void portProps( PropPlace &p )
{
    const Color dyes[6] = { p.m_glow, p.m_mid, p.m_peak, p.m_tree, mixColor( p.m_glow, p.m_low, 0.5f ), p.m_high };
    float       colour = p.m_shape.m_form[1];
    // The stacks: plots of rows, two to five high.
    p.cells( 86.0f, 29.0f, [&]( int ix, int iy, Vector2 w ) {
        Vector2 q = p.pattern( w );
        float   y = q.y - std::floor( q.y / PierLen ) * PierLen, in = std::min( y, PierW - y );
        if ( y > PierW || in < 84.0f ) return;
        Rng r;
        r.seed( hash2( ix, iy, p.m_shape.m_seed + 231u ) );
        if ( r.unit() > 0.25f + 0.75f * p.m_shape.m_form[0] ) return;
        for ( int col = 0; col < 3; ++col )
        {
            int     high = 1 + r.below( 5 );
            Vector2 at = p.world( { ( ix + 0.5f ) * 86.0f + 4.0f + ( col - 1 ) * 23.5f, ( iy + 0.5f ) * 29.0f } );
            for ( int row = -1; row <= 1; ++row )
            {
                int     hh = std::max( 0, high - r.below( 3 ) );
                Vector2 b = p.world( { ( ix + 0.5f ) * 86.0f + 4.0f + ( col - 1 ) * 23.5f, ( iy + 0.5f ) * 29.0f + row * 7.6f } );
                for ( int k = 0; k < hh; ++k )
                {
                    Color c = mixColor( scaleColor( p.m_prop, r.range( 0.6f, 1.1f ) ), scaleColor( dyes[r.below( 6 )], 0.75f ), colour );
                    if ( k + 1 < hh && row == 0 ) continue;   // hidden all round
                    float base = p.m_height( at.x, at.y );
                    p.m_b.cast( k + 1 == hh ? base : -1e9f );
                    p.m_b.box( p.at( b, base + 3.6f + k * 7.0f ), { 11.2f * p.m_size, 3.5f, 3.5f * p.m_size }, withAlpha( c, 0 ), withAlpha( scaleColor( c, 0.8f ), 0 ), M_THING, r.unit() );
                }
            }
        }
    } );
    // Gantry cranes on their rails, the arm out over the water.
    p.cells( 184.0f, PierLen / 8.0f, [&]( int ix, int iy, Vector2 w ) {
        int band = ( iy % 8 + 8 ) % 8;
        if ( band != 0 && band != 4 ) return;
        float k = hashf( ix, iy, p.m_shape.m_seed + 232u );
        if ( k > 0.8f ) return;
        float   pier = std::floor( ( iy + 0.5f ) / 8.0f ) * PierLen, side = band == 0 ? 1.0f : -1.0f, quay = band == 0 ? pier : pier + PierW;
        float   px = ( ix + 0.2f + 0.6f * k ) * 184.0f;
        Color   c = withAlpha( mixColor( scaleColor( p.m_glow, 0.8f ), p.m_prop, 0.35f ), 0 ), d = scaleColor( c, 0.7f );
        float   base = p.m_height( w.x, w.y );
        p.m_b.cast( base );
        auto    at = [&]( float dx, float dy ) { return p.world( { px + dx, quay + side * dy } ); };
        for ( int sx = -1; sx <= 1; sx += 2 )
        {
            for ( float dy : { 14.0f, 48.0f } ) p.m_b.box( p.at( at( sx * 13.0f, dy ), base + 23 ), { 1.4f, 23, 1.4f }, d, d, M_METAL, k );
            p.m_b.box( p.at( at( sx * 13.0f, 31.0f ), base + 46 ), { 1.5f, 1.5f, 19 }, c, d, M_METAL, k );
        }
        p.m_b.box( p.at( at( 0, 5.0f ), base + 50 ), { 2.6f, 2.0f, 62 }, c, d, M_METAL, k );
        p.m_b.box( p.at( at( 0, 30.0f - 46.0f * hashf( ix, iy, p.m_shape.m_seed + 233u ) ), base + 45 ), { 6, 3, 4 }, scaleColor( c, 1.2f ), d, M_METAL, k );
        p.m_b.box( p.at( at( 0, 48.0f ), base + 54 ), { 15, 5, 6 }, scaleColor( c, 0.85f ), d, M_METAL, k );
        p.m_b.lamp( p.at( at( 0, -56.0f ), base + 53 ), 1.1f, { 255, 70, 40, 200 }, 0.6f, k );
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// A rail yard: tracks side by side with switches between them, trains of wagons, platforms. form: how full, how rusty, signals.
// ---------------------------------------------------------------------------------------------------------------

const char *RailyardFs = R"(
const float TR = 15.5;
// The tracks run along the flight in a gentle bend; the i-th one's middle line.
float bend( float y ) { return 34.0 * sin( y / 390.0 ) + 11.0 * sin( y / 143.0 ); }
// A wagon at p: its height, its number, where in it.
float wagon( vec2 p, out vec2 id, out vec2 f )
{
    float x = p.x - bend( p.y ), i = floor( x / TR );
    f = vec2( x - ( i + 0.5 ) * TR, 0.0 );
    id = vec2( i, 0.0 );
    if ( h12( vec2( i, 5.0 ) ) < 0.16 ) return 0.0;   // a platform or a service road lies here
    float mv = h12( vec2( i, 7.0 ) ) < 0.22 ? ( h12( vec2( i, 8.0 ) ) - 0.5 ) * 60.0 : 0.0;
    float y = p.y + mv * time, L = 37.0, n = floor( y / L ), t = floor( n / 9.0 );
    f.y = y - ( n + 0.5 ) * L;
    id.y = n;
    if ( h12( vec2( i, t + 20.0 ) ) > form.x || h12( vec2( i * 3.0, n + 90.0 ) ) < 0.07 ) return 0.0;
    vec2 d = abs( f ) - vec2( 4.7, 16.6 );
    if ( max( d.x, d.y ) > 0.0 ) return 0.0;
    float kind = h12( vec2( i + 4.0, t ) );
    if ( kind < 0.3 ) return 5.0 + 3.4 * sqrt( max( 0.0, 1.0 - f.x * f.x / 22.5 ) );             // tanks
    if ( kind < 0.62 ) return max( abs( f.x ) - 3.7, abs( f.y ) - 15.6 ) > 0.0 ? 8.0 : 4.6 + 2.6 * vn( p / 3.0 + n );   // open, full of ore
    return 8.5 - 0.5 * abs( f.x ) * 0.4;
}
float fine( vec2 p )
{
    vec2 id, f;
    float w = wagon( p, id, f );
    if ( w > 0.0 ) return w;
    if ( h12( vec2( id.x, 5.0 ) ) < 0.16 && abs( f.x ) < 6.2 ) return 2.0;
    return abs( abs( f.x ) - 3.4 ) < 0.6 ? 0.9 : 0.0;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.6 );
    vec2 id, f;
    float w = wagon( gp, id, f ), hh = relief2( s, gp, 0.7, 11.0, 1.0 );
    vec3 rust = vec3( 0.2, 0.11, 0.065 );
    vec3 c;
    if ( w > 0.0 )
    {
        float t = floor( id.y / 9.0 ), kind = h12( vec2( id.x + 4.0, t ) ), u = h12( id + 31.0 );
        vec3 coat = u < 0.3 ? glowCol * 0.55 : u < 0.5 ? glowCol2 * 0.45 : u < 0.75 ? band2 : band1;
        c = mix( coat, rust, form.y * 0.6 * smoothstep( 0.3, 0.7, vn( gp / 5.0 + u * 30.0 ) ) );
        if ( kind < 0.3 ) { c *= 0.9 + 0.2 * step( 0.9, fract( f.y / 5.5 ) ); c = mix( c, band0, 1.0 - smoothstep( 1.6, 2.2, length( f ) ) ); s.spec = 0.35; }
        else if ( kind < 0.62 && max( abs( f.x ) - 3.7, abs( f.y ) - 15.6 ) < 0.0 ) c = mix( band0, h12( vec2( t, id.x ) ) < 0.5 ? rust * 1.2 : band3 * 0.7, vn( gp / 1.8 ) );
        else c *= 0.84 + 0.2 * step( 0.35, fract( f.y / 2.9 ) );
        s.gloss = 34.0;
    }
    else
    {
        // Ballast, sleepers, the rails' bright heads; between some tracks a platform with lamps.
        vec3 bal = mix( band0, band1, 0.3 + 0.7 * h12( floor( gp / 1.6 ) ) ) * ( 0.75 + 0.35 * fbm3( gp / 23.0 ) );
        c = mix( bal, rust * 0.8, 0.25 * form.y );
        if ( h12( vec2( id.x, 5.0 ) ) < 0.16 )
        {
            if ( abs( f.x ) < 6.2 )
            {
                vec2 ti;
                float pe = tiles( gp, vec2( 6.2, 6.2 ), ti );
                c = mix( band1, band2, 0.4 + 0.3 * h12( ti ) ) * ( 1.0 - 0.3 * wline( pe, 0.25 ) );
                c = mix( c, glowCol * 0.8, wline( abs( f.x ) - 5.2, 0.5 ) );
                float lm = length( vec2( f.x, mod( gp.y, 46.0 ) - 23.0 ) );
                s.emit += mix( vec3( 1.0, 0.8, 0.5 ), glowCol, 0.3 ) * ( ( 1.0 - smoothstep( 0.6, 1.4, lm ) ) + exp( -lm * lm / 90.0 ) * 0.12 ) * ( 0.25 + night ) * form.z;
            }
        }
        else
        {
            float sl = step( abs( f.x ), 5.6 ) * step( 0.45, fract( gp.y / 4.1 ) );
            c = mix( c, mix( band0, rust, 0.4 ) * 0.75, sl * 0.8 );
            c = mix( c, band3 * 1.05, wline( abs( f.x ) - 3.4, 0.55 ) );
            // A switch: a track that swings over to its neighbour.
            float sw = floor( gp.y / 460.0 ), sy = mod( gp.y, 460.0 ) / 150.0;
            if ( h12( vec2( id.x, sw + 60.0 ) ) < 0.4 && sy < 1.0 )
            {
                float over = f.x - TR * ( sy * sy * ( 3.0 - 2.0 * sy ) );
                c = mix( c, band3 * 1.05, wline( abs( over ) - 3.4, 0.5 ) );
            }
            // Signals beside the rails.
            float sg = length( vec2( abs( f.x ) - 7.0, mod( gp.y + 60.0 * id.x, 204.0 ) - 102.0 ) );
            vec3 sc = h12( vec2( id.x, floor( ( gp.y + 60.0 * id.x ) / 204.0 ) + floor( time * 0.13 ) ) ) < 0.6 ? vec3( 1.0, 0.16, 0.1 ) : vec3( 0.2, 1.0, 0.45 );
            s.emit += sc * ( 1.0 - smoothstep( 0.6, 1.5, sg ) ) * 0.9 * form.z;
        }
    }
    s.alb = c;
}
)";

void railyardProps( PropPlace &p )
{
    // Bridges for the overhead line across the tracks.
    for ( float g = std::ceil( p.m_g0 / 152.0f ) * 152.0f; g < p.m_g0 + ChunkLen; g += 152.0f )
    {
        Color c = withAlpha( scaleColor( p.m_prop, 0.75f ), 0 );
        float h = p.m_height( 360.0f, g );
        for ( float x = p.m_x0 + 40; x < p.m_x1; x += 124.0f )
        {
            Vector2 w = { x, g };
            p.m_b.box( p.at( w, h + 10 ), { 0.9f, 10, 0.9f }, c, c, M_METAL, 0 );
            Vector2 mid = { w.x + 62.0f * exact::cos( p.m_turn ), w.y + 62.0f * exact::sin( p.m_turn ) };
            p.m_b.box( p.at( mid, h + 20 ), { 62.0f, 0.7f, 1.0f }, scaleColor( c, 1.25f ), c, M_METAL, 0 );
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Solar fields: tables of panels in rows, and rings of mirrors about a tower. form: rings, how clean, light in the tower.
// ---------------------------------------------------------------------------------------------------------------

constexpr float SolX = 268.0f, SolY = 226.0f;   ///< a field

const char *SolarFs = R"(
const vec2 SF = vec2( 268.0, 226.0 );
float fieldKind( vec2 b ) { return ihs( ivec2( b ), 241u ); }
// A panel at p: its height, its number, where on it (0..1).
float panel( vec2 p, out vec2 id, out vec2 f, out float kind )
{
    vec2 b = floor( p / SF ), q = p - ( b + 0.5 ) * SF, a = abs( q );
    kind = fieldKind( b );
    id = b * 100.0;
    f = vec2( 0.0 );
    if ( kind < form.x * 0.8 )
    {
        // Mirrors in rings: they look at the tower.
        float r = length( q ), ring = floor( ( r - 22.0 ) / 10.5 );
        if ( r < 32.5 || r > 106.0 ) return 0.0;
        float n = floor( ( 22.0 + ( ring + 0.5 ) * 10.5 ) * 6.2831853 / 12.0 ), sg = ( atan( q.y, q.x ) / 6.2831853 + 0.5 ) * n + 0.5 * mod( ring, 2.0 );
        id += vec2( floor( sg ), ring );
        f = vec2( fract( sg ), fract( ( r - 22.0 ) / 10.5 ) );
        vec2 e = min( f, 1.0 - f ) * vec2( 12.0, 10.5 );
        return e.x > 1.6 && e.y > 1.6 ? 3.0 + 2.4 * f.y : 0.0;
    }
    if ( a.x > 122.0 || a.y > 101.0 || a.x < 5.0 ) return 0.0;
    float row = floor( ( q.y + 101.0 ) / 14.4 ), y = q.y + 101.0 - row * 14.4;
    float x = ( q.x + 122.0 ) / 13.0;
    id += vec2( floor( x ), row );
    f = vec2( fract( x ), y / 9.6 );
    return y < 9.6 && h12( id + 3.0 ) > 0.012 ? 1.5 + 4.5 * f.y : 0.0;
}
float fine( vec2 p )
{
    vec2 id, f;
    float k;
    return panel( p, id, f, k );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 id, f;
    float kind, hh = panel( gp, id, f, kind );
    vec3 gn = s.n;
    relief2( s, gp, 0.8, 11.0, 1.0 );
    vec2 b = floor( gp / SF ), q = gp - ( b + 0.5 ) * SF, a = abs( q );
    bool ringF = kind < form.x * 0.8;
    vec3 c;
    if ( hh > 0.0 )
    {
        // Cells under glass: a sheen that turns with the row, dust where nobody has wiped.
        float u = h12( id + 9.0 );
        vec2 t = ringF ? normalize( q ) * 0.6 : vec2( 0.03 * ( u - 0.5 ), 0.42 );
        s.n = normalize( vec3( -t.x, 1.0, t.y ) );
        float sky = clamp( 0.35 + 0.5 * dot( t, sunP ) + 0.35 * vn( gp / 90.0 + vec2( time * 0.02, 0.0 ) ) + 0.12 * ( u - 0.5 ), 0.0, 1.0 );
        c = ringF ? mix( ambDown * 0.4 + band0 * 0.2, ambUp * 0.55 + band3 * 0.25, sky * sky ) : mix( vec3( 0.035, 0.055, 0.13 ), vec3( 0.16, 0.26, 0.48 ), sky );
        c = mix( c, glowCol2 * 0.25, 0.15 );
        if ( !ringF )
        {
            vec2 g = fract( f * vec2( 4.0, 3.0 ) );
            c = mix( c, vec3( 0.2, 0.22, 0.27 ), ( 1.0 - smoothstep( 0.02, 0.09, min( min( g.x, 1.0 - g.x ), min( g.y, 1.0 - g.y ) ) ) ) * 0.4 );
        }
        c = mix( c, band2 * 0.8, ( 1.0 - form.y ) * smoothstep( 0.45, 0.8, vn( gp / 14.0 + u ) ) * 0.7 );
        vec2 e = min( f, 1.0 - f ) * ( ringF ? vec2( 12.0, 10.5 ) - 3.0 : vec2( 13.0, 9.6 ) );
        c = mix( c, band3 * 0.7, 1.0 - smoothstep( 0.2, 0.7, min( e.x, e.y ) ) );
        s.spec = 0.75;
        s.gloss = 90.0;
        s.ao = 1.0;
    }
    else
    {
        // The ground between: gravel, cable ducts, service tracks round the field.
        c = mix( band0, band2, 0.3 + 0.5 * fbm3( gp / 30.0 ) ) * ( 0.8 + 0.3 * vn( gp / 2.6 ) );
        c = mix( c, treeCol * ( 0.6 + 0.6 * vn( gp / 2.0 ) ), smoothstep( 0.55, 0.7, fbm3( gp / 19.0 + 5.0 ) ) * 0.55 );
        vec2 e = SF * 0.5 - a;
        float st = min( e.x, e.y );
        if ( st < 8.0 )
        {
            c = mix( paveCol, band2, 0.4 ) * ( 0.8 + 0.25 * vn( gp / 3.0 ) );
            c *= 1.0 - 0.25 * step( abs( st - 4.0 ), 1.0 );
        }
        c = mix( c, band0 * 0.6, wline( a.x - 2.5, 0.6 ) * ( ringF ? 0.0 : 1.0 ) );
        vec2 iv = vec2( a.x, mod( q.y + 101.0, 43.2 ) - 21.0 );
        if ( !ringF && max( iv.x - 3.4, abs( iv.y ) - 4.4 ) < 0.0 )
        {
            c = band3 * 0.8;
            s.emit += glowCol2 * ( 1.0 - smoothstep( 0.5, 1.1, length( iv - vec2( 1.5, 2.5 ) ) ) ) * 0.8;
        }
        if ( ringF )
        {
            float r = length( q );
            if ( r < 24.0 ) { c = paveCol * ( 0.85 + 0.2 * vn( gp / 2.0 ) ); c = mix( c, band3, wline( r - 20.0, 0.8 ) ); }
            c = mix( c, mix( glowCol, vec3( 1.0, 0.95, 0.85 ), 0.5 ), exp( -r * r / 190.0 ) * 0.2 * form.z );
        }
        s.ao = 0.8;
    }
    s.alb = c;
}
)";

void solarProps( PropPlace &p )
{
    p.cells( SolX, SolY, [&]( int ix, int iy, Vector2 w ) {
        if ( hashf( ix, iy, p.m_shape.m_seed + 241u ) >= p.m_shape.m_form[0] * 0.8f ) return;
        // The tower the mirrors look at: its receiver burns.
        float h = p.m_height( w.x, w.y ), k = hashf( ix, iy, p.m_shape.m_seed + 242u ), H = 62.0f + 30.0f * k;
        p.m_b.cast( h );
        Color c = withAlpha( p.m_peak, 0 );
        p.m_b.cylinder( p.at( w, h ), 9, 4.5f, H, 12, scaleColor( c, 0.8f ), c, M_METAL, M_METAL, k );
        p.m_b.cylinder( p.at( w, h + H ), 6, 6, 9, 12, withAlpha( mixColor( p.m_glow, WHITE, 0.35f ), (int)( 150 * p.m_shape.m_form[2] ) ), scaleColor( c, 0.5f ), M_LAMP, M_METAL, k, 0.0f, -0.7f );
        p.m_b.cylinder( p.at( w, h + H + 9 ), 4.5f, 3.5f, 5, 12, c, scaleColor( c, 0.7f ), M_METAL, M_METAL, k );
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// Pipes: bundles crossing over and under each other above a grating, valves, vessels. form: how dense, colour, leaks of light.
// ---------------------------------------------------------------------------------------------------------------

const char *PipesFs = R"(
// A bundle along x at v across it: the height of its pipes, which one, where on it.
float bundle( float v, float u, float seed, out float id, out float w, out float R )
{
    float B = 118.0, b = floor( v / B ), k = h12( vec2( b, seed ) );
    float y = v - ( b + 0.5 ) * B - 24.0 * ( k - 0.5 );
    id = b * 10.0;
    w = 0.0;
    R = 1.0;
    if ( h12( vec2( b, seed + 5.0 ) ) > 0.45 + 0.55 * form.x ) return -1.0;
    // One fat, some thin, side by side.
    float at = -30.0 - 14.0 * form.x;
    for ( int i = 0; i < 6; ++i )
    {
        float r = 2.6 + 9.0 * pow( h12( vec2( b * 7.0 + float( i ), seed + 9.0 ) ), 2.5 );
        if ( abs( y - at - r ) < r ) { id += float( i ); w = ( y - at - r ) / r; R = r; return r * ( 0.7 + sqrt( max( 0.0, 1.0 - w * w ) ) ); }
        at += 2.0 * r + 1.4;
        if ( at > 34.0 + 14.0 * form.x ) break;
    }
    return -1.0;
}
float fine( vec2 p )
{
    float i, w, R, a = bundle( p.y, p.x, 1.0, i, w, R ), b = bundle( p.x, p.y, 2.0, i, w, R );
    return max( max( a >= 0.0 ? a : 0.0, b >= 0.0 ? b + 15.0 : 0.0 ), 0.0 );
}
void coat( inout Surf s, inout vec3 c, float id, float w, float R, float u, float seed )
{
    float k = h12( vec2( id, seed + 20.0 ) ), k2 = h12( vec2( id, seed + 21.0 ) );
    vec3 paintP = k < 0.2 ? glowCol * 0.6 : k < 0.36 ? glowCol2 * 0.5 : k < 0.5 ? band3 : k < 0.75 ? band2 : band1;
    c = mix( band2, paintP, form.y );
    c *= 0.82 + 0.3 * vn( vec2( u / 17.0, w * 2.0 + id * 3.0 ) );
    // Flanges, bands, lagging in some places.
    float fl = abs( mod( u + 60.0 * k2, 74.0 ) - 37.0 );
    c = mix( c, band3 * 0.9, 1.0 - smoothstep( 1.6, 2.4, fl ) );
    c *= 1.0 - 0.5 * ( 1.0 - smoothstep( 0.2, 0.7, abs( fl - 2.6 ) ) );
    c = mix( c, mix( glowCol, vec3( 0.9 ), 0.3 ) * 0.6, step( abs( mod( u + 200.0 * k, 190.0 ) - 95.0 ), 5.0 ) * step( 0.5, k2 ) );
    float drip = smoothstep( 0.62, 0.8, vn( vec2( u / 5.0, id ) ) ) * step( 0.2, abs( w ) );
    c = mix( c, vec3( 0.22, 0.11, 0.05 ), drip * 0.45 );
    // A sight glass with the flow in it.
    float gl = step( abs( mod( u + 90.0 * k2, 231.0 ) - 115.0 ), 9.0 ) * step( abs( w ), 0.35 ) * step( k2, 0.5 );
    s.emit += mix( glowCol, glowCol2, step( 0.5, k ) ) * gl * form.z * ( 0.35 + 0.5 * smoothstep( 0.5, 1.0, sin( u * 0.7 - time * 6.0 ) ) );
    s.spec = 0.35;
    s.gloss = 34.0;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.6 );
    relief2( s, gp, 0.7, 26.0, 1.0 );
    float ia, wa, ra, ib, wb, rb, a = bundle( gp.y, gp.x, 1.0, ia, wa, ra ), b = bundle( gp.x, gp.y, 2.0, ib, wb, rb );
    vec3 c;
    if ( b >= 0.0 ) coat( s, c, ib, wb, rb, gp.y, 2.0 );
    else if ( a >= 0.0 ) { coat( s, c, ia, wa, ra, gp.x, 1.0 ); c *= 0.9; }
    else
    {
        // The floor: gratings over a dark shaft, plates, hazard edges, a lamp in a cage.
        vec2 pc = floor( gp / 59.0 ), pf = gp - pc * 59.0;
        float k = h12( pc + 3.0 );
        if ( k < 0.45 )
        {
            vec2 g = abs( fract( gp / 4.2 ) - 0.5 );
            float bar = max( smoothstep( 0.3, 0.38, g.x ), smoothstep( 0.4, 0.46, g.y ) );
            c = mix( vec3( 0.012, 0.014, 0.018 ), band2 * 0.5, bar );
            s.emit += glowCol * ( 1.0 - bar ) * 0.07 * form.z * smoothstep( 0.4, 0.9, vn( gp / 34.0 + time * 0.05 ) );
        }
        else c = mix( band0, band1, k ) * ( 0.75 + 0.35 * fbm3( gp / 13.0 ) );
        vec2 e = min( pf, 59.0 - pf );
        c = mix( c, band2 * 0.7, 1.0 - smoothstep( 1.4, 2.2, min( e.x, e.y ) ) );
        float lm = length( pf - 29.5 );
        s.emit += mix( vec3( 1.0, 0.8, 0.5 ), glowCol, 0.4 ) * step( 0.8, k ) * ( ( 1.0 - smoothstep( 1.0, 2.0, lm ) ) + exp( -lm * lm / 160.0 ) * 0.12 );
    }
    s.alb = c;
}
)";

void pipesProps( PropPlace &p )
{
    // Vessels, columns, valve wheels where no bundle runs.
    for ( int i = 0; i < 9; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y ), k = p.m_rng.unit(), r = p.m_rng.range( 6, 15 ), t = p.m_rng.range( 14, 44 );
        Color   c = withAlpha( scaleColor( mixColor( p.m_prop, p.m_peak, k * 0.5f ), 0.9f ), 0 );
        p.m_b.cast( h );
        p.m_b.cylinder( p.at( w, h ), r, r, t, 14, c, scaleColor( c, 0.8f ), M_METAL, M_METAL, k );
        p.m_b.dome( p.at( w, h + t ), r, r * 0.35f, scaleColor( c, 1.1f ), M_METAL, k, 14, 3 );
        p.m_b.cylinder( p.at( w, h + t * 0.72f ), r + 1.6f, r + 1.6f, 1.2f, 14, scaleColor( c, 0.6f ), scaleColor( c, 0.7f ), M_METAL, M_METAL, k );
        if ( k > 0.5f ) p.m_b.lamp( p.at( w, h + t + r * 0.36f ), 1.0f, { 255, 70, 40, 200 }, 0.6f, k );
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Glasshouses: long roofs side by side, beds under lamps of two colours. form: how many lit, growth, width.
// ---------------------------------------------------------------------------------------------------------------

const char *HydroFs = R"(
float houseAt( vec2 p, out vec2 id, out vec2 f, out float W )
{
    W = 36.0 + 22.0 * form.z;
    float L = 236.0, x = p.x / W, i = floor( x ), y = p.y / L + 0.37 * mod( i, 3.0 ), n = floor( y );
    id = vec2( i, n );
    f = vec2( ( x - i ) * W - W * 0.5, ( y - n ) * L );
    float hw = W * 0.5 - 4.5;
    if ( abs( f.x ) > hw || f.y < 13.0 || h12( id + 4.0 ) < 0.08 ) return 0.0;
    return 7.0 + 9.0 * ( 1.0 - abs( f.x ) / hw );
}
float fine( vec2 p )
{
    vec2 id, f;
    float W;
    return houseAt( p, id, f, W );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 id, f;
    float W, hh = houseAt( gp, id, f, W );
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.7 );
    relief2( s, gp, 0.8, 16.0, 1.0 );
    vec3 c;
    float k = h12( id + 9.0 ), lit = step( k, form.x );
    if ( hh > 0.0 )
    {
        // Through the glass: beds in rows, each house its own crop; ribs, a ridge, panes with a glint.
        float bed = f.x / ( W / 5.0 ), bi = floor( bed ), bf = abs( fract( bed ) - 0.5 );
        vec3 crop = k < 0.35 ? treeCol * 1.35 : k < 0.6 ? mix( treeCol, glowCol2, 0.4 ) : k < 0.8 ? mix( treeCol, glowCol, 0.45 ) : mix( treeCol, band3, 0.4 );
        float leaf = vn( gp / 2.6 + bi * 9.0 ) * 0.65 + vn( gp / 1.3 ) * 0.35;
        vec3 inside = mix( band0 * 0.6, crop * ( 0.55 + 0.8 * leaf ), smoothstep( 0.42, 0.36, bf ) * ( 0.35 + 0.65 * form.y ) );
        vec3 lamp = mix( vec3( 1.0, 0.35, 0.9 ), glowCol, 0.55 ) * step( 0.5, fract( k * 7.0 ) ) + mix( vec3( 1.0, 0.85, 0.55 ), glowCol2, 0.35 ) * step( fract( k * 7.0 ), 0.5 );
        float tube1 = ( 1.0 - smoothstep( 0.02, 0.09, bf ) ) * step( 0.18, fract( f.y / 13.0 ) );
        s.emit += lamp * lit * ( smoothstep( 0.45, 0.2, bf ) * leaf * 0.12 + tube1 * 0.3 );
        float pane = vn( gp / 30.0 + k * 9.0 );
        c = mix( inside, ambUp * 0.4 + band3 * 0.12, 0.22 + 0.22 * pane );
        float rib = 1.0 - smoothstep( 0.35, 0.8, abs( mod( f.y, 9.5 ) - 4.75 ) ), purl = 1.0 - smoothstep( 0.25, 0.6, abs( mod( abs( f.x ), 7.0 ) - 3.5 ) );
        c = mix( c, band3 * 0.85, max( rib, purl * 0.6 ) );
        c = mix( c, band3, 1.0 - smoothstep( 0.6, 1.2, abs( f.x ) ) );
        c = mix( c, band2 * 0.8, step( W * 0.5 - 5.8, abs( f.x ) ) + step( f.y, 15.0 ) );
        s.spec = 0.6;
        s.gloss = 80.0;
    }
    else
    {
        // Paths between, water butts, crates, a light over each door.
        c = mix( band1, band2, 0.4 * vn( gp / 9.0 ) + 0.2 ) * ( 0.8 + 0.25 * vn( gp / 2.1 ) );
        c = mix( c, treeCol * 0.7, smoothstep( 0.5, 0.65, fbm3( gp / 15.0 ) ) * 0.4 );
        vec2 bc = floor( gp / 8.0 ), bq = gp - ( bc + 0.5 ) * 8.0;
        if ( f.y < 11.0 && h12( bc ) < 0.3 ) c = mix( c, h12( bc + 1.0 ) < 0.5 ? band3 * 0.8 : mix( band1, glowCol2, 0.4 ), step( max( abs( bq.x ), abs( bq.y ) ), 2.7 ) );
        float d = length( vec2( f.x, f.y - 11.0 ) );
        s.emit += mix( vec3( 1.0, 0.8, 0.5 ), glowCol, 0.3 ) * ( ( 1.0 - smoothstep( 0.7, 1.5, d ) ) * 0.8 + exp( -d * d / 60.0 ) * 0.1 );
        s.ao = 0.7;
    }
    s.alb = c;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// A board: buses of traces turning at 45 degrees, chips with their legs, vias, pulses on their way. form: chips, how fine, light.
// ---------------------------------------------------------------------------------------------------------------

const char *CircuitFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float C = 78.0 - 30.0 * form.y;
    vec2 p = gp, b = floor( p / C ), q = p - ( b + 0.5 ) * C;
    float k = h12( b + 3.0 );
    vec3 board = mix( band0, band1, 0.35 + 0.4 * vn( gp / 70.0 ) ) * ( 0.94 + 0.06 * step( 0.5, fract( gp.x / 3.1 ) ) );
    vec3 c = board, metal = mix( band3, glowCol2, 0.2 );
    // Four tracks a side; each tile leads them straight on, or round a corner by a slant.
    float P = C / 8.0;
    float a, run, dist = 1e9, idt = 0.0, along = 0.0;
    bool flip2 = h12( b + 5.0 ) < 0.5;
    vec2 z = flip2 ? vec2( -q.x, q.y ) : q;
    if ( k < 0.62 )
    {
        // Corners: tracks that join two neighbouring sides, parallel to the diagonal.
        float t = ( z.x + z.y ) * 0.70710678, l = ( z.x - z.y ) * 0.70710678;
        for ( int i = 0; i < 4; ++i )
        {
            float o = ( float( i ) - 1.5 ) * P;   // where the track leaves the side
            // Side x = -C/2 at y = o  to side y = C/2 at x = -o ... mirrored for the other half.
            vec2 A = vec2( -C * 0.5, o ), B = vec2( o, -C * 0.5 );
            float cut = min( C * 0.5 + o, C * 0.5 ) * 0.55;
            float d1 = min( line2( z, A, A + vec2( C * 0.5 + o - cut * 0.0, 0.0 ) - vec2( cut, 0.0 ) ), min( line2( z, vec2( o - cut, o ), vec2( o, o - cut ) ), line2( z, vec2( o, o - cut ), B ) ) );
            float d2 = min( line2( -z, A, vec2( o - cut, o ) ), min( line2( -z, vec2( o - cut, o ), vec2( o, o - cut ) ), line2( -z, vec2( o, o - cut ), B ) ) );
            if ( d1 < dist ) { dist = d1; idt = float( i ); along = z.x - z.y; }
            if ( d2 < dist ) { dist = d2; idt = float( i ) + 4.0; along = z.y - z.x; }
        }
    }
    else
    {
        // Straight on both ways, one over the other.
        float oy = abs( mod( q.y + C * 0.5, P ) - P * 0.5 ) , ox = abs( mod( q.x + C * 0.5, P ) - P * 0.5 );
        oy = abs( q.y ) < 2.0 * P ? oy : 99.0;
        ox = abs( q.x ) < 2.0 * P ? ox : 99.0;
        float under = abs( q.y ) < 2.2 * P && abs( q.x ) < 2.2 * P ? 99.0 : 0.0;
        if ( oy < dist ) { dist = oy; idt = floor( ( q.y + C * 0.5 ) / P ); along = q.x; }
        if ( ox + under < dist ) { dist = ox + under; idt = 10.0 + floor( ( q.x + C * 0.5 ) / P ); along = q.y; }
    }
    float w = 1.5 - 0.5 * form.y, tr = 1.0 - smoothstep( w - 0.4, w + 0.4, dist );
    float seg2 = h12( b * 3.0 + idt );
    c = mix( c, metal * ( 0.5 + 0.25 * seg2 ), tr );
    c *= 1.0 - 0.35 * ( 1.0 - smoothstep( w + 0.3, w + 1.4, dist ) ) * ( 1.0 - tr );
    float pulse = smoothstep( 0.9, 1.0, sin( along * 0.05 - time * ( 1.5 + 2.0 * seg2 ) + seg2 * 40.0 ) );
    s.emit += mix( glowCol, glowCol2, step( 0.55, seg2 ) ) * tr * ( 0.05 + 0.75 * pulse ) * form.z * step( 0.3, seg2 );
    // Chips: larger than a tile, legs all round, a mark, a die that breathes.
    vec2 B2 = vec2( 3.0 * C, 2.0 * C ), g = floor( p / B2 ), r = p - ( g + 0.5 ) * B2;
    float kc = h12( g + 41.0 );
    s.spec = 0.25 * tr + 0.1;
    s.gloss = 44.0;
    if ( kc < form.x )
    {
        vec2 sz = vec2( C * ( 0.55 + 0.5 * fract( kc * 7.0 ) ), C * ( 0.42 + 0.3 * fract( kc * 13.0 ) ) );
        float d = box2( r, sz );
        vec2 a2 = abs( r ) - sz;
        float runL = a2.x > a2.y ? r.y : r.x, leg = step( 0.45, fract( runL / 4.4 ) );
        if ( d < 8.0 ) c = mix( c, board * 0.7, 1.0 - smoothstep( 6.0, 8.0, d ) );
        c = mix( c, metal * 0.85, leg * step( 0.0, d ) * step( d, 5.5 ) * step( min( a2.x, a2.y ), -2.0 ) );
        if ( d < 0.0 )
        {
            c = band0 * ( 0.5 + 0.15 * vn( gp / 2.0 ) );
            float in2 = box2( r, sz * 0.52 );
            c = mix( c, band2 * 0.55, 1.0 - smoothstep( 0.3, 1.0, abs( in2 ) ) );
            if ( in2 < 0.0 )
            {
                vec2 di = floor( r / 3.4 );
                float on = step( 0.5, h12( di + g * 9.0 ) );
                c = mix( band0, mix( glowCol, band2, 0.5 ) * 0.6, on * 0.6 );
                s.emit += mix( glowCol, glowCol2, h12( di ) ) * on * step( 0.75, h12( di + floor( time * 2.0 + h12( di ) * 9.0 ) ) ) * 0.4 * form.z;
            }
            c = mix( c, band3 * 0.7, 1.0 - smoothstep( 1.0, 1.7, length( r - sz * vec2( -0.85, 0.8 ) ) ) );
            c = mix( c, band2 * 0.8, 1.0 - smoothstep( 0.3, 1.0, abs( d ) ) );
            s.n = normalize( s.n + vec3( r.x / sz.x, 0.0, -r.y / sz.y ) * 0.35 * smoothstep( -3.0, 0.0, d ) );
        }
        else
        {
            float ds = box2( r + sunP * 5.0, sz );
            s.sun *= ds < 0.0 ? 0.4 : 1.0;
        }
        if ( d < 5.5 ) s.emit *= d < 0.0 ? 1.0 : 0.0;
    }
    // Vias: a ring round a hole.
    vec2 vc = floor( gp / ( P * 2.0 ) ), vq = gp - ( vc + 0.5 ) * P * 2.0;
    float vr = length( vq );
    if ( h12( vc + 7.0 ) < 0.09 && dist > w + 1.0 )
    {
        c = mix( c, metal, 1.0 - smoothstep( 2.6, 3.2, vr ) );
        c = mix( c, vec3( 0.01 ), 1.0 - smoothstep( 1.0, 1.5, vr ) );
    }
    s.alb = c;
}
)";

void circuitProps( PropPlace &p )
{
    // Coils, capacitors standing up.
    for ( int i = 0; i < 12; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y ), k = p.m_rng.unit(), r = p.m_rng.range( 3, 8 );
        Color   c = withAlpha( mixColor( p.m_prop, p.m_high, k ), 0 );
        if ( k < 0.5f )
        {
            p.m_b.cast( h );
            p.m_b.cylinder( p.at( w, h ), r, r, r * p.m_rng.range( 1.2f, 2.6f ), 14, c, scaleColor( mixColor( p.m_mid, p.m_high, 0.6f ), 1.1f ), M_METAL, M_METAL, k );
            p.m_b.cast( -1e9f );
        }
        else
            for ( int j = 0; j < 3; ++j )
            {
                Vector2 q = p.world( { p.pattern( w ).x + j * r * 1.7f, p.pattern( w ).y } );
                p.m_b.box( p.at( q, h + r * 0.5f ), { r * 0.5f, r * 0.5f, r * 1.1f }, scaleColor( c, 1.1f ), c, M_METAL, k );
            }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Settling tanks: round ones with a turning arm, long ones that bubble, pipes between. form: how many round, foulness, light.
// ---------------------------------------------------------------------------------------------------------------

const char *BasinsFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 B = vec2( 184.0, 172.0 ), b = floor( gp / B ), q = gp - ( b + 0.5 ) * B;
    float k = h12( b + 3.0 ), k2 = h12( b + 8.0 );
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.7 );
    vec2 id;
    float pe = tiles( gp, vec2( 15.0, 15.0 ), id );
    vec3 c = mix( band1, band2, 0.3 + 0.35 * h12( id ) ) * ( 1.0 - 0.3 * wline( pe, 0.3 ) ) * ( 0.85 + 0.2 * fbm3( gp / 24.0 ) );
    vec3 foul = mix( waterCol * 1.4, mix( band0, glowCol, 0.3 ), form.y * k2 );
    vec3 warm = mix( vec3( 1.0, 0.8, 0.5 ), glowCol, 0.3 );
    float grass = step( 0.6, k2 );
    c = mix( c, treeCol * ( 0.75 + 0.4 * vn( gp / 2.6 ) ), grass * smoothstep( 72.0, 74.0, max( abs( q.x ) - 8.0, abs( q.y ) ) ) );
    // Mains from basin to basin.
    float mx = abs( abs( q.y ) - 78.0 ), my = abs( abs( q.x ) - 85.0 );
    float pd = min( mx, my );
    if ( pd < 3.4 )
    {
        float t = pd / 3.4, side = mx < my ? sign( abs( q.y ) - 78.0 ) * sign( q.y ) : sign( abs( q.x ) - 85.0 ) * sign( q.x );
        s.n = normalize( mx < my ? vec3( 0.0, 1.0, -side * t * 1.4 ) : vec3( side * t * 1.4, 1.0, 0.0 ) );
        c = mix( band2, glowCol2, 0.2 ) * ( 0.9 + 0.2 * step( 0.9, fract( ( mx < my ? gp.x : gp.y ) / 23.0 ) ) );
        s.spec = 0.3;
    }
    if ( k < 0.25 + 0.65 * form.x )
    {
        // Round: a rim to walk on, the overflow's teeth, the scum turning slowly under the arm.
        float R = 52.0 + 18.0 * fract( k * 9.0 ), r = length( q ), a = atan( q.y, q.x );
        float arm = a - time * ( 0.12 + 0.1 * k2 );
        vec2 z = turn2( q, time * ( 0.12 + 0.1 * k2 ) );
        if ( r < R + 5.0 )
        {
            if ( r > R )
            {
                c = band3 * ( 0.85 + 0.1 * vn( gp / 3.0 ) );
                float rail = wline( r - R - 0.9, 0.35 ) + wline( r - R - 4.2, 0.35 );
                c = mix( c, glowCol * 0.8, clamp( rail, 0.0, 1.0 ) * 0.8 );
            }
            else if ( r > R - 8.0 )
            {
                c = r > R - 3.0 ? band0 * 0.5 : r > R - 4.6 ? band3 * step( 0.4, fract( a / 6.2831853 * floor( R * 1.6 ) ) ) : waterCol * 0.9;
                s.ao = 0.7;
            }
            else
            {
                float wake = fract( ( arm + 3.14159 ) / 6.2831853 * 1.0 );
                s.n = waveNormal( gp, 0.12 );
                c = mix( foul, foul * 0.5, smoothstep( R - 8.0, 0.0, r ) );
                float scum = smoothstep( 0.45, 0.75, vn( vec2( r / 7.0, arm * 3.0 ) ) * 0.6 + vn( z / 9.0 ) * 0.4 + 0.25 * wake * form.y );
                c = mix( c, mix( band2, foul, 0.4 ), scum * 0.6 * form.y );
                s.spec = 0.45 * ( 1.0 - scum * form.y );
                s.gloss = 170.0;
                float sh = abs( z.y + 4.0 );
                s.sun *= sh < 2.2 ? 0.5 : 1.0;
            }
            if ( abs( z.y ) < 2.2 && r < R + 4.0 )
            {
                c = band3 * ( 0.7 + 0.3 * step( 0.3, fract( z.x / 4.0 ) ) );
                s.n = vec3( 0.0, 1.0, 0.0 );
                s.spec = 0.15;
            }
            if ( r < 7.0 ) c = band2 * ( 0.7 + 0.3 * r / 7.0 );
            s.emit += warm * ( 1.0 - smoothstep( 0.8, 1.8, length( z - vec2( R + 2.0, 0.0 ) ) ) ) * form.z;
        }
    }
    else
    {
        // Long: lanes with baffles, air boiling up in them.
        vec2 a = abs( q ) - vec2( 74.0, 64.0 );
        if ( max( a.x, a.y ) < 0.0 )
        {
            float lane = ( q.y + 64.0 ) / 21.333, li = floor( lane ), lf = abs( fract( lane ) - 0.5 ) * 21.333;
            bool wall = lf > 8.8 || max( a.x, a.y ) > -2.4;
            if ( wall ) c = band3 * 0.85;
            else
            {
                float dirL = mod( li, 2.0 ) * 2.0 - 1.0, bub = 0.0;
                vec2 u = gp + vec2( time * 5.0 * dirL, 0.0 );
                vec2 ci, cr, f = near2( u / 3.4 + vec2( 0.0, sin( time + u.x * 0.3 ) * 0.2 ), 0.9, ci, cr );
                float stage = clamp( ( q.x * dirL + 74.0 ) / 148.0, 0.0, 1.0 );
                bub = ( 1.0 - smoothstep( 0.15, 0.4, f.x ) ) * smoothstep( 1.0, 0.35, stage );
                c = mix( mix( foul, waterCol * 1.3, stage ), band3 * 0.9, bub * 0.55 );
                s.n = waveNormal( gp * 2.0, 0.5 );
                s.spec = 0.35;
                s.gloss = 120.0;
                c = mix( c, band2 * 0.8, step( abs( mod( q.x, 37.0 ) - 18.0 ), 0.9 ) * step( ( mod( floor( q.x / 37.0 ), 2.0 ) - 0.5 ) * ( fract( lane ) - 0.5 ), 0.12 ) );
            }
            s.ao = 0.85;
        }
        else c = mix( c, band3, wline( max( a.x, a.y ) - 2.5, 0.5 ) * 0.6 );
    }
    s.alb = c;
}
)";

void basinsProps( PropPlace &p )
{
    p.cells( 184.0f, 172.0f, [&]( int ix, int iy, Vector2 ) {
        // A pump house at the corner of a plot.
        float k = hashf( ix, iy, p.m_shape.m_seed + 251u );
        if ( k > 0.55f ) return;
        Vector2 w = p.world( { ( ix + 0.02f ) * 184.0f, ( iy + 0.02f ) * 172.0f } );
        if ( !p.inside( w ) ) return;
        float h = p.m_height( w.x, w.y );
        Color c = withAlpha( scaleColor( p.m_prop, 0.7f + k ), 0 );
        p.m_b.cast( h );
        p.m_b.gable( p.at( w, h + 6 ), { 13, 6, 9 }, 6, scaleColor( c, 0.8f ), c, M_BUILDING, M_METAL, k );
        p.m_b.cylinder( p.at( { w.x + 20, w.y }, h ), 5, 5, 15, 12, scaleColor( c, 1.15f ), c, M_METAL, M_METAL, k );
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// A tank farm: great drums in walled squares, stairs winding up, racks of pipes. form: size, spills, light.
// ---------------------------------------------------------------------------------------------------------------

constexpr float FarmX = 176.0f, FarmY = 168.0f;

const char *TankfarmFs = R"(
#define OWN_THING
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 B = vec2( 176.0, 168.0 ), b = floor( gp / B ), q = gp - ( b + 0.5 ) * B, a = abs( q ), e = B * 0.5 - a;
    float st = min( e.x, e.y ), k = h12( b + 2.0 );
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.8 );
    vec3 c;
    vec3 warm = mix( vec3( 1.0, 0.8, 0.5 ), glowCol, 0.4 );
    if ( st > 21.0 )
    {
        // Inside the bund: a tray, stained, a drain in its corner.
        vec2 id;
        float pe = tiles( gp, vec2( 26.0, 26.0 ), id ), in1 = st - 21.0;
        c = mix( band0, band1, 0.4 + 0.3 * h12( id ) ) * ( 1.0 - 0.3 * wline( pe, 0.35 ) ) * ( 0.8 + 0.3 * fbm3( gp / 17.0 ) );
        float spill = smoothstep( 0.6 - 0.25 * form.y, 0.7 - 0.2 * form.y, fbm3( gp / 36.0 + k * 20.0 ) );
        c = mix( c, band0 * 0.35, spill * 0.8 );
        s.spec = 0.5 * spill;
        s.gloss = 90.0;
        c = mix( c, c * 0.45, 1.0 - smoothstep( 0.0, 9.0, dot( vec2( e.x * sign( q.x ), e.y * sign( q.y ) ), vec2( 0.0 ) ) + in1 ) );
        // Feeders from the wall to the drum.
        c = mix( c, band2, ( 1.0 - smoothstep( 1.6, 2.2, abs( q.x - 11.0 ) ) ) * step( q.y, 0.0 ) + ( 1.0 - smoothstep( 1.0, 1.6, abs( q.x - 17.0 ) ) ) * step( q.y, 0.0 ) );
        s.ao = 0.8;
    }
    else if ( st > 16.5 )
    {
        c = band2 * ( 0.9 + 0.15 * vn( gp / 4.0 ) );
        c = mix( c, mix( vec3( 0.5, 0.38, 0.06 ), vec3( 0.04 ), step( 0.5, fract( ( gp.x + gp.y ) / 8.0 ) ) ), step( abs( st - 18.7 ), 0.9 ) );
    }
    else
    {
        // Ways between, with a rack of pipes along one side.
        c = paveCol * ( 0.75 + 0.25 * vn( gp / 2.4 ) );
        bool ns = e.x < e.y;
        float run = ns ? gp.y : gp.x, off = ns ? q.x - sign( q.x ) * 88.0 : q.y - sign( q.y ) * 84.0;
        float pd = abs( off - 8.0 );
        if ( pd < 6.0 )
        {
            float t = mod( off - 2.0, 3.0 ) / 1.5 - 1.0;
            float idp = floor( ( off - 2.0 ) / 3.0 );
            c = mix( band2, h12( vec2( idp, 3.0 ) ) < 0.4 ? glowCol * 0.6 : band3, 0.55 ) * ( 0.6 + 0.4 * sqrt( max( 0.0, 1.0 - t * t ) ) );
            c = mix( c, band0, step( abs( mod( run, 31.0 ) - 15.0 ), 1.2 ) * 0.6 );
            s.spec = 0.3;
        }
        else c = mix( c, band3 * 0.7, wline( off + 6.0, 0.4 ) * step( 0.5, fract( run / 9.0 ) ) );
        float lm = length( vec2( off + 13.5, mod( run, 42.0 ) - 21.0 ) );
        s.emit += warm * ( ( 1.0 - smoothstep( 0.7, 1.5, lm ) ) + exp( -lm * lm / 110.0 ) * 0.12 ) * form.z * ( 0.3 + night );
    }
    s.alb = c;
}
void thing( inout Surf s )
{
    // The drums: plates in rings up their sides, the lid with a rail, a number; the stair is drawn as a slanting line.
    vec3 base = fragColor.rgb;
    s.spec = 0.25;
    s.gloss = 30.0;
    if ( s.n.y > 0.6 )
    {
        float R = fragTan.x, r = length( fragUv ), a = atan( fragUv.y, fragUv.x );
        s.alb = base * ( 0.9 + 0.12 * vn( fragUv / 7.0 + fragMat.y * 30.0 ) );
        s.alb *= 1.0 - 0.3 * wline( abs( fract( a / 6.2831853 * 12.0 ) - 0.5 ) * r * 0.52, 0.4 ) * step( 4.0, r );
        s.alb *= 1.0 - 0.35 * wline( r - R * 0.55, 0.5 );
        s.alb = mix( s.alb, glowCol * 0.8, wline( r - R + 1.4, 0.45 ) );
        s.alb = mix( s.alb, band0, ( 1.0 - smoothstep( 3.0, 3.8, r ) ) * 0.7 );
        // Floating lids: some lie low, in their own shadow.
        float low = step( 0.55, fract( fragMat.y * 9.0 ) );
        vec2 l = normalize( vec2( -sunDir.x, sunDir.z ) );
        float sh = smoothstep( 0.0, 3.0, length( fragUv + l * 9.0 ) - R + 2.0 ) * low;
        s.sun *= 1.0 - 0.75 * sh;
        s.alb *= 1.0 - 0.25 * low;
        s.emit += glowCol * ( 1.0 - smoothstep( 0.8, 1.6, length( fragUv - vec2( 0.0, R * 0.55 ) ) ) ) * step( fract( time * 0.6 + fragMat.y ), 0.4 ) * form.z;
    }
    else s.alb = base * ( 0.8 + 0.2 * step( 0.12, fract( fragUv.y / 5.0 ) ) ) * ( 0.85 + 0.25 * vn( fragUv / 6.0 ) );
}
)";

void tankfarmProps( PropPlace &p )
{
    p.cells( FarmX, FarmY, [&]( int ix, int iy, Vector2 w ) {
        Rng q;
        q.seed( hash2( ix, iy, p.m_shape.m_seed + 261u ) );
        float h = p.m_height( w.x, w.y ), k = q.unit();
        p.m_b.cast( h );
        auto  drum = [&]( Vector2 at, float R, float H ) {
            float u = q.unit();
            Color c = withAlpha( mixColor( p.m_peak, u < 0.3f ? p.m_glow : u < 0.55f ? p.m_high : p.m_prop, 0.35f ), 0 );
            if ( !p.m_b.stands( at.x, -( at.y - p.m_g0 ) ) ) return;
            p.m_b.cylinder( p.at( at, h ), R, R, H, 26, c, scaleColor( c, 1.1f ), M_THING, M_THING, u );
            // Its lid needs a place from the middle: the last vertices are the centre and its rim.
            p.m_b.discUv( 28, R, Pi * 2 / 26.0f );
            // The stair.
            for ( int i = 0; i < 9; ++i )
            {
                float   a = u * 6.28f + i * 0.17f;
                Vector2 st = { at.x + ( R + 1.6f ) * exact::cos( a ), at.y + ( R + 1.6f ) * exact::sin( a ) };
                p.m_b.box( p.at( st, h + ( i + 0.5f ) * H / 9.0f ), { 1.9f, 0.8f, 1.9f }, withAlpha( p.m_low, 0 ), withAlpha( p.m_low, 0 ), M_METAL, 0 );
            }
        };
        float big = 0.75f + 0.5f * p.m_shape.m_form[0];
        if ( k < 0.5f ) drum( w, q.range( 38, 46 ) * std::min( big, 1.1f ), q.range( 17, 27 ) );
        else if ( k < 0.8f )
            for ( int i = 0; i < 4; ++i )
            {
                Vector2 o = p.pattern( w );
                drum( p.world( { o.x + ( i & 1 ? 25.0f : -25.0f ), o.y + ( i & 2 ? 22.0f : -22.0f ) } ), q.range( 15, 19 ), q.range( 15, 30 ) );
            }
        else
        {
            // Spheres on legs.
            for ( int i = -1; i <= 1; i += 2 )
            {
                Vector2 o = p.pattern( w ), at = p.world( { o.x + 27.0f * i, o.y } );
                Color   c = withAlpha( p.m_peak, 0 );
                p.m_b.cylinder( p.at( at, h ), 13, 21, 15, 18, scaleColor( c, 0.55f ), c, M_METAL, M_METAL, k );
                p.m_b.dome( p.at( at, h + 15 ), 21, 20, c, M_METAL, k, 20, 6 );
                p.m_b.lamp( p.at( at, h + 36 ), 1.0f, { 255, 70, 40, 200 }, 0.5f, k );
            }
        }
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// A gorge: walls that rise in steps on both sides, a floor with rails and lamps. form: 0 a mine's timber and steel ..
// 1 grown crystal, how narrow, light.
// ---------------------------------------------------------------------------------------------------------------

float gorgeMid( float g, uint32_t seed ) { return 360.0f + 74.0f * exact::sin( g * 0.0026f + ( seed % 7 ) ) + 34.0f * exact::sin( g * 0.0071f ); }

float gorgeH( float x, float g, const SurfaceShape &s )
{
    float half = 255.0f - 95.0f * s.m_form[1] + 26.0f * vnoise( 0.5f, g * 0.006f, s.m_seed + 3u );
    float d = std::fabs( x - gorgeMid( g, s.m_seed ) ) - half + 22.0f * vnoise( x * 0.012f, g * 0.02f, s.m_seed + 4u );
    float floorH = -0.25f * s.m_relief + 4.0f * vnoise( x * 0.02f, g * 0.02f, s.m_seed + 5u );
    if ( d <= 0.0f ) return floorH;
    float step1 = d / 46.0f, n = std::floor( step1 ), f = step1 - n;
    return floorH + ( n + smooth( 0.0f, 0.3f, f ) ) * s.m_relief * 0.42f * ( 0.85f + 0.3f * vnoise( x * 0.01f, g * 0.012f, s.m_seed + 6u ) );
}

const char *GorgeFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float mid = 360.0 + 74.0 * sin( gp.y * 0.0026 + float( seedI - ( seedI / 7 ) * 7 ) ) + 34.0 * sin( gp.y * 0.0071 );
    float x = gp.x - mid, up = h + relief * 0.25, steep = smoothstep( 0.25, 0.6, 1.0 - s.n.y );
    float wallK = smoothstep( 4.0, 9.0, up );
    vec3 warm = mix( vec3( 1.0, 0.76, 0.42 ), glowCol, 0.35 + 0.65 * form.x );
    // Rock with the marks of the cutters, or crystal grown in prisms.
    vec2 id, rel, f = near2( vec2( gp.x, gp.y ) / ( form.x > 0.5 ? vec2( 17.0, 21.0 ) : vec2( 30.0, 26.0 ) ), 0.95, id, rel );
    float k = h12( id + 3.0 ), e = f.y - f.x;
    vec2 t = h22( id + 8.0 ) - 0.5;
    vec3 rock = mix( band0, band3, 0.2 + 0.45 * k + 0.25 * fbm3( gp / 26.0 ) ) * ( 0.8 + 0.4 * vn( gp / 3.0 ) );
    rock *= 0.85 + 0.2 * step( 0.5, fract( ( gp.y + up * 1.5 ) / 5.0 ) ) * ( 1.0 - form.x );
    vec3 facet = mix( band1 * 0.5, band3, pow( clamp( 0.5 + dot( t, sunP ) * 1.4, 0.0, 1.0 ), 2.0 ) );
    vec3 wallC = mix( rock, facet, form.x );
    wallC *= 0.65 + 0.35 * smoothstep( 0.0, 0.2, e );
    s.n = normalize( s.n + vec3( t.x, 0.0, -t.y ) * mix( 0.5, 1.3, form.x ) );
    s.emit += glowCol2 * form.x * form.z * ( 1.0 - smoothstep( 0.0, 0.1, e ) ) * step( 0.6, k ) * ( 0.25 + 0.4 * smoothstep( 0.6, 1.0, sin( time * 0.9 + gp.y * 0.02 + k * 9.0 ) ) ) * wallK;
    // The floor: ballast or plates, two tracks, a gutter, cables.
    vec2 pid;
    float pe = tiles( gp, vec2( 34.0, 23.0 ), pid );
    vec3 plate = mix( band0, band1, 0.4 + 0.5 * h12( pid ) ) * ( 1.0 - 0.45 * wline( pe, 0.4 ) );
    vec3 flr = mix( mix( band1, band2, h12( floor( gp / 1.8 ) ) ) * ( 0.7 + 0.5 * fbm3( gp / 15.0 ) ), plate, step( 0.5, form.x ) );
    float tk = abs( abs( x ) - 34.0 );
    flr = mix( flr, band0 * 0.8, step( tk, 9.0 ) * step( 0.5, fract( gp.y / 5.6 ) ) * ( 1.0 - form.x ) * 0.7 );
    flr = mix( flr, band3, wline( tk - 5.4, 0.7 ) );
    s.emit += glowCol * form.x * form.z * wline( abs( x ), 1.1 ) * ( 0.25 + 0.75 * smoothstep( 0.9, 1.0, fract( gp.y / 160.0 - time * 0.6 ) ) );
    // Hubs in the floor of the grown one: nodes that share the current out.
    vec2 nq = vec2( x, mod( gp.y, 310.0 ) - 155.0 );
    float nr = length( nq );
    if ( form.x > 0.5 && nr < 26.0 )
    {
        flr = band2 * ( 0.6 + 0.4 * step( 0.5, fract( atan( nq.y, nq.x ) / 6.2831853 * 12.0 ) ) );
        s.emit += glowCol * ( wline( nr - 24.0, 0.9 ) + wline( nr - 12.0, 0.6 ) + ( 1.0 - smoothstep( 0.0, 9.0, nr ) ) * 0.4 ) * form.z * ( 0.6 + 0.3 * sin( time * 2.0 ) );
    }
    vec3 c = mix( flr, wallC, wallK );
    // Ribs of steel across the whole of it, lamps on them; benches' edges catch the light.
    float ry = abs( mod( gp.y, 124.0 ) - 62.0 );
    if ( ry < 5.0 && form.x < 0.5 )
    {
        c = mix( c, band3 * ( 0.6 + 0.25 * step( 0.4, fract( gp.x / 7.0 ) ) ), 1.0 - smoothstep( 3.6, 4.6, ry ) );
        s.n = normalize( mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.7 ) );
        s.spec = 0.25;
    }
    vec2 lq = vec2( mod( gp.x - mid + 1000.0, 68.0 ) - 34.0, ry );
    float lm = length( lq );
    s.emit += warm * ( ( 1.0 - smoothstep( 1.0, 2.1, lm ) ) + exp( -lm * lm / 240.0 ) * 0.13 ) * form.z * ( 1.0 - 0.75 * form.x );
    s.alb = c;
    s.spec = max( s.spec, 0.55 * form.x * wallK );
    s.gloss = 50.0;
    s.ao = mix( 0.62, 1.0, smoothstep( 0.0, relief * 1.6, up ) ) * ( 1.0 - 0.3 * steep );
}
)";

void gorgeProps( PropPlace &p )
{
    bool crystal = p.m_shape.m_form[0] > 0.5f;
    for ( int i = 0; i < 16; ++i )
    {
        Vector2 q = { 0, p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   side = p.m_rng.chance( 0.5f ) ? 1.0f : -1.0f;
        q.x = gorgeMid( q.y, p.m_shape.m_seed ) + side * p.m_rng.range( 215.0f, 420.0f );
        Vector2 w = p.m_turn == 0.0f && p.m_size == 1.0f ? q : p.world( q );
        float   h = p.m_height( w.x, w.y ), k = p.m_rng.unit();
        if ( crystal )
        {
            // Spires leaning out over the way.
            int n = 2 + p.m_rng.below( 3 );
            for ( int j = 0; j < n; ++j )
            {
                float r = p.m_rng.range( 3.5f, 8.0f ), t = r * p.m_rng.range( 4, 8 );
                Color c = withAlpha( mixColor( p.m_mid, p.m_peak, p.m_rng.unit() * 0.8f ), (int)( 26 * p.m_shape.m_form[2] ) );
                p.m_b.cylinder( p.at( { w.x + p.m_rng.range( -14, 14 ), w.y + p.m_rng.range( -14, 14 ) }, h - 3 ), r, r * 0.1f, t, 6, c, c, M_METAL, M_METAL, k, p.m_rng.range( 0, 1 ) );
            }
        }
        else
        {
            Color c = withAlpha( scaleColor( p.m_prop, 0.6f + 0.5f * k ), 0 );
            if ( k < 0.5f ) p.m_b.box( p.at( w, h + 5 ), { p.m_rng.range( 6, 13 ), 5, p.m_rng.range( 5, 10 ) }, scaleColor( c, 1.15f ), c, M_BUILDING, k );
            else if ( k < 0.8f ) p.m_b.cylinder( p.at( w, h ), 5, 5, 13, 12, c, scaleColor( c, 0.7f ), M_METAL, M_METAL, k );
            else
            {
                p.m_b.box( p.at( w, h + 14 ), { 1, 14, 1 }, c, c, M_METAL, k );
                p.m_b.lamp( p.at( w, h + 28.5f ), 1.3f, withAlpha( p.m_glow, 210 ), 0.0f, k );
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// The arcs of a ring wider than a world: band behind band, the dark between them, struts, lights running. form: how wide
// the gaps, struts, light.
// ---------------------------------------------------------------------------------------------------------------

float arcsH( float x, float g, const SurfaceShape &s )
{
    float y = g + 0.00042f * ( x - 360.0f ) * ( x - 360.0f ), P = 310.0f, b = y - std::floor( y / P ) * P;
    float W = P * ( 0.86f - 0.42f * s.m_form[0] );
    return b < W ? ( hashf( (int)std::floor( y / P ), 3, s.m_seed ) - 0.3f ) * 0.5f * s.m_relief : -s.m_relief * 1.2f;
}

const char *ArcsFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float y = gp.y + 0.00042 * ( gp.x - 360.0 ) * ( gp.x - 360.0 ), P = 310.0, n = floor( y / P ), b = y - n * P, W = P * ( 0.86 - 0.42 * form.x );
    float u = gp.x * 1.02 + ( h12( vec2( n, 3.0 ) ) - 0.5 ) * 300.0, k = h12( vec2( n, 9.0 ) );
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.75 );
    vec3 c;
    float in1 = min( b, W - b );
    if ( b > W )
    {
        // Out between two arcs: stars far below, struts that hold them.
        float g = b - W, G = P - W;
        c = vec3( 0.004, 0.005, 0.01 );
        vec2 st = floor( gp / 9.0 );
        float star = step( 0.93, h12( st ) ) * ( 1.0 - smoothstep( 0.5, 1.3, length( gp - ( st + 0.2 + 0.6 * h22( st + 4.0 ) ) * 9.0 ) ) );
        s.emit = vec3( 0.75, 0.82, 1.0 ) * star * ( 0.25 + 0.5 * h12( st + 9.0 ) ) + glowCol * 0.05 * smoothstep( 0.4, 0.9, fbm3( gp / 160.0 ) );
        s.n = vec3( 0.0, 1.0, 0.0 );
        s.sun = 0.0;
        s.ao = 0.4;
        float sp = mix( 260.0, 96.0, form.y ), x = mod( u, sp ) - sp * 0.5, z = abs( x ) - 7.0;
        float strut = min( abs( z ), abs( abs( mod( g + x * 1.6, 23.0 ) - 11.5 ) - 0.0 ) + ( abs( x ) < 7.0 ? 0.0 : 99.0 ) );
        if ( strut < 1.7 ) { c = band2 * ( 0.75 + 0.3 * vn( gp / 4.0 ) ); s.sun = 1.0; s.ao = 0.9; s.emit = vec3( 0.0 ); s.spec = 0.3; }
        s.alb = c;
        return;
    }
    // The band: lanes of plates along the arc, each lane its own length; a deep channel with the current in it.
    float lane = b / 21.0, li = floor( lane ), lf = ( lane - li ) * 21.0, len = 46.0 + 60.0 * h12( vec2( li, n ) );
    float uu = u / len + h12( vec2( li, n + 5.0 ) ), ui = floor( uu ), uf = ( uu - ui ) * len;
    float e = min( min( lf, 21.0 - lf ), min( uf, len - uf ) ), q = h12( vec2( ui + li * 17.0, n * 3.0 ) );
    c = mix( band1, band2, 0.2 + 0.7 * q ) * ( 0.85 + 0.2 * fbm3( gp / 19.0 ) );
    c *= 1.0 - 0.6 * wline( e, 0.5 );
    s.n = normalize( s.n + vec3( ( q - 0.5 ) * 0.2, 0.0, ( h12( vec2( ui, li ) ) - 0.5 ) * 0.25 ) );
    c = mix( c, band3 * 0.9, step( 0.86, q ) * step( 3.0, e ) * 0.7 );
    // Windows of the ring's own light in some plates.
    vec2 w = vec2( mod( uf, 6.5 ) - 3.25, mod( lf, 7.0 ) - 3.5 );
    s.emit += glowCol2 * ( 1.0 - smoothstep( 0.8, 1.5, max( abs( w.x ) * 0.6, abs( w.y ) ) ) ) * step( q, 0.22 ) * step( 3.0, e ) * form.z * ( 0.3 + 0.3 * h12( vec2( floor( uf / 6.5 ), ui ) ) );
    float ch = abs( b - W * 0.5 );
    if ( ch < 12.0 )
    {
        c = band0 * 0.35;
        c = mix( c, band2 * 0.7, 1.0 - smoothstep( 0.8, 1.6, abs( mod( u, 15.0 ) - 7.5 ) ) );
        float runL = smoothstep( 0.8, 1.0, fract( u / 330.0 * ( k < 0.5 ? 1.0 : -1.0 ) - time * 0.35 ) );
        s.emit += glowCol * ( 1.0 - smoothstep( 1.5, 4.5, ch ) ) * ( 0.18 + 0.75 * runL ) * form.z;
        s.ao = 0.6;
    }
    // The rim: a broad moulding that catches the sun, beacons on it.
    float rim = 1.0 - smoothstep( 7.0, 8.0, in1 );
    c = mix( c, band3 * ( 0.75 + 0.35 * smoothstep( 0.0, 7.0, in1 ) ), rim );
    s.n = normalize( s.n + vec3( 0.0, 0.0, b < W * 0.5 ? 1.0 : -1.0 ) * ( 1.0 - smoothstep( 0.0, 3.0, in1 ) ) * 1.2 );
    float bc = length( vec2( in1 - 4.0, mod( u, 58.0 ) - 29.0 ) );
    s.emit += mix( glowCol, glowCol2, step( 0.5, k ) ) * ( 1.0 - smoothstep( 0.9, 2.0, bc ) ) * form.z;
    s.alb = c;
    s.spec = 0.35;
    s.gloss = 40.0;
}
)";

void arcsProps( PropPlace &p )
{
    // Masts and housings on the bands.
    for ( int i = 0; i < 12; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y ), k = p.m_rng.unit();
        if ( h < -p.m_shape.m_relief * 0.6f || std::fabs( p.m_height( w.x, w.y + 14 ) - h ) > 3 || std::fabs( p.m_height( w.x, w.y - 14 ) - h ) > 3 ) continue;
        Color c = withAlpha( scaleColor( p.m_prop, 0.7f + 0.5f * k ), 0 );
        if ( k < 0.55f ) p.m_b.box( p.at( w, h + 3 ), { p.m_rng.range( 5, 12 ), 3, p.m_rng.range( 4, 8 ) }, scaleColor( c, 1.15f ), c, M_METAL, k );
        else
        {
            float t = p.m_rng.range( 14, 34 );
            p.m_b.cylinder( p.at( w, h ), 1.8f, 0.6f, t, 6, c, c, M_METAL, M_METAL, k );
            p.m_b.lamp( p.at( w, h + t ), 1.0f, withAlpha( p.m_glow, 190 ), 0.5f, k );
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Scales: a skin of leaves lying over each other, opening and closing in waves. form: size, sheen, light under them.
// ---------------------------------------------------------------------------------------------------------------

float scalesH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0034f, g * 0.0034f, s.m_seed, 3 ) * s.m_relief; }

const char *ScalesFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    // Each leaf hangs from its root and covers the roots of the two rows below; the topmost one here wins.
    float R = 24.0 + 26.0 * form.x, DY = R * 0.62;
    float row0 = floor( gp.y / DY );
    vec2 best = vec2( 0.0 ), bid = vec2( 0.0 );
    float found = 0.0, prev = 0.0;
    for ( int i = 3; i >= -1; --i )
    {
        // Rows further along lie on top.
        float row = row0 + float( i ), ox = mod( row, 2.0 ) * 0.5;
        float ci = floor( gp.x / ( R * 1.5 ) + ox );
        vec2 o = vec2( ( ci + 0.5 - ox ) * R * 1.5, ( row + 0.5 ) * DY ), q = gp - o;
        q.y = -q.y;                              // down the screen from the root
        vec2 z = vec2( q.x / ( R * 0.86 ), ( q.y - R * 0.45 ) / ( R * 1.02 ) );
        float d = length( z );
        if ( d < 1.0 && found < 0.5 ) { found = 1.0; best = z; bid = vec2( ci, row ); }
    }
    float k = h12( bid + 3.0 ), r = length( best );
    // A wave of opening runs over them.
    float wave = smoothstep( 0.55, 1.0, sin( bid.y * 0.23 + 0.6 * sin( bid.x * 0.4 ) - time * 0.7 ) );
    float tip = smoothstep( 0.1, 0.95, best.y ), edge = smoothstep( 0.9, 0.985, r );
    s.n = normalize( s.n + vec3( best.x * 0.9 * ( 0.4 + r ), 0.0, ( best.y - 0.35 ) * 0.75 + wave * 0.45 ) );
    vec3 c = mix( band0, band2, 0.25 + 0.45 * tip + 0.25 * ( k - 0.5 ) );
    float vein = 1.0 - smoothstep( 0.02, 0.05, abs( best.x ) );
    float barb = smoothstep( 0.6, 0.9, abs( fract( ( best.y * 6.0 - abs( best.x ) * 4.0 ) ) - 0.5 ) * 2.0 );
    c *= 0.85 + 0.2 * barb;
    c = mix( c, band3 * 0.85, vein * 0.5 );
    vec3 sheen = 0.5 + 0.5 * cos( 6.2831853 * ( best.y * 0.45 + k * 0.3 + 0.1 * bid.y + vec3( 0.0, 0.3, 0.62 ) ) );
    c = mix( c, mix( glowCol2, glowCol, sheen.x ) * 0.45, form.y * 0.45 * tip );
    c = mix( c, band3 * 1.1, edge * 0.7 );
    s.ao = mix( 0.45, 1.0, smoothstep( -0.6, 0.35, best.y ) ) ;
    s.sun *= mix( 0.55, 1.0, smoothstep( -0.45, 0.1, best.y ) );
    s.emit += glowCol * form.z * ( ( 1.0 - smoothstep( -0.75, -0.2, best.y ) ) * ( 0.1 + 0.55 * wave ) + edge * wave * 0.25 );
    s.alb = c;
    s.spec = 0.4 + 0.3 * form.y;
    s.gloss = 46.0;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Sleepers' halls: pods in rows on their racks, frost, a lamp for each. form: how many sleep, frost, light.
// ---------------------------------------------------------------------------------------------------------------

const char *PodsFs = R"(
float pod( vec2 p, out vec2 id, out vec2 f )
{
    // Bays of six rows; an aisle after each, a trunk of cold pipes after every second.
    float bay = floor( p.y / 196.0 ), y = p.y - bay * 196.0, col = floor( p.x / 118.0 ), x = p.x - col * 118.0;
    id = vec2( 0.0 );
    f = vec2( 0.0 );
    if ( y > 168.0 || x < 20.0 ) return 0.0;
    float row = floor( y / 28.0 ), c = floor( ( x - 20.0 ) / 14.0 );
    id = vec2( col * 7.0 + c, bay * 6.0 + row );
    f = vec2( ( x - 20.0 ) - ( c + 0.5 ) * 14.0, y - ( row + 0.5 ) * 28.0 );
    float d = box2( f, vec2( 2.6, 8.6 ) ) - 2.6;
    return d < 0.0 ? 5.0 + 1.6 * sqrt( clamp( -d / 2.6, 0.0, 1.0 ) ) : 0.0;
}
float fine( vec2 p )
{
    vec2 id, f;
    return pod( p, id, f );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.75 );
    vec2 id, f;
    float hh = pod( gp, id, f );
    relief2( s, gp, 0.7, 9.0, 1.0 );
    float bay = floor( gp.y / 196.0 ), y = gp.y - bay * 196.0, x = mod( gp.x, 118.0 );
    vec3 c;
    float fr = smoothstep( 0.72 - 0.45 * form.y, 0.9 - 0.4 * form.y, fbm3( gp / 38.0 ) + 0.2 * vn( gp / 4.0 ) );
    if ( hh > 0.0 )
    {
        float k = h12( id + 5.0 ), full = step( k, form.x );
        c = mix( band2, band3, 0.3 + 0.4 * h12( id + 9.0 ) );
        // The window over the sleeper: a face and shoulders behind frosted glass, or an empty bed.
        vec2 g = f - vec2( 0.0, 1.0 );
        float gl = box2( g, vec2( 1.9, 5.6 ) ) - 1.4;
        if ( gl < 0.0 )
        {
            c = mix( vec3( 0.02, 0.03, 0.045 ), glowCol2 * 0.22, full * 0.7 );
            float man = min( length( g - vec2( 0.0, 4.2 ) ) - 1.3, box2( g - vec2( 0.0, -0.8 ), vec2( 1.1, 3.0 ) ) - 0.9 );
            c = mix( c, mix( band3, glowCol2, 0.3 ) * 0.5, ( 1.0 - smoothstep( -0.4, 0.5, man ) ) * full * 0.8 );
            c = mix( c, vec3( 0.55, 0.6, 0.68 ), fr * 0.5 );
            s.emit += glowCol2 * full * form.z * ( 0.1 + 0.05 * sin( time * 0.8 + k * 40.0 ) ) * ( 1.0 - 0.6 * fr );
            s.spec = 0.7;
            s.gloss = 90.0;
        }
        else c = mix( c, c * 0.5, 1.0 - smoothstep( 0.0, 0.6, gl ) );
        vec3 lamp = full > 0.5 ? glowCol2 : vec3( 1.0, 0.2, 0.12 );
        s.emit += lamp * ( 1.0 - smoothstep( 0.5, 1.1, length( f - vec2( 0.0, -8.6 ) ) ) ) * form.z * step( full > 0.5 ? 0.0 : 0.5, fract( time * 0.7 + k ) );
    }
    else if ( y > 168.0 )
    {
        // The aisle: gratings, a yellow line, pools of light; pipes white with cold along every second one.
        float a = y - 182.0;
        vec2 g = abs( fract( gp / 3.4 ) - 0.5 );
        c = band1 * ( 0.5 + 0.3 * max( smoothstep( 0.32, 0.4, g.x ), smoothstep( 0.32, 0.4, g.y ) ) );
        c = mix( c, glowCol * 0.75, wline( abs( a ) - 12.4, 0.5 ) );
        if ( mod( bay, 2.0 ) > 0.5 && abs( a ) < 6.0 )
        {
            float t = mod( a, 4.0 ) / 2.0 - 1.0;
            s.n = normalize( vec3( 0.0, 1.0, -t * 1.3 ) );
            c = mix( band3, vec3( 0.6, 0.66, 0.74 ), 0.5 ) * ( 0.8 + 0.25 * vn( gp / 5.0 ) );
            c = mix( c, band0, step( abs( mod( gp.x, 44.0 ) - 22.0 ), 1.6 ) );
            s.spec = 0.25;
        }
        float lm = length( vec2( mod( gp.x, 59.0 ) - 29.5, a ) );
        s.emit += mix( vec3( 0.8, 0.9, 1.0 ), glowCol, 0.3 ) * exp( -lm * lm / 190.0 ) * 0.12 * form.z;
        s.ao = 0.8;
    }
    else
    {
        // The rack's frame between the pods, cables, the way across.
        c = band0 * ( 0.5 + 0.2 * vn( gp / 3.0 ) );
        c = mix( c, band2 * 0.6, wline( abs( f.y ) - 13.2, 0.7 ) + wline( abs( f.x ) - 6.6, 0.45 ) );
        if ( x < 20.0 )
        {
            vec2 ti;
            float pe = tiles( gp, vec2( 10.0, 14.0 ), ti );
            c = mix( band0, band1, 0.5 + 0.4 * h12( ti ) ) * ( 1.0 - 0.4 * wline( pe, 0.35 ) );
            s.emit += glowCol * wline( x - 10.0, 0.5 ) * ( 0.15 + 0.6 * smoothstep( 0.92, 1.0, fract( gp.y / 120.0 - time * 0.4 ) ) ) * form.z;
        }
        s.ao = 0.6;
    }
    c = mix( c, vec3( 0.58, 0.63, 0.72 ), fr * 0.38 );
    s.n = bump( s.n, gp / 4.0, 0.2 * fr );
    s.alb = c;
}
)";

}   // namespace

const SurfaceKind WorksKinds[] = {
    { "port", portH, PortFs, portProps, true },
    { "railyard", levelH, RailyardFs, railyardProps },
    { "solar", levelH, SolarFs, solarProps },
    { "pipes", levelH, PipesFs, pipesProps },
    { "hydro", levelH, HydroFs, nullptr },
    { "circuit", levelH, CircuitFs, circuitProps },
    { "basins", levelH, BasinsFs, basinsProps },
    { "tankfarm", levelH, TankfarmFs, tankfarmProps },
    { "gorge", gorgeH, GorgeFs, gorgeProps, false, true },
    { "arcs", arcsH, ArcsFs, arcsProps },
    { "scales", scalesH, ScalesFs, nullptr },
    { "pods", levelH, PodsFs, nullptr },
};
const int WorksCount = (int)( sizeof( WorksKinds ) / sizeof( WorksKinds[0] ) );

}   // namespace zenith
