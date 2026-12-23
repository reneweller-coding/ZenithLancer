/**
 * @file TerrainTown.cpp
 * @brief Places people live in: an old town's crooked lanes, towers, a quarter of offices, a bazaar, a town on
 *        pontoons, one drowned long ago, motorways, an airfield.
 * @author Rene Weller
 */
#include "TerrainMore.h"

namespace zenith
{

using namespace ground;

namespace
{

float flatH( float x, float g, const SurfaceShape &s ) { return fbm( x * 0.0022f, g * 0.0022f, s.m_seed, 2 ) * s.m_relief * 0.3f; }

/** @brief The hexagon a point lies in: its middle, the distance to its border, its number (the shader's hexes()). */
float hexCell( float x, float y, float w, int &ic, int &jc, float &cx, float &cy )
{
    float px = x / w, py = y / w;
    float ax = std::floor( px ) + 0.5f, ay = ( std::floor( py / 1.7320508f ) + 0.5f ) * 1.7320508f;
    float bx = std::floor( px - 0.5f ) + 1.0f, by = ( std::floor( ( py - 0.8660254f ) / 1.7320508f ) + 1.0f ) * 1.7320508f;
    bool  a = ( px - ax ) * ( px - ax ) + ( py - ay ) * ( py - ay ) < ( px - bx ) * ( px - bx ) + ( py - by ) * ( py - by );
    float hx = a ? ax : bx, hy = a ? ay : by;
    ic = (int)std::lround( hx * 2.0f );
    jc = (int)std::lround( hy / 0.8660254f );
    cx = hx * w;
    cy = hy * w;
    float lx = std::fabs( px - hx ), ly = std::fabs( py - hy );
    return ( 0.5f - std::max( lx, lx * 0.5f + ly * 0.8660254f ) ) * w;
}

/** @brief Street lamps: where a pool of light falls (the shader adds the pools; here only what carries them). */
void posts( PropPlace &p, int n, float hgt )
{
    for ( int i = 0; i < n; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) };
        float   h = p.m_height( w.x, w.y );
        if ( h <= p.m_wet + 0.5f ) continue;
        Color c = withAlpha( scaleColor( p.m_prop, 0.7f ), 0 );
        p.m_b.box( p.at( w, h + hgt * 0.5f ), { 0.5f, hgt * 0.5f, 0.5f }, c, c, M_METAL, 0 );
        p.m_b.lamp( p.at( w, h + hgt ), 0.8f, withAlpha( p.m_glow, 170 ), 0.0f, 0.0f );
    }
}

// ---------------------------------------------------------------------------------------------------------------
// An old town: blocks of every shape, houses round them with pitched roofs, courts within. form: block size, light in the lanes.
// ---------------------------------------------------------------------------------------------------------------

const char *OldtownFs = R"(
vec2 block( vec2 p, out vec2 id, out vec2 rel )
{
    float P = 84.0 + 70.0 * form.x;
    vec2 f = near2( p / P + ( vec2( vn( p / 90.0 ), vn( p / 90.0 + 4.0 ) ) - 0.5 ) * 0.3, 0.8, id, rel );
    return vec2( ( f.y - f.x ) * P * 0.6, P );
}
float roof( float e )
{
    // Lane, house (a ridge in its middle), a lower wing, the court.
    float r1 = 13.0 * ( 1.0 - abs( e - 14.5 ) / 9.5 ) + 7.0, r2 = 6.0 * ( 1.0 - abs( e - 30.0 ) / 5.5 ) + 5.0;
    return e < 5.0 ? 0.0 : e < 24.0 ? r1 : e < 24.5 ? 0.0 : e < 35.5 ? r2 : 0.0;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 id, rel, id2, rel2, b = block( gp, id, rel );
    float e = b.x, P = b.y, k = h12( id + 3.0 );
    vec2 b2 = block( gp + sunP * 7.0, id2, rel2 );
    float hh = roof( e );
    // Houses side by side round the block, the party walls between them.
    float a = atan( rel.y, rel.x ), n = floor( 11.0 + 9.0 * k ), sg = ( a / 6.2831853 + 0.5 ) * n;
    vec2 hid, hrel, hf = near2( gp / 19.0, 0.75, hid, hrel );
    float si = hid.x * 3.0 + hid.y * 17.0, wall = ( hf.y - hf.x ) * 11.0;
    float u = h12( hid + 1.0 ), wing = step( 24.2, e );
    float up = 4.0 * u;
    bool house = e > 5.0 && e < 35.5 && !( wing > 0.5 && h12( hid + 2.0 ) < 0.45 );
    vec3 c;
    slope( s, gp, house ? hh + up : 0.0, 0.8 );
    if ( house )
    {
        // Tiles in courses, chimneys, dormers with a lit window now and then.
        float ridge = wing > 0.5 ? abs( e - 30.0 ) : abs( e - 14.5 );
        c = mix( band1, band2, h12( hid + 5.0 ) ) * 1.15;
        c = mix( c, glowCol2 * 0.35 + band0 * 0.3, step( 0.82, u ) * 0.7 );
        c *= 0.84 + 0.22 * step( 0.35, fract( ridge / 1.9 ) ) + 0.18 * ( vn( gp / 2.4 ) - 0.5 );
        c *= 1.0 - 0.45 * ( 1.0 - smoothstep( 0.4, 1.1, wall ) );
        c = mix( c, band3, ( 1.0 - smoothstep( 0.4, 1.1, ridge ) ) * 0.4 );
        vec2 ch = vec2( wall - 2.6, ridge - 3.0 );
        c = mix( c, band0 * 0.7, step( max( abs( ch.x ), abs( ch.y ) ), 1.2 ) );
        float dorm = step( abs( ridge - 6.2 ), 1.4 ) * step( abs( wall - 5.5 ), 1.3 ) * ( 1.0 - wing );
        c = mix( c, vec3( 0.05 ), dorm );
        s.emit += mix( vec3( 1.0, 0.75, 0.42 ), glowCol, 0.3 ) * dorm * step( h12( hid * 3.0 + sign( e - 14.5 ) ), windows * 0.45 ) * 0.8;
        s.ao = 1.0;
    }
    else if ( e < 5.0 )
    {
        // The lane: cobbles worn down the middle, pools of lamplight.
        vec2 ci, cr, f = near2( gp / 2.7, 0.7, ci, cr );
        c = paveCol * ( 0.65 + 0.4 * smoothstep( 0.0, 0.3, f.y - f.x ) ) * ( 0.85 + 0.25 * h12( ci ) );
        float lamp = exp( -pow( abs( fract( sg * 0.5 ) - 0.5 ) / n * 2.0 * 6.2831853 * length( rel ) * P, 2.0 ) / 60.0 );
        s.emit += mix( vec3( 1.0, 0.7, 0.38 ), glowCol, 0.4 ) * lamp * ( 0.03 + 0.17 * night ) * form.y * 1.4;
        shadowFrom( s, 0.0, roof( b2.x ), 7.0 );
        s.ao = 0.7;
    }
    else
    {
        // The court: a garden, a tree or two, washing, a well.
        c = mix( treeCol * 0.8, band1, step( 0.5, k ) * 0.8 ) * ( 0.75 + 0.4 * vn( gp / 2.8 ) );
        vec2 ti, tr, f = near2( gp / 13.0, 0.8, ti, tr );
        float tree = ( 1.0 - smoothstep( 0.32, 0.38, f.x ) ) * step( h12( ti ), 0.5 );
        c = mix( c, treeCol * ( 1.2 - f.x * 1.6 ) * ( 0.7 + 0.6 * vn( gp / 1.8 ) ), tree );
        s.n = normalize( s.n + vec3( tr.x, 0.0, -tr.y ) * 2.0 * tree );
        shadowFrom( s, 0.0, roof( b2.x ), 7.0 );
        s.ao = 0.75;
    }
    s.alb = c;
    s.spec = 0.05;
}
)";

void oldtownProps( PropPlace &p )
{
    // A church or a watch tower in the court of a block here and there.
    float P = 84.0f + 70.0f * p.m_shape.m_form[0];
    p.cells( P, P, [&]( int ix, int iy, Vector2 ) {
        float k = hashf( ix, iy, p.m_shape.m_seed + 171u );
        if ( k > 0.16f ) return;
        Vector2 j = pcg2( ix, iy ), w = p.world( { ( ix + 0.5f + ( j.x - 0.5f ) * 0.8f ) * P, ( iy + 0.5f + ( j.y - 0.5f ) * 0.8f ) * P } );
        if ( !p.inside( w ) ) return;
        float h = p.m_height( w.x, w.y ), t = 26.0f + 150.0f * k;
        p.m_b.cast( h );
        Color wall = withAlpha( scaleColor( p.m_high, 0.9f ), 0 ), roof = withAlpha( scaleColor( p.m_mid, 0.7f ), 0 );
        p.m_b.box( p.at( w, h + t * 0.5f ), { 7, t * 0.5f, 7 }, roof, wall, M_BUILDING, k * 5 );
        p.m_b.cylinder( p.at( w, h + t ), 8.5f, 0.4f, 16, 4, roof, roof, M_PLANT, M_PLANT, k, Pi / 4 - p.m_turn );
        p.m_b.gable( p.at( { w.x + 17 * exact::cos( p.m_turn ), w.y + 17 * exact::sin( p.m_turn ) }, h + 8 ), { 12, 8, 7.5f }, 9, roof, wall, M_BUILDING, M_PLANT, k );
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// Towers: wide streets, high houses of every shape on their plots, squares, bridges in the air. form: height, traffic, green.
// ---------------------------------------------------------------------------------------------------------------

constexpr float TowerX = 158.0f, TowerY = 138.0f;   ///< a plot with its street

const char *TowersFs = R"(
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    const vec2 T = vec2( 158.0, 138.0 );
    vec2 b = floor( gp / T ), q = gp - ( b + 0.5 ) * T, a = abs( q );
    vec2 e = T * 0.5 - a;   // to the middle of the streets
    float k = ihs( ivec2( b ), 181u );
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.8 );
    vec3 c;
    float st = min( e.x, e.y );
    if ( st < 13.0 )
    {
        // Two lanes each way, a green strip or a line between; crossings, traffic.
        bool alongY = e.x < e.y;
        float across = alongY ? e.x : e.y, run = alongY ? gp.y : gp.x, sideS = alongY ? sign( q.x ) : sign( q.y );
        bool cross1 = max( e.x, e.y ) < 13.0;
        c = paveCol * 0.7 * ( 0.9 + 0.2 * vn( gp / 2.0 ) );
        if ( !cross1 )
        {
            c = mix( c, band3 * 0.8, wline( across - 6.2, 0.3 ) * step( 0.5, fract( run / 7.0 ) ) );
            c = mix( c, band3 * 0.7, wline( across - 0.4, 0.4 ) );
            float zebra = max( e.x, e.y ) - 13.0;
            c = mix( c, band3 * 0.8, step( 1.5, zebra ) * step( zebra, 5.5 ) * step( 0.5, fract( across / 2.6 ) ) );
            float line1 = floor( ( alongY ? b.x + 0.5 * sideS : b.y + 0.5 * sideS ) * 2.0 + 0.5 ), v = sideS * 1.0;
            for ( int i = 0; i < 2; ++i )
            {
                float lane = 3.2 + 6.0 * float( i ), sp = 0.7 + 0.5 * h12( vec2( line1, float( i ) ) );
                float x = run / 34.0 + v * time * sp + 9.0 * h12( vec2( line1, float( i ) + 5.0 ) ), id = floor( x ), f = ( x - id - 0.5 ) * 34.0;
                float car = step( h12( vec2( id, line1 + float( i ) * 3.0 ) ), form.y ) * step( abs( across - lane ), 1.5 ) * step( abs( f ), 3.2 );
                c = mix( c, mix( band1, band3, h12( vec2( id, 8.0 ) ) ), car * 0.9 );
                float light = step( h12( vec2( id, line1 + float( i ) * 3.0 ) ), form.y ) * exp( -( across - lane ) * ( across - lane ) / 2.2 - ( f + v * 5.5 ) * ( f + v * 5.5 ) / 10.0 );
                s.emit += vec3( 1.0, 0.9, 0.7 ) * light * ( 0.1 + 0.35 * windows );
                float tail = step( h12( vec2( id, line1 + float( i ) * 3.0 ) ), form.y ) * exp( -( across - lane ) * ( across - lane ) / 1.2 - ( f - v * 3.6 ) * ( f - v * 3.6 ) / 1.4 );
                s.emit += vec3( 1.0, 0.12, 0.08 ) * tail * 0.35 * windows;
            }
        }
        s.spec = 0.12;
        s.gloss = 40.0;
        s.ao = 0.75;
    }
    else
    {
        // The plot: slabs, a pattern on squares, trees along the kerb.
        vec2 id;
        float pe = tiles( gp, vec2( 9.0, 9.0 ), id );
        c = mix( band1, band2, 0.35 + 0.3 * h12( id ) ) * ( 1.0 - 0.3 * wline( pe, 0.25 ) );
        c = mix( c, band3 * 0.9, 1.0 - smoothstep( 13.6, 14.4, st ) );
        float r = length( q );
        if ( k < 0.16 )
        {
            // A square: rings, a fountain.
            c = mix( c, mix( band0, band3, step( 0.5, fract( r / 13.0 ) ) ), step( r, 48.0 ) * 0.55 );
            if ( r < 15.0 ) { c = waterCol * 1.3; s.n = waveNormal( gp, 0.4 ); s.spec = 0.5; s.gloss = 150.0; }
            s.emit += glowCol * ( wline( r - 16.0, 0.6 ) + wline( r - 48.5, 0.5 ) ) * ( 0.25 + 0.5 * windows );
        }
        else if ( k < 0.16 + 0.3 * form.z )
        {
            // A park: lawn, paths that swing, a pond.
            c = treeCol * ( 0.75 + 0.3 * vn( gp / 3.0 ) );
            float path = abs( q.y - 22.0 * sin( q.x / 22.0 ) );
            c = mix( c, band2, 1.0 - smoothstep( 2.0, 2.8, min( path, abs( q.x - 9.0 * sin( q.y / 17.0 ) ) ) ) );
            s.alb = c;
            canopy( s, gp, 10.0, treeCol, smoothstep( 0.5, 0.6, vn( gp / 22.0 ) ) * smoothstep( 14.5, 19.0, st ) * smoothstep( 3.0, 6.0, path ) );
            c = s.alb;
        }
        float run = e.x < e.y ? gp.y : gp.x;
        float tr = length( vec2( st - 17.5, mod( run, 13.0 ) - 6.5 ) );
        float tree = ( 1.0 - smoothstep( 3.0, 3.8, tr ) ) * step( 0.25, h12( floor( gp / 13.0 ) ) );
        c = mix( c, treeCol * ( 1.1 - 0.12 * tr ) * ( 0.7 + 0.6 * vn( gp / 1.7 ) ), tree * step( 0.05, form.z ) );
        s.spec = max( s.spec, 0.08 );
    }
    s.alb = c;
}
)";

void towersProps( PropPlace &p )
{
    float tall = 0.45f + 1.1f * p.m_shape.m_form[0];
    p.cells( TowerX, TowerY, [&]( int ix, int iy, Vector2 w ) {
        float k = hashf( ix, iy, p.m_shape.m_seed + 181u );
        if ( k < 0.16f + 0.3f * p.m_shape.m_form[2] ) return;
        Rng q;
        q.seed( hash2( ix, iy, p.m_shape.m_seed + 182u ) );
        float   base = p.m_height( w.x, w.y ), c = exact::cos( p.m_turn ), s = exact::sin( p.m_turn );
        p.m_b.cast( base );
        auto    place = [&]( float dx, float dy ) { return Vector2{ w.x + p.m_size * ( c * dx - s * dy ), w.y + p.m_size * ( s * dx + c * dy ) }; };
        auto    tone = [&]() { return withAlpha( mixColor( scaleColor( p.m_prop, q.range( 0.6f, 1.15f ) ), p.m_high, q.range( 0.0f, 0.35f ) ), 0 ); };
        auto    crown = [&]( Vector2 at, float y, float hx, float hz ) {
            // What stands on a roof: plant rooms, a mast, a warning light.
            Color d = scaleColor( tone(), 0.75f );
            p.m_b.box( p.at( at, y + 2 ), { hx * 0.45f, 2.0f, hz * 0.4f }, d, d, M_METAL, q.unit() );
            if ( q.chance( 0.6f ) )
            {
                float mh = q.range( 7, 18 );
                p.m_b.box( p.at( at, y + 4 + mh * 0.5f ), { 0.6f, mh * 0.5f, 0.6f }, d, d, M_METAL, 0 );
                p.m_b.lamp( p.at( at, y + 4.6f + mh ), 0.9f, { 255, 70, 40, 200 }, 0.45f, q.unit() );
            }
        };
        int kind = q.below( 6 );
        Color a = tone(), t = scaleColor( a, 1.1f );
        float H = tall * q.range( 38, 84 );
        if ( kind == 0 )
        {
            // One tower set back in steps.
            float hx = q.range( 28, 42 ), hz = q.range( 24, 34 ), y = base;
            for ( int i = 0; i < 3; ++i )
            {
                float part = H * ( i == 0 ? 0.4f : 0.33f );
                p.m_b.box( p.at( w, y + part * 0.5f ), { hx, part * 0.5f, hz }, t, a, M_BUILDING, q.unit() );
                y += part;
                hx *= 0.7f;
                hz *= 0.7f;
            }
            crown( w, y, hx, hz );
        }
        else if ( kind == 1 )
        {
            // Twins joined by bridges.
            for ( int k2 = -1; k2 <= 1; k2 += 2 )
            {
                Vector2 at = place( 29.0f * k2, 0 );
                p.m_b.box( p.at( at, base + H * 0.5f ), { 17, H * 0.5f, 27 }, t, a, M_BUILDING, q.unit() );
                crown( at, base + H, 17, 27 );
            }
            for ( float f : { 0.45f, 0.8f } ) p.m_b.box( p.at( w, base + H * f ), { 13, 1.8f, 5 }, t, scaleColor( a, 0.8f ), M_BUILDING, q.unit() );
        }
        else if ( kind == 2 )
        {
            // A round one on a round foot.
            float r = q.range( 22, 31 );
            p.m_b.cylinder( p.at( w, base ), r + 11, r + 10, 7, 20, a, t, M_BUILDING, M_METAL, q.unit() );
            p.m_b.cylinder( p.at( w, base + 7 ), r, r * 0.86f, H, 20, a, t, M_BUILDING, M_METAL, q.unit() );
            p.m_b.cylinder( p.at( w, base + 7 + H ), r * 0.5f, r * 0.45f, 3, 12, a, scaleColor( t, 0.7f ), M_METAL, M_METAL, q.unit() );
            p.m_b.cylinder( p.at( w, base + 7 + H - 1.2f ), r * 0.89f, r * 0.89f, 1.0f, 20, withAlpha( p.m_glow, 90 ), withAlpha( t, 0 ), M_LAMP, M_METAL, 0.3f );
        }
        else if ( kind == 3 )
        {
            // An L round a yard, a slab over it.
            p.m_b.box( p.at( place( -27, 0 ), base + H * 0.3f ), { 21, H * 0.3f, 42 }, t, a, M_BUILDING, q.unit() );
            p.m_b.box( p.at( place( 20, -25 ), base + H * 0.22f ), { 27, H * 0.22f, 17 }, t, a, M_BUILDING, q.unit() );
            p.m_b.box( p.at( place( -27, 20 ), base + H * 0.75f ), { 15, H * 0.2f, 17 }, t, a, M_BUILDING, q.unit() );
            crown( place( -27, 20 ), base + H * 0.95f, 15, 17 );
        }
        else if ( kind == 4 )
        {
            // Four slim ones on a podium.
            p.m_b.box( p.at( w, base + 5 ), { 52, 5, 43 }, t, a, M_BUILDING, q.unit() );
            for ( int i = 0; i < 4; ++i )
            {
                Vector2 at = place( i & 1 ? 30.0f : -30.0f, i & 2 ? 23.0f : -23.0f );
                float   hh = H * q.range( 0.6f, 1.0f );
                p.m_b.box( p.at( at, base + 10 + hh * 0.5f ), { 14, hh * 0.5f, 12 }, t, a, M_BUILDING, q.unit(), q.chance( 0.4f ) ? 0.12f : 0.0f );
                if ( i == 0 ) crown( at, base + 10 + hh, 14, 12 );
            }
        }
        else
        {
            // A long house with gardens on its roof.
            p.m_b.box( p.at( place( 0, 17 ), base + H * 0.25f ), { 50, H * 0.25f, 18 }, t, a, M_BUILDING, q.unit() );
            for ( int i = -2; i <= 2; ++i ) p.m_b.dome( p.at( place( i * 18.0f, 17 ), base + H * 0.5f ), 6, 5, withAlpha( p.m_tree, 0 ), M_PLANT, q.unit(), 8, 3 );
            p.m_b.box( p.at( place( 0, -25 ), base + H * 0.12f ), { 50, H * 0.12f, 12 }, t, a, M_BUILDING, q.unit() );
        }
    } );
}

// ---------------------------------------------------------------------------------------------------------------
// Offices and barracks: long wings round courts, colonnades, parade grounds. form: how full, flags and lights, pools.
// ---------------------------------------------------------------------------------------------------------------

const char *QuartersFs = R"(
const vec2 QC = vec2( 232.0, 204.0 );
// The wings' distance (inside below 0) and how high they are.
float wings( vec2 q, float k, out float hh )
{
    float d;
    hh = 15.0;
    if ( k < 0.26 )      // a U open to the south, a porch at its head
        d = min( box2( q - vec2( 0.0, 56.0 ), vec2( 88.0, 17.0 ) ), box2( vec2( abs( q.x ) - 71.0, q.y + 6.0 ), vec2( 17.0, 60.0 ) ) );
    else if ( k < 0.5 )  // an H
        d = min( box2( q, vec2( 70.0, 14.0 ) ), box2( vec2( abs( q.x ) - 74.0, q.y ), vec2( 16.0, 72.0 ) ) );
    else if ( k < 0.7 )  // three bars
        d = box2( vec2( q.x, mod( q.y + 27.0, 54.0 ) - 27.0 ), vec2( 84.0, 13.0 ) ) + ( abs( q.y ) > 81.0 ? 99.0 : 0.0 );
    else if ( k < 0.84 ) // a closed square
        d = abs( box2( q, vec2( 66.0, 54.0 ) ) ) - 13.0;
    else d = 99.0;       // a place left free
    if ( d < 0.0 && d > -13.0 && abs( q.x ) < 12.0 ) hh = 20.0;
    return d;
}
float fine( vec2 p )
{
    vec2 b = floor( p / QC ), q = p - ( b + 0.5 ) * QC;
    float hh, k = ihs( ivec2( b ), 191u ), d = wings( q, k, hh );
    if ( d >= 0.0 ) return 0.0;
    float roof = hh + ( d > -2.0 ? 1.8 : 0.0 );   // the parapet
    vec2 v = mod( p, vec2( 23.0, 19.0 ) ) - vec2( 11.5, 9.5 );
    if ( d < -6.0 && max( abs( v.x ), abs( v.y ) ) < 2.6 && h12( floor( p / vec2( 23.0, 19.0 ) ) ) < 0.6 ) roof += 3.0;
    return roof;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    relief2( s, gp, 0.8, 22.0, 1.0 );
    vec2 b = floor( gp / QC ), q = gp - ( b + 0.5 ) * QC, a = abs( q );
    float hh, k = ihs( ivec2( b ), 191u ), d = wings( q, k, hh );
    vec2 e = QC * 0.5 - a;
    float st = min( e.x, e.y ), r = length( q );
    vec3 c;
    vec2 id;
    if ( d < 0.0 )
    {
        // Roofs: sheets in seams, a strip of skylights down the middle, some lit.
        c = mix( band1, band2, 0.35 + 0.4 * h12( b + 9.0 ) );
        c *= 0.92 + 0.12 * step( 0.12, fract( ( gp.x + gp.y ) / 5.2 ) ) - 0.12 * vn( gp / 13.0 );
        c = mix( c, band3, 1.0 - smoothstep( 1.4, 2.4, -d ) );
        float mid = abs( d + 13.5 );
        vec2 w = mod( gp, vec2( 6.0, 6.0 ) );
        float sky = ( 1.0 - smoothstep( 2.0, 2.6, mid ) ) * step( 0.9, w.x ) * step( 0.9, w.y );
        c = mix( c, vec3( 0.05, 0.07, 0.1 ), sky );
        s.emit += mix( vec3( 1.0, 0.86, 0.6 ), glowCol, 0.35 ) * sky * step( h12( floor( gp / 6.0 ) ), windows * 0.4 + 0.06 ) * 0.5;
        s.spec = 0.18;
        s.gloss = 30.0;
        s.ao = 1.0;
    }
    else if ( st < 9.0 )
    {
        // The drive: asphalt, a line, lamps.
        c = paveCol * ( 0.75 + 0.2 * vn( gp / 2.2 ) );
        float run = e.x < e.y ? gp.y : gp.x;
        c = mix( c, band3 * 0.8, wline( st, 0.35 ) * step( 0.5, fract( run / 9.0 ) ) );
        c = mix( c, band3 * 0.7, wline( st - 8.4, 0.5 ) );
        float lamp = length( vec2( st - 7.4, mod( run, 34.0 ) - 17.0 ) );
        s.emit += mix( vec3( 1.0, 0.85, 0.6 ), glowCol, 0.4 ) * ( ( 1.0 - smoothstep( 0.6, 1.4, lamp ) ) * 0.9 + exp( -lamp * lamp / 90.0 ) * 0.1 ) * form.y * ( 0.3 + night );
    }
    else
    {
        float pe = tiles( gp, vec2( 12.0, 12.0 ), id );
        c = mix( band1, band3, 0.25 + 0.25 * h12( id ) ) * ( 1.0 - 0.35 * wline( pe, 0.3 ) );
        // Lawns in the courts, clipped to squares, or a pool; a parade ground with its marks where nothing stands.
        if ( k < 0.84 )
        {
            vec2 g = abs( mod( gp + vec2( 14.0, 9.0 ), vec2( 44.0, 40.0 ) ) - vec2( 22.0, 20.0 ) );
            float lawn = step( max( g.x - 15.0, g.y - 13.0 ), 0.0 ) * step( 6.0, d ) * step( 15.0, st );
            c = mix( c, treeCol * ( 0.8 + 0.3 * vn( gp / 2.4 ) ), lawn );
            float pool = step( h12( floor( ( gp + vec2( 14.0, 9.0 ) ) / vec2( 44.0, 40.0 ) ) ), form.z * 0.4 ) * step( max( g.x - 11.0, g.y - 9.0 ), 0.0 ) * lawn;
            if ( pool > 0.5 ) { c = waterCol * 1.2; s.n = waveNormal( gp, 0.2 ); s.spec = 0.5; s.gloss = 170.0; }
            c = mix( c, band0, ( 1.0 - smoothstep( 1.0, 2.0, length( vec2( d - 3.5, mod( gp.x + gp.y, 9.0 ) - 4.5 ) ) ) ) * 0.6 );   // columns
        }
        else
        {
            float ring = wline( r - 44.0, 1.2 ) + wline( r - 31.0, 0.6 );
            float hbar = max( step( abs( abs( q.x ) - 10.0 ), 2.2 ) * step( a.y, 15.0 ), step( a.y, 2.2 ) * step( a.x, 10.0 ) );
            c = mix( paveCol, c, smoothstep( 46.0, 47.0, r ) );
            c = mix( c, band3, clamp( ring + hbar * step( 0.5, h12( b + 4.0 ) ), 0.0, 1.0 ) * 0.8 );
            float bl = length( vec2( r - 46.0, ( fract( atan( q.y, q.x ) / 6.2831853 * 16.0 ) - 0.5 ) * r * 0.39 ) );
            s.emit += glowCol * ( 1.0 - smoothstep( 0.8, 1.7, bl ) ) * form.y * step( 0.35, fract( time * 0.5 + h12( b ) ) );
        }
        s.ao = 0.85;
    }
    s.alb = c * ( 0.88 + 0.2 * fbm3( gp / 48.0 ) );
}
)";

void quartersProps( PropPlace &p ) { posts( p, 5, 9.0f ); }

// ---------------------------------------------------------------------------------------------------------------
// A bazaar: awnings of every colour in rows, halls with saw-tooth roofs, people, strings of lamps. form: halls, colour, light.
// ---------------------------------------------------------------------------------------------------------------

const char *BazaarFs = R"(
const vec2 BZ = vec2( 214.0, 168.0 );
// A stall at p: its height; f across and along it, its number.
float stall( vec2 p, out vec2 id, out vec2 f, out float hall )
{
    vec2 b = floor( p / BZ ), q = p - b * BZ;
    hall = 0.0;
    id = b * 40.0;
    f = vec2( 0.0 );
    if ( q.x < 17.0 || q.y < 15.0 ) return 0.0;
    q -= vec2( 17.0, 15.0 );
    if ( h12( b + 3.0 ) < form.x * 0.7 )
    {
        // A hall: glass on the steep sides of its teeth.
        hall = 1.0;
        f = vec2( q.x, mod( q.y, 17.0 ) );
        id += vec2( 0.0, floor( q.y / 17.0 ) );
        return 11.0 + 8.0 * ( f.y < 12.0 ? f.y / 12.0 : ( 17.0 - f.y ) / 5.0 );
    }
    // Rows back to back, an alley between two rows.
    float row = floor( q.y / 25.5 ), y = q.y - row * 25.5, back = step( 9.5, y );
    if ( y > 19.0 ) return 0.0;
    float w = 11.0 + 5.0 * h12( b * 3.0 + vec2( row, back ) ), x = q.x / w + h12( b + vec2( row * 2.0 + back, 9.0 ) ), c = floor( x );
    id += vec2( c, row * 2.0 + back );
    if ( h12( id + 5.0 ) < 0.12 ) return 0.0;
    f = vec2( ( x - c ) * w, back > 0.5 ? y - 9.5 : 9.5 - y );
    float edge = min( f.x, w - f.x );
    if ( edge < 0.7 ) return 0.0;
    float kind = h12( id + 8.0 );
    // A roof falling to the front, a tent, or a dome of cloth.
    float r = length( vec2( f.x - w * 0.5, f.y - 4.7 ) );
    return kind < 0.5 ? 9.0 - f.y * 0.55 : kind < 0.8 ? 4.5 + 5.5 * max( 0.0, 1.0 - max( abs( f.x - w * 0.5 ) / ( w * 0.5 ), abs( f.y - 4.7 ) / 4.8 ) ) : 4.0 + sqrt( max( 0.0, 22.0 - r * r ) );
}
float fine( vec2 p )
{
    vec2 id, f;
    float hall;
    return stall( p, id, f, hall );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    vec2 id, f;
    float hall, hh = relief2( s, gp, 0.8, 13.0, 1.0 );
    stall( gp, id, f, hall );
    vec3 c;
    vec3 warm = mix( vec3( 1.0, 0.72, 0.4 ), glowCol, 0.4 );
    if ( hh > 0.5 && hall > 0.5 )
    {
        bool glass = f.y >= 12.0;
        c = glass ? vec3( 0.07, 0.09, 0.12 ) : mix( band1, band2, 0.5 ) * ( 0.85 + 0.12 * step( 0.15, fract( f.x / 4.0 ) ) );
        s.emit += warm * ( glass ? 0.35 : 0.0 ) * step( 0.12, fract( f.x / 6.0 ) ) * form.z * ( 0.25 + 0.75 * h12( id + floor( f.x / 6.0 ) ) );
        s.spec = glass ? 0.6 : 0.15;
        s.gloss = 60.0;
    }
    else if ( hh > 0.5 )
    {
        float u = h12( id + 12.0 ), v = h12( id + 13.0 );
        vec3 dye = u < 0.18 ? glowCol * 0.8 : u < 0.34 ? glowCol2 * 0.75 : u < 0.5 ? treeCol * 1.5 : u < 0.66 ? band3 : u < 0.82 ? waterCol * 2.0 : vec3( 0.5, 0.4, 0.14 );
        dye = mix( mix( band1, band2, v ), dye, form.y );
        c = dye * ( 0.8 + 0.2 * vn( gp / 3.0 ) );
        if ( v > 0.45 ) c = mix( c, band3 * 0.95, step( 0.5, fract( f.x / 3.4 ) ) );   // striped cloth
        c *= 0.88 + 0.12 * step( 0.1, fract( f.y / 3.0 ) );
        s.spec = 0.04;
    }
    else
    {
        // Alleys: worn slabs, goods laid out, people going about, lamps on strings overhead.
        vec2 ti;
        float pe = tiles( gp, vec2( 7.0, 5.0 ), ti );
        c = paveCol * ( 0.8 + 0.3 * h12( ti ) ) * ( 1.0 - 0.35 * wline( pe, 0.3 ) );
        vec2 gi = floor( gp / 2.6 );
        c = mix( c, mix( glowCol, band3, h12( gi + 3.0 ) ) * 0.6, step( 0.86, h12( gi ) ) * 0.7 );
        vec2 pp = gp + vec2( 5.0 * sin( time * 0.4 + floor( gp.y / 6.0 ) ), 0.0 ), pi = floor( pp / 6.0 ), pf = ( pp / 6.0 - pi - 0.3 - 0.4 * h22( pi ) ) * 6.0;
        float man = ( 1.0 - smoothstep( 0.7, 1.2, length( pf ) ) ) * step( h12( pi + 7.0 ), 0.3 );
        c = mix( c, mix( band0 * 0.4, band3, h12( pi + 2.0 ) ), man );
        s.ao = 0.75;
        float pool = vn( gp / 21.0 + 3.0 );
        s.emit += warm * pool * pool * 0.06 * form.z;
    }
    vec2 lq = vec2( gp.x + 6.0 * sin( gp.y / 25.5 * 3.14159 ), gp.y ), bulb = vec2( mod( lq.x, 8.5 ) - 4.25, mod( gp.y - 32.0 + 2.0 * sin( gp.x / 21.0 ), 25.5 ) - 12.75 );
    s.emit += warm * ( 1.0 - smoothstep( 0.4, 1.2, length( bulb ) ) ) * form.z * 0.7 * step( 0.25, h12( floor( gp / vec2( 64.0, 25.5 ) ) ) );
    s.alb = c;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// A town afloat: round-cornered pontoons joined by bridges, houses and gardens on them, boats between. form: how many, how built up, light.
// ---------------------------------------------------------------------------------------------------------------

float pontoonH( float x, float g, const SurfaceShape &s )
{
    int   i, j;
    float cx, cy, e = hexCell( x, g, 164.0f, i, j, cx, cy );
    if ( hashf( i, j, s.m_seed + 201u ) > 0.25f + 0.72f * s.m_form[0] ) return -s.m_relief;
    return e > 13.0f ? 3.0f : -s.m_relief;
}

const char *PontoonFs = R"(
float g_e;
float deck( vec2 p, out ivec2 id, out vec2 rel, out float has )
{
    float e = hexes( p, 164.0, id, rel );
    has = step( ihs( id, 201u ), 0.25 + 0.72 * form.x );
    // Rounded corners: the corner of a hexagon lies 94.7 from its middle.
    return min( e - 13.0, ( 80.0 - length( rel ) ) );
}
float fine( vec2 p )
{
    ivec2 id;
    vec2 rel;
    float has, e = deck( p, id, rel, has );
    if ( has < 0.5 || e < 0.0 ) return 0.0;
    float k = ihs( id, 202u ), r = length( rel ), h = 3.0;
    // Houses in a ring, a block in the middle of some; two storeys here, one there.
    float a = atan( rel.y, rel.x ), n = 12.0 + floor( k * 7.0 ), sg = ( a / 6.2831853 + 0.5 ) * n, si = floor( sg );
    float wall = min( fract( sg ), 1.0 - fract( sg ) ) / n * 6.2831853 * r, u = ihs( id * 31 + ivec2( int( si ), 0 ), 203u );
    if ( e > 7.0 && e < 25.0 && wall > 1.3 && u < 0.35 + 0.6 * form.y ) h = 8.0 + floor( u * 9.0 ) * 1.1 + 3.0 * ( 1.0 - abs( e - 16.0 ) / 9.0 );
    if ( k > 0.55 && max( abs( rel.x ), abs( rel.y ) ) < 17.0 ) h = 15.0 + 3.0 * step( max( abs( rel.x ), abs( rel.y ) ), 9.0 );
    return h;
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    ivec2 id;
    vec2 rel;
    float has, e = deck( gp, id, rel, has ), k = ihs( id, 202u ), r = length( rel );
    // Bridges: from deck to deck over the borders between two that are there.
    float a = atan( rel.y, rel.x ), na = floor( a / 1.0471976 + 0.5 ) * 1.0471976;
    vec2 dir = vec2( cos( na ), sin( na ) );
    float across = abs( dot( rel, vec2( -dir.y, dir.x ) ) );
    vec2 other = gp - rel + dir * 164.0, orel;
    ivec2 oid;
    float ohas;
    deck( other, oid, orel, ohas );
    bool bridge = across < 6.0 && has > 0.5 && ohas > 0.5 && e < 1.0;
    s.n = vec3( 0.0, 1.0, 0.0 );
    vec3 warm = mix( vec3( 1.0, 0.78, 0.48 ), glowCol, 0.35 );
    vec3 c;
    if ( has > 0.5 && e > 0.0 )
    {
        float hh = relief2( s, gp, 0.8, 14.0, 1.0 );
        float n = 12.0 + floor( k * 7.0 ), si = floor( ( a / 6.2831853 + 0.5 ) * n ), u = ihs( id * 31 + ivec2( int( si ), 0 ), 203u );
        vec2 ti;
        float pe = tiles( gp, vec2( 10.0, 7.0 ), ti );
        c = mix( band1, band2, 0.4 + 0.35 * h12( ti ) ) * ( 1.0 - 0.3 * wline( pe, 0.3 ) );
        if ( hh > 5.0 )
        {
            c = u < 0.25 ? band3 : u < 0.5 ? mix( band2, glowCol2, 0.25 ) : u < 0.75 ? mix( band1, glowCol, 0.22 ) : band2;
            c *= 0.85 + 0.15 * step( 0.25, fract( e / 2.2 ) ) - 0.1 * vn( gp / 4.0 );
            vec2 w = mod( gp, vec2( 5.0 ) );
            float win = step( 1.5, w.x ) * step( w.x, 3.5 ) * step( 1.5, w.y ) * step( w.y, 3.5 ) * step( 0.8, h12( floor( gp / 5.0 ) + 2.0 ) );
            c = mix( c, vec3( 0.05, 0.07, 0.1 ), win );
            s.emit += warm * win * windows * 0.6 * form.z;
        }
        else if ( e > 26.0 )
        {
            // The common: garden plots or a market ring.
            float ang = floor( a / 6.2831853 * 8.0 );
            c = k < 0.4 ? mix( treeCol, band2, 0.3 * h12( vec2( ang, k ) ) ) * ( 0.7 + 0.45 * vn( gp / 2.5 ) ) * ( 0.8 + 0.25 * step( 0.4, fract( r / 4.5 ) ) ) : c;
            c = mix( c, band3 * 0.85, wline( r - 38.0, 1.6 ) );
        }
        c = mix( c, band3 * 0.95, 1.0 - smoothstep( 1.2, 2.0, e ) );   // the coaming
        float post = length( vec2( e - 3.4, ( fract( a / 6.2831853 * 26.0 ) - 0.5 ) * r * 0.2417 ) );
        s.emit += warm * ( 1.0 - smoothstep( 0.6, 1.4, post ) ) * form.z * ( 0.35 + 0.5 * night );
        s.spec = 0.08;
    }
    else if ( bridge )
    {
        c = band2 * ( 0.75 + 0.25 * step( 0.2, fract( dot( rel, dir ) / 3.2 ) ) );
        c = mix( c, band3, 1.0 - smoothstep( 0.4, 1.0, abs( across - 5.2 ) ) );
        s.spec = 0.05;
    }
    else
    {
        // Harbour water: calm, dark under the edges, boats moored along the decks.
        s.n = waveNormal( gp, waves );
        c = mix( waterCol, waterCol * 0.55, vn( gp / 70.0 + time * 0.02 ) );
        s.spec = 0.4;
        s.gloss = 180.0;
        float under = has > 0.5 ? smoothstep( -16.0, 0.0, e ) : 0.0;
        c = mix( c, waterCol * 1.5 + band2 * 0.06, under * 0.5 );
        float hs = 0.0;
        ivec2 i2;
        vec2 r2;
        float h2, e2 = deck( gp + sunP * 7.0, i2, r2, h2 );
        if ( h2 > 0.5 && e2 > 0.0 ) hs = 1.0;
        s.sun *= 1.0 - 0.55 * hs;
        c *= 1.0 - 0.35 * hs;
        float at = ( fract( a / 6.2831853 * 14.0 ) - 0.5 ) * r * 0.449, bi = floor( a / 6.2831853 * 14.0 );
        vec2 bq = vec2( at, e + 6.0 );
        float hull = length( bq / vec2( 7.0 * ( 1.0 - 0.08 * bq.x * step( 0.0, bq.x ) ), 2.4 ) );
        if ( has > 0.5 && hull < 1.0 && ihs( id * 17 + ivec2( int( bi ), 0 ), 205u ) < 0.4 )
        {
            c = mix( band3, mix( glowCol, glowCol2, h12( vec2( bi, k ) ) ), 0.35 ) * ( 0.85 - 0.4 * step( hull, 0.55 ) );
            s.n = vec3( 0.0, 1.0, 0.0 );
            s.spec = 0.1;
        }
        float foam = has > 0.5 ? ( 1.0 - smoothstep( 0.0, 1.6 + vn( gp / 4.0 + time * 0.3 ), -e ) ) * 0.35 : 0.0;
        c = mix( c, vec3( 0.7, 0.75, 0.78 ), foam );
    }
    s.alb = c;
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Drowned: a city of stone in clear shallow water, its towers near the light, its streets in the blue. form: depth, weed.
// ---------------------------------------------------------------------------------------------------------------

float drownedH( float x, float g, const SurfaceShape &s ) { return -s.m_relief + 0.0f * ( x + g ); }

const char *DrownedFs = R"(
// The stones' height over the streets, 0..30.
float fine( vec2 p )
{
    p += 5.0 * vec2( sin( p.y / 61.0 ), sin( p.x / 73.0 ) );
    vec2 T = vec2( 62.0, 56.0 ), b = floor( p / T ), q = p - ( b + 0.5 ) * T;
    float k = h12( b + 5.0 ), big = h12( floor( b / 3.0 ) + 17.0 );
    vec2 a = abs( q );
    if ( big < 0.22 )
    {
        // A round temple over three plots: steps, a ring of columns.
        vec2 c3 = ( floor( b / 3.0 ) * 3.0 + 1.5 ) * T, z = p - c3;
        float r = length( z );
        if ( r > 78.0 ) return 0.0;
        float an = atan( z.y, z.x ) / 6.2831853 * 26.0, col = length( vec2( r - 56.0, ( fract( an ) - 0.5 ) * r * 0.2417 ) );
        return min( 6.0, floor( ( 78.0 - r ) / 5.0 ) * 2.0 ) + ( col < 3.4 ? 13.0 : 0.0 ) + ( r < 34.0 && h12( vec2( floor( an / 5.0 ), 3.0 ) ) < 0.75 ? 9.0 * smoothstep( 34.0, 32.0, r ) : 0.0 );
    }
    float gone = vn( p / 12.0 ), d = max( a.x - 22.0, a.y - 19.0 );
    if ( d > 0.0 ) return 0.0;
    float H = 6.0 + 24.0 * k * k;
    // A shell of walls where the roof fell in, else a flat roof with a stair.
    if ( k > 0.35 && k < 0.75 ) return d > -4.0 && gone > 0.32 ? H : 2.0;
    return gone < 0.24 ? H * 0.5 : H - ( length( q - vec2( 12.0, 8.0 ) ) < 4.0 ? 4.0 : 0.0 );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float hh = relief2( s, gp, 0.8, 30.0, 1.0 );
    vec2 id;
    float pe = tiles( gp, vec2( 8.0, 8.0 ), id );
    vec3 c = mix( band1, band2, 0.3 + 0.4 * h12( id ) ) * ( 1.0 - 0.35 * wline( pe, 0.35 ) );
    c = mix( c, band3, smoothstep( 6.0, 26.0, hh ) * 0.5 );
    // Silt in the streets, weed on the stones, coral on the high ones.
    float silt = smoothstep( 0.35, 0.65, fbm3( gp / 50.0 ) ) * ( 1.0 - smoothstep( 0.5, 6.0, hh ) );
    c = mix( c, band2 * ( 0.85 + 0.2 * vn( gp / 4.0 ) ), silt );
    float weed = smoothstep( 0.62 - 0.3 * form.y, 0.75 - 0.25 * form.y, fbm3( gp / 23.0 + 8.0 ) + 0.1 * sin( time * 0.6 + gp.x * 0.06 ) );
    c = mix( c, treeCol * ( 0.55 + 0.7 * vn( vec2( gp.x / 1.7 + sin( time * 0.8 + gp.y * 0.1 ), gp.y / 5.0 ) ) ), weed * 0.75 );
    vec2 ci, cr, f = near2( gp / 5.5, 0.9, ci, cr );
    c = mix( c, mix( glowCol, glowCol2, h12( ci ) ) * 0.55, ( 1.0 - smoothstep( 0.25, 0.4, f.x ) ) * step( h12( ci + 5.0 ), 0.25 ) * smoothstep( 7.0, 16.0, hh ) );
    s.alb = c;
    // The higher, the less water above it.
    float depth = 6.0 + 26.0 * form.x - 0.95 * hh;
    if ( depth > 0.0 ) clearWater( s, gp, depth, 15.0 );
    float foam = ( 1.0 - smoothstep( 0.0, 2.6 + vn( gp / 5.0 + time * 0.3 ), abs( depth ) ) ) * step( 3.0, hh );
    s.alb = mix( s.alb, vec3( 0.7, 0.76, 0.78 ), foam * 0.4 );
    // Shoals passing.
    vec2 q = gp + vec2( time * 11.0, 9.0 * sin( time * 0.3 + gp.x / 90.0 ) ), qi = floor( q / vec2( 5.0, 3.6 ) ), qf = ( q / vec2( 5.0, 3.6 ) - qi - 0.5 ) * vec2( 5.0, 3.6 );
    float fish = ( 1.0 - smoothstep( 0.5, 1.0, length( qf / vec2( 1.9, 0.7 ) ) ) ) * step( 0.66, vn( q / 55.0 + 3.0 ) ) * step( h12( qi ), 0.6 );
    s.alb = mix( s.alb, band3 * 0.8, fish * 0.45 );
}
)";

// ---------------------------------------------------------------------------------------------------------------
// Motorways: a trunk along the flight, knots of ramps where others cross it, fields and suburbs around. form: traffic, how built up.
// ---------------------------------------------------------------------------------------------------------------

const char *MotorwayFs = R"(
const float KN = 860.0;
// Straight through every knot, over to another line between two of them.
float trunkX( float y )
{
    float n = floor( y / KN - 0.5 ), f = y / KN - 0.5 - n;
    return 360.0 + 210.0 * ( mix( ih( ivec2( int( n ), 211 ) ), ih( ivec2( int( n ) + 1, 211 ) ), smoothstep( 0.33, 0.67, f ) ) - 0.5 );
}
// A strip of lanes: a from its middle line, W half its width; its surface into c, its lights into e.
void lanes( inout vec3 c, inout vec3 em, float a, float along, float W, float id, inout float cover )
{
    if ( abs( a ) > W + 2.6 ) return;
    vec3 road = paveCol * 0.72 * ( 0.9 + 0.16 * vn( vec2( a / 1.5, along / 26.0 ) ) );
    float n = floor( W / 6.4 );
    road = mix( road, band3 * 0.85, wline( abs( a ) - W + 0.9, 0.35 ) );
    float lane = abs( mod( abs( a ), 6.4 ) - 0.0 );
    road = mix( road, band3 * 0.8, wline( min( lane, 6.4 - lane ), 0.3 ) * step( 0.55, fract( along / 11.0 ) ) * step( 1.0, abs( a ) ) * step( abs( a ), W - 3.0 ) );
    if ( W > 14.0 ) road = mix( road, treeCol * 0.8, step( abs( a ), 1.5 ) );
    road = mix( road, band3 * 0.7, step( W, abs( a ) ) );   // the barrier
    c = road;
    cover = 1.0;
    // What drives: white ahead, red behind.
    float dirS = W > 14.0 ? sign( a ) : 1.0, li = floor( abs( a ) / 6.4 ), sp = 1.2 + 0.5 * h12( vec2( li, id ) );
    float x = along / 27.0 - dirS * time * sp + 7.0 * h12( vec2( li + 3.0 * dirS, id ) ), ci = floor( x ), f = ( x - ci - 0.5 ) * 27.0, off = abs( a ) - ( li + 0.5 ) * 6.4;
    float on = step( h12( vec2( ci, li + 7.0 * dirS + id ) ), form.x * 0.75 ) * step( abs( a ), W - 1.0 );
    c = mix( c, mix( band0, band3, h12( vec2( ci, 4.0 ) ) ), on * step( abs( off ), 1.4 ) * step( abs( f ), 2.8 + 3.0 * step( 0.8, h12( vec2( ci, 9.0 ) ) ) ) );
    float fr = ( f - dirS * 7.0 ), bk = ( f + dirS * 4.0 );
    em += on * ( vec3( 1.0, 0.92, 0.74 ) * exp( -off * off / 2.4 - fr * fr / 16.0 ) * 0.22 + vec3( 1.0, 0.1, 0.06 ) * exp( -off * off / 1.0 - bk * bk / 1.6 ) * 0.4 ) * ( 0.3 + 0.8 * night );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    float ko = floor( gp.y / KN ), kc = ( ko + 0.5 ) * KN;
    float ta = gp.x - trunkX( gp.y ), sl = 0.0, ca = gp.y - kc - sl * ( gp.x - 360.0 );
    vec2 k = vec2( gp.x - trunkX( kc ), gp.y - kc - sl * ( trunkX( kc ) - 360.0 ) );
    // The land: strips of field and quarters of small houses.
    vec2 F = vec2( 96.0, 63.0 ), p2 = turn2( gp, 0.32 ), b = floor( p2 / F + vec2( 0.4 * floor( p2.y / 63.0 ), 0.0 ) );
    vec2 q = ( p2 / F + vec2( 0.4 * floor( p2.y / 63.0 ), 0.0 ) - b ) * F, e2 = min( q, F - q );
    float u = h12( b + 2.0 ), ed = min( e2.x, e2.y );
    vec3 c;
    if ( u < form.y )
    {
        // Suburb: houses along the plot's edge, gardens.
        vec2 hc = floor( q / vec2( 16.0, 21.0 ) ), hq = q - ( hc + 0.5 ) * vec2( 16.0, 21.0 );
        float hs = max( abs( hq.x ) - 5.2, abs( hq.y + 2.0 ) - 4.6 ), hk = h12( b * 9.0 + hc );
        c = treeCol * ( 0.75 + 0.4 * vn( gp / 3.0 ) );
        if ( hs < 0.0 && hk < 0.85 )
        {
            c = mix( band1, band2, fract( hk * 9.0 ) ) * ( hq.x > 0.0 ? 0.72 : 1.1 );
            c = mix( c, band3, wline( hq.x, 0.4 ) * 0.5 );
        }
        else if ( hs < 5.0 && hq.x * sunP.x + hq.y * sunP.y < -2.0 ) c *= 0.6;
        s.emit += vec3( 1.0, 0.8, 0.5 ) * ( 1.0 - smoothstep( 0.5, 1.2, length( hq - vec2( 0.0, -8.0 ) ) ) ) * windows * 0.6;
        c = mix( c, paveCol * 0.8, 1.0 - smoothstep( 2.0, 2.6, ed ) );
    }
    else
    {
        float row = 0.5 + 0.5 * sin( ( h12( b + 4.0 ) < 0.5 ? q.x : q.y ) * 1.5 );
        c = mix( mix( treeCol, band1, h12( b + 7.0 ) ), band2, step( 0.75, h12( b + 8.0 ) ) * 0.7 ) * ( 0.75 + 0.2 * row + 0.15 * vn( gp / 9.0 ) );
        c = mix( c, treeCol * 0.55 * ( 0.7 + 0.7 * vn( gp / 2.5 ) ), 1.0 - smoothstep( 1.6, 2.8, ed ) );   // hedges
    }
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.5 );
    float cover = 0.0;
    vec3 em = vec3( 0.0 );
    // The knot: loops in the four corners, long ramps outside them.
    vec2 ak = abs( k );
    float quad = ( k.x > 0.0 ? 1.0 : 0.0 ) + ( k.y > 0.0 ? 2.0 : 0.0 ), R = 47.0;
    vec2 lc = ak - vec2( 19.0 + R );
    float loop = length( lc ) - R, ang = atan( lc.y, lc.x ) * R;
    lanes( c, em, loop, ang, 4.2, 40.0 + quad, cover );
    float ramp = length( ak - vec2( 232.0, 232.0 ) ) - 213.0;
    if ( ak.x < 232.0 && ak.y < 232.0 ) lanes( c, em, ramp, atan( ak.y - 232.0, ak.x - 232.0 ) * 213.0, 4.2, 50.0 + quad, cover );
    // The trunk, and over it the crossing road on its bridge.
    lanes( c, em, ta, gp.y, 20.0, 1.0, cover );
    float under = 0.0;
    vec2 to = gp + sunP * 10.0;
    float ca2 = to.y - kc - sl * ( to.x - 360.0 );
    if ( abs( ca2 ) < 16.0 && abs( ca ) > 14.0 && abs( ta ) < 34.0 ) under = 1.0;
    lanes( c, em, ca, gp.x, 14.4, 20.0 + ko, cover );
    if ( abs( ca ) < 17.0 && abs( ta ) < 30.0 ) c = mix( c, band3, wline( abs( ca ) - 16.0, 1.2 ) );
    s.sun *= 1.0 - 0.7 * under;
    s.ao *= 1.0 - 0.3 * under;
    // Tall lamps down the middle of the trunk.
    float lm = length( vec2( ta, mod( gp.y, 62.0 ) - 31.0 ) );
    em += mix( vec3( 1.0, 0.72, 0.4 ), glowCol, 0.3 ) * ( ( 1.0 - smoothstep( 0.7, 1.6, lm ) ) * 0.8 + exp( -lm * lm / 260.0 ) * 0.12 ) * night;
    s.emit = cover > 0.5 ? em : s.emit;
    s.alb = c;
    s.spec = 0.06 * cover;
}
)";

void motorwayProps( PropPlace &p )
{
    // Trees along the fields.
    for ( int i = 0; i < 26; ++i )
    {
        Vector2 w = { p.m_rng.range( p.m_x0, p.m_x1 ), p.m_g0 + p.m_rng.range( 0, ChunkLen ) }, q = p.pattern( w );
        float   r = p.m_rng.range( 2.5f, 5.5f ), k = p.m_rng.unit();
        float   n = std::floor( q.y / 860.0f - 0.5f ), f = q.y / 860.0f - 0.5f - n, kc = ( std::floor( q.y / 860.0f ) + 0.5f ) * 860.0f;
        float   tx = 360.0f + 210.0f * ( lerpf( hashf( (int)n, 211, p.m_shape.m_seed ), hashf( (int)n + 1, 211, p.m_shape.m_seed ), smooth( 0.33f, 0.67f, f ) ) - 0.5f );
        if ( std::fabs( q.x - tx ) < 34.0f || std::fabs( q.y - kc ) < 230.0f ) continue;
        p.m_b.dome( p.at( w, p.m_height( w.x, w.y ) ), r, r * 1.3f, withAlpha( scaleColor( p.m_tree, 0.7f + 0.5f * k ), 0 ), M_PLANT, k, 8, 3 );
    }
}

// ---------------------------------------------------------------------------------------------------------------
// An airfield: a runway along the flight, taxiways, aprons with machines on them. form: how busy, lights, how worn.
// ---------------------------------------------------------------------------------------------------------------

const char *AirfieldFs = R"(
// A parked machine at the middle, nose up: inside below 0.
float craft( vec2 q, float k )
{
    q.x = abs( q.x );
    float body = length( q / vec2( 2.6, 15.0 ) ) - 1.0;
    float sweep = k < 0.5 ? 0.9 : 0.35, wing = max( q.x - ( k < 0.5 ? 12.0 : 17.0 ), abs( q.y + 1.0 + q.x * sweep ) - ( 5.0 - 0.24 * q.x ) );
    float tail = max( q.x - 6.0, abs( q.y + 12.5 + q.x * 0.5 ) - 1.9 );
    return min( body * 2.6, min( wing, tail ) );
}
void land( inout Surf s, vec2 gp, float h, float raw, vec4 m )
{
    s.n = mix( s.n, vec3( 0.0, 1.0, 0.0 ), 0.7 );
    float rx = gp.x - 268.0, tx = gp.x - 402.0, y = gp.y, n = fbm3( gp / 70.0 );
    // Grass, mown in strips, worn.
    vec3 c = mix( treeCol, band1, smoothstep( 0.45, 0.75, n ) * form.z ) * ( 0.8 + 0.12 * step( 0.5, fract( ( gp.x - gp.y ) / 34.0 ) ) + 0.22 * vn( gp / 2.7 ) );
    vec3 conc = mix( band1, band2, 0.35 + 0.35 * h12( floor( gp / 17.0 ) ) ) * ( 0.9 + 0.12 * vn( gp / 3.0 ) );
    vec2 jo = abs( fract( gp / 17.0 ) - 0.5 ) * 17.0;
    conc *= 1.0 - 0.35 * wline( 8.5 - max( jo.x, jo.y ), 0.3 );
    vec3 paintC = band3 * 1.05, em = vec3( 0.0 );
    vec3 blueL = mix( vec3( 0.25, 0.45, 1.0 ), glowCol2, 0.3 ), warm = mix( vec3( 1.0, 0.85, 0.6 ), glowCol, 0.3 );
    // Links between runway and taxiway, slanting; the apron beyond the taxiway.
    float ly = mod( y + 40.0, 390.0 ) - 195.0, lk = abs( ly - tx * 0.55 );
    if ( gp.x > 268.0 && gp.x < 402.0 && lk < 15.0 )
    {
        c = conc;
        c = mix( c, glowCol * 0.9, wline( ly - tx * 0.55, 0.5 ) );
        em += blueL * ( 1.0 - smoothstep( 0.6, 1.4, length( vec2( lk - 14.0, mod( gp.x, 16.0 ) - 8.0 ) ) ) );
        c = mix( c, glowCol * 0.8, wline( gp.x - 322.0, 0.7 ) + wline( gp.x - 325.0, 0.7 ) * step( 0.5, fract( y / 3.0 ) ) );
    }
    float ay = mod( y, 520.0 ), ak = floor( y / 520.0 );
    bool apron = gp.x > 402.0 && ay > 60.0 && ay < 470.0;
    if ( apron )
    {
        c = conc * 0.95;
        vec2 st = vec2( gp.x - 470.0, ay - 60.0 ), sc = floor( st / vec2( 58.0, 51.0 ) ), sq = st - ( sc + 0.5 ) * vec2( 58.0, 51.0 );
        if ( gp.x > 470.0 )
        {
            float k = h12( sc + ak * 7.0 ), d = craft( sq - vec2( 0.0, 2.0 ), k );
            c = mix( c, glowCol * 0.8, wline( abs( sq.x ) - 21.0, 0.5 ) + wline( sq.x, 0.4 ) * step( sq.y, -8.0 ) );
            float oil = smoothstep( 0.5, 0.8, vn( sq / 9.0 + k * 20.0 ) ) * ( 1.0 - smoothstep( 8.0, 20.0, length( sq ) ) );
            c *= 1.0 - 0.45 * oil;
            if ( k < form.x )
            {
                float ds = craft( sq - vec2( 0.0, 2.0 ) + sunP * 4.5, k );
                s.sun *= ds < 0.0 && d > 0.0 ? 0.35 : 1.0;
                if ( d < 0.0 )
                {
                    c = mix( band2, band3, 0.4 + 0.5 * k ) * ( 0.8 + 0.25 * smoothstep( -3.0, 0.0, d ) );
                    c = mix( c, mix( glowCol, glowCol2, step( 0.5, fract( k * 7.0 ) ) ) * 0.6, step( abs( sq.x ), 1.1 ) * step( sq.y, 4.0 ) );
                    c = mix( c, vec3( 0.04, 0.06, 0.09 ), step( length( ( sq - vec2( 0.0, 11.0 ) ) / vec2( 1.2, 2.8 ) ), 1.0 ) );
                    s.spec = 0.35;
                    s.gloss = 40.0;
                }
            }
        }
        em += warm * exp( -pow( mod( ay, 103.0 ) - 51.0, 2.0 ) / 500.0 - pow( gp.x - 466.0, 2.0 ) / 900.0 ) * 0.12 * night;
    }
    if ( abs( tx ) < 15.0 )
    {
        c = conc;
        c = mix( c, glowCol * 0.9, wline( tx, 0.55 ) );
        c = mix( c, paintC * 0.7, wline( abs( tx ) - 13.6, 0.4 ) );
        em += blueL * ( 1.0 - smoothstep( 0.6, 1.5, length( vec2( abs( tx ) - 14.2, mod( y, 24.0 ) - 12.0 ) ) ) );
    }
    if ( abs( rx ) < 43.0 )
    {
        // The runway: tar, rubber where they touch down, thresholds and a number every so often.
        float ry = mod( y, 1500.0 ), a = abs( rx );
        c = paveCol * 0.62 * ( 0.9 + 0.2 * vn( vec2( rx / 2.0, y / 30.0 ) ) );
        float rubber = smoothstep( 300.0, 420.0, ry ) * ( 1.0 - smoothstep( 640.0, 800.0, ry ) ) * exp( -pow( a - 8.0, 2.0 ) / 26.0 ) * vn( vec2( rx / 1.3, y / 60.0 ) );
        c *= 1.0 - 0.75 * rubber;
        c = mix( c, paintC, step( a, 0.9 ) * step( 0.42, fract( y / 52.0 ) ) );
        c = mix( c, paintC, step( abs( a - 38.5 ), 0.8 ) );
        float bars = step( 60.0, ry ) * step( ry, 118.0 ) * step( 5.0, a ) * step( a, 35.0 ) * step( 0.45, fract( a / 5.6 ) );
        bars = max( bars, step( abs( abs( ry - 470.0 ) - 0.0 ), 24.0 ) * step( abs( a - 19.0 ), 4.0 ) );
        bars = max( bars, step( abs( ry - 330.0 ), 13.0 ) * ( step( abs( a - 12.0 ), 1.4 ) + step( abs( a - 19.0 ), 1.4 ) ) );
        // The number: two figures out of bars.
        vec2 f = vec2( a - 11.0, ry - 178.0 );
        float fig = max( step( abs( abs( f.x ) - 6.0 ), 1.5 ) * step( abs( f.y ), 17.0 ), step( abs( f.x ), 6.0 ) * step( min( abs( abs( f.y ) - 15.5 ), abs( f.y ) + ( rx > 0.0 ? 0.0 : 9.0 ) ), 1.5 ) );
        bars = max( bars, fig );
        c = mix( c, paintC, clamp( bars, 0.0, 1.0 ) * ( 1.0 - 0.6 * form.z * vn( gp / 4.0 ) ) );
        em += warm * ( 1.0 - smoothstep( 0.7, 1.7, length( vec2( a - 41.5, mod( y, 30.0 ) - 15.0 ) ) ) ) * 1.2;
        // The rabbit: a light running down the middle to the threshold.
        float run = fract( ry / 240.0 - time * 1.2 );
        em += vec3( 0.9, 0.95, 1.0 ) * ( 1.0 - smoothstep( 0.8, 1.9, length( vec2( rx, mod( y, 20.0 ) - 10.0 ) ) ) ) * smoothstep( 0.93, 1.0, run ) * step( ry, 480.0 ) * 1.2;
    }
    // Windsock, signs: small lit boards beside the taxiway.
    vec2 sg = vec2( gp.x - 338.0, mod( y, 195.0 ) - 80.0 );
    if ( box2( sg, vec2( 5.0, 2.2 ) ) < 0.0 && !apron ) { c = vec3( 0.03 ); em += glowCol * 0.4 * step( 0.45, h12( floor( gp / 1.6 ) ) ); }
    s.emit += em * form.y * ( 0.3 + 0.7 * max( night, 0.35 ) );
    s.alb = c * ( 0.92 + 0.14 * n );
}
)";

void airfieldProps( PropPlace &p )
{
    // Hangars along the far side of the apron, a tower, floodlight masts.
    p.cells( 520.0f / 5.0f, 520.0f / 5.0f, [&]( int ix, int iy, Vector2 w ) {
        Vector2 q = p.pattern( w );
        float   k = hashf( ix, iy, p.m_shape.m_seed + 221u );
        if ( q.x > 116.0f || q.x < -260.0f || k > 0.75f ) return;
        float h = p.m_height( w.x, w.y );
        p.m_b.cast( h );
        Color a = withAlpha( scaleColor( p.m_prop, 0.7f + 0.4f * k ), 0 );
        if ( k < 0.55f ) p.m_b.gable( p.at( w, h + 6 ), { 36, 6, 24 }, 8, scaleColor( a, 1.1f ), a, M_HALL, M_METAL, k );
        else
        {
            p.m_b.box( p.at( w, h + 14 ), { 5, 14, 5 }, a, a, M_BUILDING, k );
            p.m_b.cylinder( p.at( w, h + 28 ), 8, 9.5f, 6, 10, scaleColor( a, 0.6f ), a, M_BUILDING, M_METAL, k );
            p.m_b.lamp( p.at( w, h + 35 ), 1.1f, { 255, 70, 40, 200 }, 0.5f, k );
        }
    } );
}

}   // namespace

const SurfaceKind TownKinds[] = {
    { "oldtown", flatH, OldtownFs, oldtownProps },
    { "towers", flatH, TowersFs, towersProps },
    { "quarters", flatH, QuartersFs, quartersProps },
    { "bazaar", flatH, BazaarFs, nullptr },
    { "pontoon", pontoonH, PontoonFs, nullptr, true },
    { "drowned", drownedH, DrownedFs, nullptr, true },
    { "motorway", flatH, MotorwayFs, motorwayProps },
    { "airfield", flatH, AirfieldFs, airfieldProps },
};
const int TownCount = (int)( sizeof( TownKinds ) / sizeof( TownKinds[0] ) );

}   // namespace zenith
