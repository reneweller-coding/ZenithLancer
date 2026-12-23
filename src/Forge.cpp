/**
 * @file Forge.cpp
 * @brief The model builder.
 * @author Rene Weller
 */
#include "Forge.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <functional>

namespace zenith
{

namespace
{

constexpr float Far = 1000.0f;     ///< "no edge here" (the shader's distance to the next edge)
constexpr float Crease = 0.79f;    ///< faces that bend by less than about 38 degrees are one smooth surface
constexpr float Facets = 2.0f;     ///< a crease no two faces pass: every face stays flat

/** @brief A corner of a face: its place, its normal (0: the face's own) and its place on the part (in plates). */
struct Corner
{
    Vector3 m_p = { 0, 0, 0 };
    Vector3 m_n = { 0, 0, 0 };
    Vector2 m_uv = { 0, 0 };
};

/** @brief A net of points, rows by columns, that becomes a surface. */
struct Net
{
    int                  m_rows = 0, m_cols = 0;
    std::vector<Vector3> m_p;                 ///< the points
    std::vector<Vector3> m_form;              ///< the points the normals are taken from (empty: the points themselves)
    std::vector<Vector2> m_uv;
    bool                 m_loop = false;      ///< the last column lies on the first
    bool                 m_loopRows = false;  ///< ... and the last row on the first

    Net( int rows, int cols ) : m_rows( rows ), m_cols( cols ), m_p( (size_t)rows * cols ), m_uv( (size_t)rows * cols ) {}
    size_t at( int i, int j ) const { return (size_t)i * m_cols + j; }
};

/** @brief Gathers triangles with all the shader wants to know of them. */
struct MeshB
{
    std::vector<float>         m_pos, m_nrm, m_uv, m_uv2, m_edge;
    std::vector<unsigned char> m_col;
    Rng                        m_rng;
    float                      m_noise = 0.0f;      ///< brightness noise per face
    float                      m_scale = 1.0f;      ///< the model's scale (distances are kept in its own units)
    SurfE                      m_surf = SurfE::PLAIN;
    float                      m_seed = 0.0f;       ///< the part's own number (0..1)
    int                        m_kick = 0;          ///< 1, 2: thrown back when the front, the rear gun fires

    /**
     * @brief A flat face whose normal points away from 'inside'; its corners are put counter-clockwise as seen from
     *        outside, so what turns away from the camera is not drawn.
     * @param[in] c       its corners in turn
     * @param[in] n       3 or 4 of them
     * @param[in] hard    bit k: the edge from corner k to the next is a real edge
     * @param[in] col     its colour
     * @param[in] inside  a point behind it
     * @param[in] way     1, -1: outside is where the corners' own order says, or the other side (0: 'inside' decides)
     */
    void face( const Corner *c, int n, unsigned hard, Color col, Vector3 inside, int way = 0 )
    {
        Vector3 nrm = Vector3CrossProduct( Vector3Subtract( c[1].m_p, c[0].m_p ), Vector3Subtract( c[2].m_p, c[0].m_p ) );
        if ( n == 4 && Vector3Length( nrm ) < 1e-6f )
            nrm = Vector3CrossProduct( Vector3Subtract( c[2].m_p, c[0].m_p ), Vector3Subtract( c[3].m_p, c[0].m_p ) );
        float l = Vector3Length( nrm );
        if ( l < 1e-7f ) return;
        nrm = Vector3Scale( nrm, 1.0f / l );
        Vector3 mid = { 0, 0, 0 };
        for ( int i = 0; i < n; ++i ) mid = Vector3Add( mid, Vector3Scale( c[i].m_p, 1.0f / n ) );
        const bool turned = way != 0 ? way < 0 : Vector3DotProduct( nrm, Vector3Subtract( mid, inside ) ) < 0;
        if ( turned ) nrm = Vector3Negate( nrm );
        float k = m_noise > 0 ? 1.0f + m_rng.range( -m_noise, m_noise ) : 1.0f;
        Color fc = scaleColor( col, k );
        // How far each corner is from each real edge: linear over the face, so the shader reads the exact distance.
        float d[4][4];
        for ( int e = 0; e < 4; ++e )
        {
            bool    real = e < n && ( hard >> e & 1u );
            Vector3 a = c[e < n ? e : 0].m_p, b = c[e < n ? ( e + 1 ) % n : 0].m_p, ab = Vector3Subtract( b, a );
            float   el = Vector3Length( ab );
            for ( int i = 0; i < n; ++i )
                d[i][e] = real && el > 1e-5f
                              ? Vector3Length( Vector3CrossProduct( Vector3Subtract( c[i].m_p, a ), ab ) ) / el * m_scale
                              : Far;
        }
        static const int orders[2][6] = { { 0, 1, 2, 0, 2, 3 }, { 0, 2, 1, 0, 3, 2 } };
        const int       *order = orders[turned ? 1 : 0];
        for ( int t = 0; t < ( n == 4 ? 6 : 3 ); ++t )
        {
            const Corner &v = c[order[t]];
            Vector3       vn = Vector3LengthSqr( v.m_n ) > 0.01f ? v.m_n : nrm;
            if ( Vector3DotProduct( vn, nrm ) < 0 ) vn = Vector3Negate( vn );
            m_pos.insert( m_pos.end(), { v.m_p.x, v.m_p.y, v.m_p.z } );
            m_nrm.insert( m_nrm.end(), { vn.x, vn.y, vn.z } );
            m_col.insert( m_col.end(), { fc.r, fc.g, fc.b, fc.a } );
            m_uv.insert( m_uv.end(), { v.m_uv.x, v.m_uv.y } );
            m_uv2.insert( m_uv2.end(), { (float)(int)m_surf + m_seed * 0.9f, (float)m_kick } );
            m_edge.insert( m_edge.end(), { d[order[t]][0], d[order[t]][1], d[order[t]][2], d[order[t]][3] } );
        }
    }

    /**
     * @brief A surface through a net of points: smooth where it bends gently, with an edge where it breaks.
     * @param[in] net     the points
     * @param[in] crease  the cosine two faces must exceed to be one smooth surface (Facets: none)
     * @param[in] rim     which of its borders are real edges: 1 first row, 2 last row, 4 first column, 8 last column
     * @param[in] col     a face's colour by row and column
     * @param[in] inside  a point behind a face
     * @param[in] cut     more real edges: whether the border before a face's row (true) or column (false) is one
     */
    void sheet( const Net &net, float crease, unsigned rim, const std::function<Color( int, int )> &col,
                const std::function<Vector3( int, int )> &inside, const std::function<bool( int, int, bool )> &cut = nullptr )
    {
        const int                   R = net.m_rows - 1, C = net.m_cols - 1;
        const std::vector<Vector3> &form = net.m_form.empty() ? net.m_p : net.m_form;
        std::vector<Vector3>        fn( (size_t)R * C );
        float                       vote = 0.0f;
        for ( int i = 0; i < R; ++i )
            for ( int j = 0; j < C; ++j )
            {
                // The diagonals' cross product: right for a quad and for one closed to a triangle.
                Vector3 a = Vector3Subtract( form[net.at( i + 1, j + 1 )], form[net.at( i, j )] );
                Vector3 b = Vector3Subtract( form[net.at( i + 1, j )], form[net.at( i, j + 1 )] );
                Vector3 n = Vector3CrossProduct( a, b );
                float   l = Vector3Length( n );
                Vector3 mid = Vector3Lerp( form[net.at( i, j )], form[net.at( i + 1, j + 1 )], 0.5f );
                vote += Vector3DotProduct( n, Vector3Subtract( mid, inside( i, j ) ) );
                fn[(size_t)i * C + j] = l > 1e-9f ? Vector3Scale( n, 1.0f / l ) : Vector3{ 0, 0, 0 };
            }
        // The whole net has one outside: its faces decide together (a step in a turned body would not know alone).
        const int way = vote < 0 ? -1 : 1;
        if ( way < 0 )
            for ( Vector3 &n : fn ) n = Vector3Negate( n );
        auto normalAt = [&]( int i, int j, Vector3 &out ) {
            if ( net.m_loop ) j = ( j + C ) % C;
            if ( net.m_loopRows ) i = ( i + R ) % R;
            if ( i < 0 || i >= R || j < 0 || j >= C ) return false;
            out = fn[(size_t)i * C + j];
            return Vector3LengthSqr( out ) > 0.5f;
        };
        for ( int i = 0; i < R; ++i )
            for ( int j = 0; j < C; ++j )
            {
                const Vector3 own = fn[(size_t)i * C + j];
                Corner        c[4];
                for ( int k = 0; k < 4; ++k )
                {
                    int ci = k >= 2 ? 1 : 0, cj = k == 1 || k == 2 ? 1 : 0;
                    c[k].m_p = net.m_p[net.at( i + ci, j + cj )];
                    c[k].m_uv = net.m_uv[net.at( i + ci, j + cj )];
                    Vector3 sum = { 0, 0, 0 }, o;
                    for ( int a = 0; a < 2; ++a )
                        for ( int b = 0; b < 2; ++b )
                            if ( normalAt( i + ci - a, j + cj - b, o ) && Vector3DotProduct( o, own ) > crease )
                                sum = Vector3Add( sum, o );
                    c[k].m_n = crease < 1.5f && Vector3LengthSqr( sum ) > 0.01f ? Vector3Normalize( sum ) : own;
                }
                unsigned hard = 0;
                Vector3  o;
                auto     edge = [&]( int bit, bool there, unsigned border ) {
                    if ( there ? Vector3DotProduct( o, own ) < std::min( crease, 0.99f ) : ( rim & border ) != 0 ) hard |= 1u << bit;
                };
                bool there = normalAt( i - 1, j, o );
                edge( 0, there, i == 0 ? 1u : 0u );
                there = normalAt( i, j + 1, o );
                edge( 1, there, j == C - 1 ? 8u : 0u );
                there = normalAt( i + 1, j, o );
                edge( 2, there, i == R - 1 ? 2u : 0u );
                there = normalAt( i, j - 1, o );
                edge( 3, there, j == 0 ? 4u : 0u );
                if ( cut )
                {
                    if ( cut( i, j, true ) ) hard |= 1u;
                    if ( cut( i, j + 1, false ) ) hard |= 2u;
                    if ( cut( i + 1, j, true ) ) hard |= 4u;
                    if ( cut( i, j, false ) ) hard |= 8u;
                }
                if ( m_surf == SurfE::ROCK ) hard = 0;
                // A closed end: a triangle, or the shader would see an edge without length.
                bool tipA = Vector3Distance( c[0].m_p, c[1].m_p ) < 1e-5f, tipB = Vector3Distance( c[2].m_p, c[3].m_p ) < 1e-5f;
                if ( tipA && tipB ) continue;
                if ( tipA )
                {
                    Corner   t[3] = { c[0], c[2], c[3] };
                    unsigned h = ( hard & 2u ? 1u : 0u ) | ( hard & 4u ? 2u : 0u ) | ( hard & 8u ? 4u : 0u );
                    t[0].m_uv = Vector2Lerp( c[0].m_uv, c[1].m_uv, 0.5f );
                    face( t, 3, h, col( i, j ), {}, way );
                }
                else if ( tipB )
                {
                    Corner   t[3] = { c[0], c[1], c[2] };
                    unsigned h = ( hard & 1u ? 1u : 0u ) | ( hard & 2u ? 2u : 0u ) | ( hard & 8u ? 4u : 0u );
                    t[2].m_uv = Vector2Lerp( c[2].m_uv, c[3].m_uv, 0.5f );
                    face( t, 3, h, col( i, j ), {}, way );
                }
                else
                    face( c, 4, hard, col( i, j ), {}, way );
            }
    }

    /** @return whether something built so far lies at a place, and how high its upper side is */
    bool topAt( float x, float z, float &y ) const { return Forge::topAt( m_pos.data(), (int)( m_pos.size() / 9 ), x, z, y ); }

    /** @return the mesh (uploaded if asked) */
    Mesh mesh( bool upload )
    {
        Mesh m = {};
        m.vertexCount = (int)( m_pos.size() / 3 );
        m.triangleCount = m.vertexCount / 3;
        if ( m.vertexCount == 0 ) return m;
        auto copy = []( const std::vector<float> &v ) {
            float *p = (float *)MemAlloc( (unsigned)( v.size() * sizeof( float ) ) );
            memcpy( p, v.data(), v.size() * sizeof( float ) );
            return p;
        };
        m.vertices = copy( m_pos );
        m.normals = copy( m_nrm );
        m.texcoords = copy( m_uv );
        m.texcoords2 = copy( m_uv2 );
        m.tangents = copy( m_edge );
        m.colors = (unsigned char *)MemAlloc( (unsigned)m_col.size() );
        memcpy( m.colors, m_col.data(), m_col.size() );
        if ( upload ) UploadMesh( &m, false );
        return m;
    }
};

/** @brief A part's place and turn: applied to its own points. */
struct Xf
{
    Vector3 m_at = { 0, 0, 0 };
    float   m_yaw = 0.0f;     ///< degrees about y
    float   m_pitch = 0.0f;   ///< degrees about x
    float   m_roll = 0.0f;    ///< degrees about z
    bool    m_flip = false;   ///< mirrored to -x

    Vector3 operator()( Vector3 p ) const
    {
        if ( m_roll != 0 ) p = Vector3RotateByAxisAngle( p, { 0, 0, 1 }, m_roll * Deg );
        if ( m_pitch != 0 ) p = Vector3RotateByAxisAngle( p, { 1, 0, 0 }, m_pitch * Deg );
        if ( m_yaw != 0 ) p = Vector3RotateByAxisAngle( p, { 0, 1, 0 }, -m_yaw * Deg );
        p = Vector3Add( p, m_at );
        if ( m_flip ) p.x = -p.x;
        return p;
    }
};

/** @brief The width of a hull along its length (u = 0 nose .. 1 tail). */
float hullWidth( const std::string &shape, float u )
{
    u = clampf( u, 0.0f, 1.0f );
    const float arch = std::max( 0.0f, std::sin( Pi * u ) );   // a hair below 0 at the tail, and no root of that
    if ( shape == "cigar" ) return std::pow( arch, 0.5f );
    if ( shape == "wedge" ) return 0.18f + 0.82f * std::pow( u, 0.8f );
    if ( shape == "blob" ) return std::pow( arch, 0.7f ) * ( 0.85f + 0.15f * arch );
    if ( shape == "box" ) return u < 0.08f ? 0.75f + u * 3.1f : u > 0.92f ? 0.75f + ( 1 - u ) * 3.1f : 1.0f;
    if ( shape == "needle" ) return std::pow( arch, 1.4f );
    if ( shape == "tear" ) return u < 0.35f ? std::sin( u / 0.35f * Pi * 0.5f ) : std::pow( std::max( 0.0f, std::cos( ( u - 0.35f ) / 0.65f * Pi * 0.5f ) ), 0.7f );
    if ( shape == "hammer" ) return u < 0.28f ? 1.0f : 0.42f + 0.1f * ( 1 - u );
    if ( shape == "arrow" ) return u < 0.55f ? u / 0.55f : ( u < 0.72f ? 0.45f : 0.45f + ( u - 0.72f ) * 1.4f );
    if ( shape == "hex" ) return u < 0.25f ? 0.5f + u * 2.0f : u > 0.75f ? 0.5f + ( 1 - u ) * 2.0f : 1.0f;
    // dart: a sharp nose, widest at two thirds, a little narrower at the tail
    return u < 0.68f ? std::pow( u / 0.68f, 0.85f ) : 1.0f - ( u - 0.68f ) / 0.32f * 0.3f;
}

/** @brief The height of a hull along its length. */
float hullHeight( const std::string &shape, float u )
{
    if ( shape == "box" || shape == "hex" ) return hullWidth( shape, u );
    if ( shape == "wedge" ) return 0.35f + 0.65f * std::sin( Pi * clampf( u * 0.85f + 0.1f, 0, 1 ) );
    return std::pow( std::max( 0.05f, std::sin( Pi * clampf( u * 0.92f + 0.05f, 0, 1 ) ) ), 0.6f );
}

/** @brief A superellipse point: round 2 is an ellipse, larger is boxier. */
Vector2 superellipse( float a, float round )
{
    float c = std::cos( a ), s = std::sin( a );
    float e = 2.0f / std::max( 0.5f, round );
    return { ( c < 0 ? -1.0f : 1.0f ) * std::pow( std::fabs( c ), e ), ( s < 0 ? -1.0f : 1.0f ) * std::pow( std::fabs( s ), e ) };
}

/** @brief A number in 0..1 for two whole numbers (the same everywhere). */
float hash2( int i, int j )
{
    uint32_t k = (uint32_t)i * 374761393u + (uint32_t)j * 668265263u + 1013u;
    k = ( k ^ ( k >> 13 ) ) * 1274126177u;
    return ( ( k ^ ( k >> 16 ) ) & 0xffff ) / 65535.0f;
}

/** @brief How many sides a round thing gets: what the data ask for, more for large ones that are meant to be round. */
int sides( const Line &p, int def, float r )
{
    if ( !p.has( "seg" ) ) return std::clamp( (int)( def + r * 0.35f ), def, 40 );
    int seg = std::clamp( p.integer( "seg", def ), 3, 48 );
    // Few sides are a shape of their own (a hexagon, an octagon); from ten on it stands for a circle.
    return seg < 10 ? seg : std::clamp( std::max( seg, (int)( 12 + r * 0.35f ) ), 3, 40 );
}

/** @brief The angle from the nose's direction, the same on both sides (so plates lie symmetrically). */
float fold( float a )
{
    return std::acos( clampf( -std::sin( a ), -1.0f, 1.0f ) );
}

/** @brief What a part is made of, from its kind, its colour and the model's skin. */
SurfE surfaceOf( const Line &p, const std::string &skin, Color col, float emit )
{
    const std::string &k = p.m_key;
    if ( p.has( "surf" ) )
    {
        static const char *names[] = { "plain", "paint", "metal", "glass", "dark", "grown", "crystal", "rock", "lamp", "lattice" };
        std::string        s = p.str( "surf" );
        for ( int i = 0; i < 10; ++i )
            if ( s == names[i] ) return (SurfE)i;
    }
    if ( k == "light" ) return SurfE::LAMP;
    if ( k == "crystal" ) return SurfE::CRYSTAL;
    if ( skin == "rock" ) return SurfE::ROCK;
    bool stone = ( k == "sphere" || k == "ball" ) && p.num( "noise", 0.0f ) >= 0.15f;
    if ( stone && skin.empty() ) return SurfE::ROCK;
    float mx = std::max( col.r, std::max( col.g, col.b ) ) / 255.0f, mn = std::min( col.r, std::min( col.g, col.b ) ) / 255.0f;
    float lum = ( 0.3f * col.r + 0.59f * col.g + 0.11f * col.b ) / 255.0f, sat = mx > 0.01f ? ( mx - mn ) / mx : 0.0f;
    if ( k == "engine" || k == "gun" ) return SurfE::METAL;
    if ( skin == "grown" ) return SurfE::GROWN;
    if ( skin == "crystal" ) return SurfE::LATTICE;
    // A canopy: a long glowing dome, or one the data call glass.
    if ( k == "dome" && ( p.num( "glass", 0 ) > 0 || ( emit >= 0.2f && emit < 0.85f && p.num( "rz", 0 ) > p.num( "rx", 1 ) * 1.25f ) ) )
        return SurfE::GLASS;
    if ( emit < 0.15f && lum < 0.11f ) return SurfE::DARK;
    if ( emit < 0.15f && ( k == "greeble" || ( sat < 0.16f && lum < 0.5f ) ) ) return SurfE::METAL;
    return SurfE::PAINT;
}

/** @brief How large the plates of a part of a size are: they grow with it, but more slowly than it does. */
float plateSize( float size, float scale )
{
    return clampf( 1.02f * std::sqrt( std::max( size * scale, 1.0f ) ), 2.2f, 20.0f ) / std::max( scale, 0.01f );
}

/** @brief What builds one part: the gatherer, its place and its look. */
struct PartB
{
    MeshB      &m_mb;
    const Line &m_p;
    const Xf   &m_xf;
    ModelMesh  &m_out;
    Color       m_col = WHITE;
    float       m_plate = 6.0f;     ///< the size of its plates (part units)
    float       m_crease = Crease;

    std::function<Color( int, int )> plain() const
    {
        Color c = m_col;
        return [c]( int, int ) { return c; };
    }

    /**
     * @brief A body turned on a lathe: rings of the given distances and radii about an axis.
     * @param[in] prof  distance along the axis (x) and radius (y), from the front (or the top) to the end
     * @param[in] seg   sides
     * @param[in] up    about y instead of z
     * @param[in] col   the colour by ring
     * @param[in] flat  the radii of a flattened body (1, 1: round)
     */
    void lathe( const std::vector<Vector2> &prof, int seg, bool up, const std::function<Color( int, int )> &col,
                Vector2 flat = { 1, 1 } )
    {
        Net   net( (int)prof.size(), seg + 1 );
        float run = 0.0f;
        net.m_loop = true;
        for ( int i = 0; i < net.m_rows; ++i )
        {
            if ( i > 0 ) run += Vector2Distance( prof[(size_t)i], prof[(size_t)i - 1] );
            for ( int s = 0; s <= seg; ++s )
            {
                // About y the first side starts at +x as ever; about z at the underside, so the seam is out of sight.
                float   a = 2 * Pi * ( s % seg ) / seg - ( up ? 0.0f : Pi * 0.5f ), r = prof[(size_t)i].y, h = prof[(size_t)i].x;
                Vector3 v = up ? Vector3{ std::cos( a ) * r * flat.x, h, std::sin( a ) * r * flat.y }
                               : Vector3{ std::cos( a ) * r * flat.x, std::sin( a ) * r * flat.y, h };
                float   around = up ? fold( a ) : 2 * Pi * s / seg - Pi;
                net.m_p[net.at( i, s )] = m_xf( v );
                net.m_uv[net.at( i, s )] = { around * std::max( r, 0.3f ) / m_plate, run / m_plate };
            }
        }
        float lo = 1e9f, hi = -1e9f;
        for ( const Vector2 &q : prof )
        {
            lo = std::min( lo, q.x );
            hi = std::max( hi, q.x );
        }
        // Behind a face: the axis beside it, drawn in from the ends.
        auto inside = [&]( int i, int ) {
            float at = ( prof[(size_t)i].x + prof[(size_t)i + 1].x ) * 0.5f, in = ( hi - lo ) * 0.25f;
            at = clampf( at, lo + in, hi - in );
            return m_xf( up ? Vector3{ 0, at, 0 } : Vector3{ 0, 0, at } );
        };
        m_mb.sheet( net, m_crease, 3u, col, inside );
    }

    void hull();
    void wing( bool fin );
    void turned();
    void round();
    void box();
    void ring();
    void crystal();
    void plate();
    void greeble();
    void slab( Vector3 mid, Vector3 half, float taper, Color col, bool floor );
};

void PartB::hull()
{
    const Line &p = m_p;
    float       len = p.num( "len", 40 ), wid = p.num( "wid", 14 ), hgt = p.num( "hgt", 8 );
    std::string shape = p.str( "shape", "dart" );
    float       round = p.num( "round", 2.0f );
    int         seg = p.has( "seg" ) ? std::clamp( p.integer( "seg", 8 ), 3, 24 ) : std::clamp( (int)( 14 + wid * 0.08f ) / 2 * 2, 14, 24 );
    float       belly = p.num( "belly", 0.55f );
    float       nose = p.num( "nose", 0.0f ), tail = p.num( "tail", 0.0f );
    const int   N = std::clamp( (int)( len * 0.45f ), 14, 30 );
    float       about = Pi * ( wid + hgt ) * 0.5f;
    Net         net( N + 1, seg + 1 );
    net.m_loop = true;
    for ( int i = 0; i <= N; ++i )
    {
        float u = i / (float)N;
        float w = hullWidth( shape, u ), h = hullHeight( shape, u );
        if ( nose > 0 && u < 0.3f ) w = std::max( w, nose * ( 1 - u / 0.3f ) + w * u / 0.3f );
        if ( tail > 0 && u > 0.7f ) w = std::max( w, tail );
        w = std::max( w, 0.02f );
        h = std::max( h * ( 0.4f + 0.6f * w ), 0.03f );
        float z = -len * 0.5f + len * u;
        for ( int s = 0; s <= seg; ++s )
        {
            // From the belly round: the seam and the odd plate lie out of sight, both flanks are alike.
            float   turn = ( s % seg + ( seg < 10 ? 0.5f : 0.0f ) ) / seg;
            Vector2 q = superellipse( 2 * Pi * turn - Pi * 0.5f, round );
            float   y = q.y > 0 ? q.y * hgt * 0.5f * h : q.y * hgt * 0.5f * h * belly;
            net.m_p[net.at( i, s )] = m_xf( { q.x * wid * 0.5f * w, y, z } );
            net.m_uv[net.at( i, s )] = { ( ( s + ( seg < 10 ? 0.5f : 0.0f ) ) / seg - 0.5f ) * about / m_plate, len * u / m_plate };
        }
    }
    auto inside = [&]( int i, int ) { return m_xf( { 0, 0, -len * 0.5f + len * ( i + 0.5f ) / N } ); };
    m_mb.sheet( net, m_crease, 3u, plain(), inside );
    // Caps.
    for ( int end = 0; end < 2; ++end )
    {
        int     row = end == 0 ? 0 : N;
        Vector3 mid = { 0, 0, 0 };
        for ( int s = 0; s < seg; ++s ) mid = Vector3Add( mid, Vector3Scale( net.m_p[net.at( row, s )], 1.0f / seg ) );
        Vector3 in = m_xf( { 0, 0, end == 0 ? -len * 0.3f : len * 0.3f } );
        for ( int s = 0; s < seg; ++s )
        {
            Corner c[3];
            c[0].m_p = net.m_p[net.at( row, s )];
            c[1].m_p = net.m_p[net.at( row, s + 1 )];
            c[2].m_p = mid;
            m_mb.face( c, 3, 1u, m_col, in );
        }
    }
}

void PartB::wing( bool fin )
{
    const Line &p = m_p;
    float       span = p.num( fin ? "h" : "span", fin ? 10 : 24 ), root = p.num( "root", 16 ), tip = p.num( "tip", 6 );
    float       sweep = p.num( "sweep", root * 0.5f ), thick = p.num( "thick", fin ? 1.2f : 1.6f );
    float       dihedral = p.num( "dihedral", 0.0f );
    Color       stripe = p.color( "stripe", m_col );
    stripe.a = m_col.a;
    // Across the span (rows) and along the chord (columns): a rounded nose, the thickest third, a flap behind a gap.
    const std::vector<float> ts = { 0.0f, 0.07f, 0.16f, 0.32f, 0.52f, 0.72f, 0.93f, 1.0f };
    const std::vector<float> cs = { 0.0f, 0.045f, 0.2f, 0.45f, 0.7f, 1.0f }, hs = { 0.1f, 0.72f, 1.0f, 0.95f, 0.7f, 0.12f };
    const bool               flap = !fin && m_mb.m_surf != SurfE::GROWN && root > 5.0f;
    float                    mean = ( root + tip ) * 0.5f;
    // The shader sees a fuller profile than the thin blade that is drawn, or a wing would be one flat tone.
    const float full = fin ? 1.0f : clampf( mean * 0.16f / std::max( thick, 0.1f ), 1.0f, 4.0f );
    Vector3     in = m_xf( fin ? Vector3{ 0, span * 0.5f, sweep * 0.5f } : Vector3{ span * 0.5f, dihedral * 0.5f, sweep * 0.5f } );
    for ( int side = 0; side < 2; ++side )
    {
        Net net( (int)ts.size(), (int)cs.size() );
        net.m_form.resize( net.m_p.size() );
        for ( int i = 0; i < net.m_rows; ++i )
            for ( int j = 0; j < net.m_cols; ++j )
            {
                float t = ts[(size_t)i], c = cs[(size_t)j];
                float z = -root * 0.5f + sweep * t + lerpf( root, tip, t ) * c;
                float half = lerpf( thick, thick * ( fin ? 1.0f : 0.5f ), t ) * 0.5f * hs[(size_t)j] * ( side == 0 ? 1.0f : -1.0f );
                float edge = t > 0.95f ? 0.6f : 1.0f;   // the tip falls away
                auto  at = [&]( float k ) {
                    return m_xf( fin ? Vector3{ half * k, span * t, z } : Vector3{ span * t, dihedral * t + half * k * edge, z } );
                };
                net.m_p[net.at( i, j )] = at( 1.0f );
                net.m_form[net.at( i, j )] = at( full );
                net.m_uv[net.at( i, j )] = { span * t / m_plate + 0.4f, mean * c / m_plate };
            }
        auto col = [&]( int i, int j ) {
            Color c = ts[(size_t)i] >= 0.7f && p.has( "stripe" ) && !fin ? stripe : m_col;
            return flap && j == net.m_cols - 2 && i >= 1 && i < net.m_rows - 2 ? scaleColor( c, 0.84f ) : c;
        };
        auto cut = [&]( int i, int j, bool row ) {
            if ( !flap ) return false;
            // The flap: a gap before it and at both its ends.
            if ( !row ) return j == net.m_cols - 2 && i >= 1 && i < net.m_rows - 2;
            return j == net.m_cols - 2 && ( i == 1 || i == net.m_rows - 2 );
        };
        m_mb.sheet( net, m_crease, 15u & ~1u, col, [&]( int, int ) { return in; }, cut );
        if ( side == 1 ) continue;
        // The outer edge between both faces.
        for ( int j = 0; j + 1 < net.m_cols; ++j )
        {
            Corner c[4];
            for ( int k = 0; k < 4; ++k )
            {
                int   jj = k == 1 || k == 2 ? j + 1 : j;
                float cc = cs[(size_t)jj], z = -root * 0.5f + sweep + tip * cc;
                float half = thick * ( fin ? 0.5f : 0.15f ) * hs[(size_t)jj] * ( k < 2 ? 1.0f : -1.0f );
                c[k].m_p = m_xf( fin ? Vector3{ half, span, z } : Vector3{ span, dihedral + half, z } );
            }
            m_mb.face( c, 4, 5u, stripe, in );
        }
    }
}

void PartB::turned()
{
    // Cylinders and cones along z (disc: about y).
    const Line        &p = m_p;
    const std::string &k = p.m_key;
    bool               disc = k == "disc", cone = k == "cone" || k == "spike", gun = k == "gun";
    float              r = p.num( "r", gun ? 1.4f : k == "spike" ? 2.0f : 4.0f );
    float              r2 = cone ? p.num( "r2", 0.0f ) : p.num( "r2", r );
    float              l = p.num( disc ? "h" : "len", gun ? 12.0f : disc ? 3.0f : 14.0f );
    int                seg = sides( p, disc ? 18 : 12, r );
    // Engines and guns: the front (z0) is -l/2; a cone points forwards (its tip at -l/2).
    float z0 = -l * 0.5f, z1 = l * 0.5f;
    if ( disc )
    {
        // A top with a bevelled rim, split into rings for the shading; the bottom stays open to nobody's eye.
        float bev = std::min( { r2 * 0.14f, l * 0.35f, 2.0f } );
        lathe( { { z1, 0.0f }, { z1, r2 * 0.45f }, { z1, r2 - bev }, { z1 - bev, r2 }, { z0, r }, { z0, 0.0f } }, seg, true, plain() );
        return;
    }
    if ( cone )
    {
        std::vector<Vector2> prof;
        if ( r2 > 0.01f ) prof.push_back( { z0, 0.0f } );
        prof.push_back( { z0, r2 } );
        for ( float u : { 0.35f, 0.7f, 1.0f } )
            // Horns swell a little, cones stay straight.
            prof.push_back( { lerpf( z0, z1, u ), lerpf( r2, r, u ) * ( m_mb.m_surf == SurfE::GROWN && u < 0.9f ? 1.12f : 1.0f ) } );
        prof.push_back( { z1, 0.0f } );
        lathe( prof, seg, false, plain() );
        return;
    }
    if ( gun )
    {
        // Muzzle brake, a slimmer barrel, the thicker breech.
        Color dark = scaleColor( m_col, 0.62f );
        lathe( { { z0, 0.0f }, { z0, r * 0.95f }, { z0 + l * 0.03f, r * 1.2f }, { z0 + l * 0.13f, r * 1.2f }, { z0 + l * 0.15f, r * 0.82f },
                 { z0 + l * 0.52f, r * 0.82f }, { z0 + l * 0.55f, r * 1.12f }, { z1 - l * 0.04f, r * 1.12f }, { z1, r * 0.9f }, { z1, 0.0f } },
               seg, false, [&]( int i, int ) { return i < 4 ? dark : m_col; } );
        return;
    }
    // Engine: an intake lip, the nacelle, a glowing slit before the nozzle ring, the hot throat.
    Color glow = p.color( "glow", { 255, 150, 60, 255 } );
    glow.a = 255;
    Vector3 nozzle = m_xf( { 0, 0, z1 + 0.3f } );
    m_out.m_engines.push_back( nozzle );
    m_out.m_engineColors.push_back( glow );
    auto rad = [&]( float u ) { return lerpf( r, r2, u ); };
    lathe( { { z0, 0.0f }, { z0, rad( 0 ) * 0.62f }, { z0 + l * 0.05f, rad( 0 ) * 0.9f }, { z0 + l * 0.16f, rad( 0.16f ) },
             { z0 + l * 0.45f, rad( 0.45f ) }, { z1 - l * 0.32f, rad( 0.68f ) }, { z1 - l * 0.3f, rad( 0.7f ) * 0.86f } },
           seg, false, plain() );
    Color slit = mixColor( glow, m_col, 0.35f );
    slit.a = 110;
    lathe( { { z1 - l * 0.3f, rad( 0.7f ) * 0.86f }, { z1 - l * 0.22f, rad( 0.78f ) * 0.86f } }, seg, false,
           [&]( int, int ) { return slit; } );
    Color burnt = scaleColor( m_col, 0.6f );
    lathe( { { z1 - l * 0.22f, rad( 0.78f ) * 0.86f }, { z1 - l * 0.2f, rad( 0.8f ) }, { z1, r2 * 0.94f }, { z1, r2 * 0.8f } }, seg, false,
           [&]( int, int ) { return burnt; } );
    SurfE was = m_mb.m_surf;
    m_mb.m_surf = SurfE::LAMP;
    for ( int s = 0; s < seg; ++s )
    {
        float  a0 = 2 * Pi * s / seg, a1 = 2 * Pi * ( s + 1 ) / seg, e = r2 * 0.8f;
        Corner c[3];
        c[0].m_p = m_xf( { 0, 0, z1 + 0.05f } );
        c[1].m_p = m_xf( { std::cos( a0 ) * e, std::sin( a0 ) * e, z1 + 0.2f } );
        c[2].m_p = m_xf( { std::cos( a1 ) * e, std::sin( a1 ) * e, z1 + 0.2f } );
        m_mb.face( c, 3, 0u, glow, m_xf( { 0, 0, z0 } ) );
    }
    m_mb.m_surf = was;
}

void PartB::round()
{
    const Line        &p = m_p;
    const std::string &k = p.m_key;
    bool               half = k == "dome";
    float              r = p.num( "r", k == "light" ? 1.6f : 6.0f );
    float              rx = p.num( "rx", r ), ry = p.num( "ry", half ? r * 0.7f : r ), rz = p.num( "rz", r );
    float              big = std::max( rx, rz );
    int                seg = k == "light" ? std::clamp( p.integer( "seg", big > 3 ? 12 : 8 ), 4, 24 ) : sides( p, big < 2.5f ? 10 : 14, big );
    int                rings = half ? seg / 4 + 2 : seg / 2;
    bool               stone = m_mb.m_surf == SurfE::ROCK && !half;
    if ( stone )
    {
        seg = std::clamp( seg, 12, 18 );
        rings = seg / 2 + 1;
    }
    Net net( rings + 1, seg + 1 );
    net.m_loop = true;
    for ( int i = 0; i <= rings; ++i )
        for ( int j = 0; j <= seg; ++j )
        {
            float th = half ? ( Pi * 0.5f ) * i / rings : Pi * i / rings;   // from the top
            float ph = 2 * Pi * ( j % seg ) / seg;
            float in = 1.0f;
            // Stone is no ball: hollows and shoulders, never beyond its size.
            if ( stone ) in = 1.0f - 0.26f * hash2( i == 0 || i == rings ? 0 : j % seg + 1, i + (int)( m_mb.m_seed * 1000.0f ) );
            // Its poles lie at the sides, or all its facets would meet in a star under the camera.
            Vector3 q = stone ? Vector3{ std::cos( th ), std::sin( th ) * std::cos( ph ), std::sin( th ) * std::sin( ph ) }
                              : Vector3{ std::sin( th ) * std::cos( ph ), std::cos( th ), std::sin( th ) * std::sin( ph ) };
            net.m_p[net.at( i, j )] = m_xf( { q.x * rx * in, q.y * ry * in, q.z * rz * in } );
            net.m_uv[net.at( i, j )] = { fold( ph ) * std::max( std::sin( th ), 0.15f ) * big / m_plate, th * big / m_plate };
            // A canopy's bars run across it, not round its top.
            if ( m_mb.m_surf == SurfE::GLASS ) net.m_uv[net.at( i, j )] = { std::sin( th ) * std::cos( ph ), std::sin( th ) * std::sin( ph ) };
        }
    Vector3 center = m_xf( { 0, 0, 0 } );
    m_mb.sheet( net, stone ? Facets : m_crease, half ? 2u : 0u, plain(), [&]( int, int ) { return center; } );
    // A canopy sits in a dark frame.
    if ( half && m_mb.m_surf == SurfE::GLASS && big < 30.0f )
    {
        float rim = std::min( 0.55f + big * 0.05f, 1.6f );
        Color dark = { 34, 38, 46, 0 };
        m_mb.m_surf = SurfE::DARK;
        lathe( { { ry * 0.22f, 0.97f }, { ry * 0.22f, 1.0f + rim * 0.4f / big }, { ry * 0.1f, 1.0f + rim / big }, { -ry * 0.1f, 1.0f + rim / big } }, seg, true,
               [&]( int, int ) { return dark; }, { rx, rz } );
        m_mb.m_surf = SurfE::GLASS;
    }
}

void PartB::slab( Vector3 mid, Vector3 half, float taper, Color col, bool floor )
{
    float w = half.x, h = half.y, d = half.z, tw = w * ( 1 - taper ), td = d * ( 1 - taper );
    auto  at = [&]( float x, float y, float z ) { return m_xf( Vector3Add( mid, { x, y, z } ) ); };
    Vector3 center = m_xf( mid );
    // The top in a few fields, so what stands on it can darken it.
    int nx = std::clamp( (int)( tw * m_mb.m_scale / 7.0f ) + 1, 1, 6 ), nz = std::clamp( (int)( td * m_mb.m_scale / 7.0f ) + 1, 1, 6 );
    Net top( nz + 1, nx + 1 );
    for ( int i = 0; i <= nz; ++i )
        for ( int j = 0; j <= nx; ++j )
        {
            float x = lerpf( -tw, tw, j / (float)nx ), z = lerpf( -td, td, i / (float)nz );
            top.m_p[top.at( i, j )] = at( x, h, z );
            top.m_uv[top.at( i, j )] = { x / m_plate, z / m_plate + 0.37f };
        }
    m_mb.sheet( top, m_crease, 15u, [&]( int, int ) { return col; }, [&]( int, int ) { return center; } );
    Vector3 v[8] = { at( -w, -h, -d ), at( w, -h, -d ), at( w, -h, d ), at( -w, -h, d ), at( -tw, h, -td ), at( tw, h, -td ), at( tw, h, td ), at( -tw, h, td ) };
    static const int f[5][4] = { { 4, 5, 1, 0 }, { 5, 6, 2, 1 }, { 6, 7, 3, 2 }, { 7, 4, 0, 3 }, { 0, 1, 2, 3 } };
    for ( int s = 0; s < ( floor ? 5 : 4 ); ++s )
    {
        Corner c[4];
        float  run = s == 1 || s == 3 ? d : w;
        for ( int k = 0; k < 4; ++k )
        {
            c[k].m_p = v[f[s][k]];
            c[k].m_uv = { ( k == 1 || k == 2 ? run : -run ) / m_plate, ( k < 2 ? 0.0f : 2 * h ) / m_plate + 0.2f };
        }
        m_mb.face( c, 4, 15u, col, center );
    }
}

void PartB::box()
{
    // The top may be smaller than the bottom (taper).
    slab( { 0, 0, 0 }, { m_p.num( "w", 8 ) * 0.5f, m_p.num( "h", 4 ) * 0.5f, m_p.num( "d", 8 ) * 0.5f }, clampf( m_p.num( "taper", 0.0f ), 0.0f, 0.95f ),
          m_col, true );
}

void PartB::ring()
{
    float R = m_p.num( "r", 14 ), t = m_p.num( "thick", 2.5f );
    int   seg = m_p.has( "seg" ) && m_p.integer( "seg", 20 ) < 10 ? std::clamp( m_p.integer( "seg", 20 ), 6, 9 )
                                                                   : std::clamp( (int)( 20 + R * 0.4f ), 20, 48 );
    int   side = t < 0.8f ? 6 : 8;
    Net   net( seg + 1, side + 1 );
    net.m_loop = net.m_loopRows = true;
    for ( int i = 0; i <= seg; ++i )
        for ( int j = 0; j <= side; ++j )
        {
            float a = 2 * Pi * ( i % seg ) / seg, b = 2 * Pi * ( j % side ) / side;
            float rr = R + std::cos( b ) * t;
            net.m_p[net.at( i, j )] = m_xf( { std::cos( a ) * rr, std::sin( b ) * t, std::sin( a ) * rr } );
            net.m_uv[net.at( i, j )] = { ( (float)j / side * 2 - 0.5f ) * Pi * t / m_plate, fold( a ) * R / m_plate };
        }
    auto inside = [&]( int i, int ) {
        float a = 2 * Pi * ( i + 0.5f ) / seg;
        return m_xf( { std::cos( a ) * R, 0, std::sin( a ) * R } );
    };
    m_mb.sheet( net, m_crease, 0u, plain(), inside );
}

void PartB::crystal()
{
    float   r = m_p.num( "r", 5 ), l = m_p.num( "len", 16 );
    int     seg = std::clamp( m_p.integer( "seg", 4 ), 3, 8 );
    Vector3 center = m_xf( { 0, 0, 0 } ), top = m_xf( { 0, 0, -l * 0.5f } ), bot = m_xf( { 0, 0, l * 0.5f } );
    for ( int s = 0; s < seg; ++s )
    {
        float   a0 = 2 * Pi * s / seg, a1 = 2 * Pi * ( s + 1 ) / seg;
        Vector3 p0 = m_xf( { std::cos( a0 ) * r, std::sin( a0 ) * r, -l * 0.1f } );
        Vector3 p1 = m_xf( { std::cos( a1 ) * r, std::sin( a1 ) * r, -l * 0.1f } );
        for ( int end = 0; end < 2; ++end )
        {
            Corner c[3];
            c[0].m_p = end == 0 ? top : bot;
            c[1].m_p = p0;
            c[2].m_p = p1;
            // Across a facet and from the tip (0) to the waist (1): the light inside follows it.
            c[0].m_uv = { s + 0.5f, 0.0f };
            c[1].m_uv = { (float)s, 1.0f };
            c[2].m_uv = { s + 1.0f, 1.0f };
            m_mb.face( c, 3, 7u, m_col, center );
        }
    }
}

void PartB::plate()
{
    // A flat outline "x,z;x,z;..." raised by its thickness (a fan from its middle: keep it star-shaped).
    std::vector<Vector2> pts;
    std::string          s = m_p.str( "pts" );
    size_t               a = 0;
    while ( a < s.size() )
    {
        size_t      b = s.find( ';', a );
        std::string one = s.substr( a, b == std::string::npos ? std::string::npos : b - a );
        float       x = 0, z = 0;
        if ( sscanf( one.c_str(), "%f,%f", &x, &z ) == 2 ) pts.push_back( { x, z } );
        if ( b == std::string::npos ) break;
        a = b + 1;
    }
    if ( pts.size() < 3 ) return;
    float   t = m_p.num( "thick", 2.0f ) * 0.5f;
    Vector2 mid = { 0, 0 };
    for ( const Vector2 &q : pts ) mid = add( mid, q );
    mid = mul( mid, 1.0f / pts.size() );
    Vector3 in = m_xf( { mid.x, 0, mid.y } );
    float   reach = 0.0f;
    for ( const Vector2 &q : pts ) reach = std::max( reach, len( sub( q, mid ) ) );
    m_plate = plateSize( reach * 2.0f, m_mb.m_scale );
    // The top steps down to its outline over a bevel, so the shape catches the light.
    float bev = clampf( std::min( t * 1.2f, reach * 0.12f ), 0.0f, 2.5f );
    for ( size_t i = 0; i < pts.size(); ++i )
    {
        Vector2 q0 = pts[i], q1 = pts[( i + 1 ) % pts.size()];
        Vector2 i0 = Vector2Lerp( q0, mid, bev / std::max( len( sub( q0, mid ) ), bev * 2 + 0.01f ) );
        Vector2 i1 = Vector2Lerp( q1, mid, bev / std::max( len( sub( q1, mid ) ), bev * 2 + 0.01f ) );
        auto    corner = [&]( Vector2 q, float y ) {
            Corner c;
            c.m_p = m_xf( { q.x, y, q.y } );
            c.m_uv = { q.x / m_plate, q.y / m_plate };
            return c;
        };
        Corner top[3] = { corner( i0, t ), corner( i1, t ), corner( mid, t ) };
        Corner slope[4] = { corner( i0, t ), corner( i1, t ), corner( q1, t * 0.2f ), corner( q0, t * 0.2f ) };
        Corner wall[4] = { corner( q0, t * 0.2f ), corner( q1, t * 0.2f ), corner( q1, -t ), corner( q0, -t ) };
        Corner under[3] = { corner( q0, -t ), corner( q1, -t ), corner( mid, -t ) };
        m_mb.face( top, 3, 1u, m_col, in );
        m_mb.face( slope, 4, 1u, m_col, in );
        m_mb.face( wall, 4, 1u, m_col, in );
        m_mb.face( under, 3, 0u, m_col, in );
    }
}

void PartB::greeble()
{
    int   n = std::clamp( m_p.integer( "n", 8 ), 1, 200 );
    float w = m_p.num( "w", 16 ), d = m_p.num( "d", 24 ), sz = m_p.num( "size", 2.5f );
    Rng   r;
    r.seed( (uint32_t)m_p.integer( "seed", 7 ) );
    const size_t under = m_mb.m_pos.empty() ? (size_t)-1 : 0;   // the first part of a model stands on nothing
    for ( int i = 0; i < n; ++i )
    {
        float   bw = sz * r.range( 0.5f, 1.4f ), bh = sz * r.range( 0.3f, 1.0f ), bd = sz * r.range( 0.5f, 1.8f );
        Vector3 at = { r.range( -w * 0.5f, w * 0.5f ), bh * 0.5f, r.range( -d * 0.5f, d * 0.5f ) };
        Color   c = scaleColor( m_col, r.range( 0.75f, 1.15f ) );
        c.a = m_col.a;
        // It sits on what was built before it: never beside the hull, never above its flank.
        Vector3 on = m_xf( { at.x, 0, at.z } );
        float   top = 0;
        if ( m_mb.topAt( on.x * m_mb.m_scale, on.z * m_mb.m_scale, top ) )
            at.y += std::min( 0.0f, top / m_mb.m_scale - on.y );
        else if ( m_mb.m_pos.size() > under )
            continue;
        slab( at, { bw * 0.5f, bh * 0.5f, bd * 0.5f }, 0.12f, c, false );
    }
}

/** @brief Builds one part into a gatherer. */
void buildPart( MeshB &mb, const Line &p, const Xf &xf, ModelMesh &out, const std::string &skin )
{
    const std::string &k = p.m_key;
    Color              col = p.color( "color", k == "light" ? Color{ 255, 220, 140, 255 } : Color{ 150, 160, 172, 255 } );
    float              emit = k == "light" ? 1.0f : clampf( p.num( "emit", 0.0f ), 0.0f, 1.0f );
    col.a = (unsigned char)( emit * 255 );
    if ( k == "dome" && p.num( "glass", 0 ) > 0 ) col.a = (unsigned char)std::max<int>( col.a, 70 );
    mb.m_surf = surfaceOf( p, skin, col, emit );
    mb.m_kick = std::clamp( p.integer( "kick", 0 ), 0, 2 );
    // The shader gives every plate its own tone; only stone and crystal keep the old noise from facet to facet.
    float noise = p.num( "noise", 0.06f );
    bool  facets = mb.m_surf == SurfE::CRYSTAL || mb.m_surf == SurfE::ROCK;
    mb.m_noise = facets || noise >= 0.1f ? noise : 0.0f;
    PartB b = { mb, p, xf, out };
    b.m_col = col;
    // A boss has more plates than a fighter, not only larger ones.
    float size = k == "hull"                                         ? p.num( "len", 40 )
                 : k == "wing"                                       ? std::max( p.num( "span", 24 ), p.num( "root", 16 ) )
                 : k == "fin"                                        ? p.num( "root", 16 )
                 : k == "engine" || k == "gun" || k == "cone" || k == "spike" ? p.num( "len", 14 )
                 : k == "box"                                        ? std::max( p.num( "w", 8 ), p.num( "d", 8 ) )
                 : k == "ring"                                       ? p.num( "r", 14 ) * 1.6f
                 : k == "greeble"                                    ? p.num( "size", 2.5f )
                                                                     : p.num( "r", std::max( p.num( "rx", 6 ), p.num( "rz", 6 ) ) ) * 2.0f;
    b.m_plate = plateSize( size, mb.m_scale );
    if ( k == "hull" ) b.hull();
    else if ( k == "wing" || k == "fin" ) b.wing( k == "fin" );
    else if ( k == "engine" || k == "gun" || k == "disc" || k == "cone" || k == "spike" ) b.turned();
    else if ( k == "dome" || k == "sphere" || k == "ball" || k == "light" ) b.round();
    else if ( k == "box" ) b.box();
    else if ( k == "ring" ) b.ring();
    else if ( k == "crystal" ) b.crystal();
    else if ( k == "plate" ) b.plate();
    else if ( k == "greeble" ) b.greeble();
}

/** @brief The upper side of a model as a grid of heights: for the shade in its corners and the places it burns at. */
struct Relief
{
    static constexpr int N = 56;
    float                m_x = 0, m_z = 0, m_cell = 1;
    std::vector<float>   m_h = std::vector<float>( (size_t)N * N, -Far );

    explicit Relief( float reach ) : m_x( -reach ), m_z( -reach ), m_cell( 2.0f * reach / N ) {}

    float at( float x, float z ) const
    {
        int i = (int)std::floor( ( x - m_x ) / m_cell ), j = (int)std::floor( ( z - m_z ) / m_cell );
        return i < 0 || j < 0 || i >= N || j >= N ? -Far : m_h[(size_t)j * N + i];
    }

    void add( const std::vector<float> &pos )
    {
        for ( size_t t = 0; t + 8 < pos.size(); t += 9 )
        {
            const float *a = &pos[t], *b = a + 3, *c = a + 6;
            float        area = ( b[0] - a[0] ) * ( c[2] - a[2] ) - ( c[0] - a[0] ) * ( b[2] - a[2] );
            int          i0 = (int)( ( std::min( { a[0], b[0], c[0] } ) - m_x ) / m_cell ), i1 = (int)( ( std::max( { a[0], b[0], c[0] } ) - m_x ) / m_cell );
            int          j0 = (int)( ( std::min( { a[2], b[2], c[2] } ) - m_z ) / m_cell ), j1 = (int)( ( std::max( { a[2], b[2], c[2] } ) - m_z ) / m_cell );
            if ( std::fabs( area ) < 1e-6f ) continue;
            for ( int j = std::max( j0, 0 ); j <= std::min( j1, N - 1 ); ++j )
                for ( int i = std::max( i0, 0 ); i <= std::min( i1, N - 1 ); ++i )
                {
                    float x = m_x + ( i + 0.5f ) * m_cell, z = m_z + ( j + 0.5f ) * m_cell;
                    float u = ( ( x - a[0] ) * ( c[2] - a[2] ) - ( c[0] - a[0] ) * ( z - a[2] ) ) / area;
                    float v = ( ( b[0] - a[0] ) * ( z - a[2] ) - ( x - a[0] ) * ( b[2] - a[2] ) ) / area;
                    if ( u < 0 || v < 0 || u + v > 1 ) continue;
                    float &h = m_h[(size_t)j * N + i];
                    h = std::max( h, a[1] + u * ( b[1] - a[1] ) + v * ( c[1] - a[1] ) );
                }
        }
    }
};

/**
 * @brief Darkens what lies beside something higher (roots of wings, the foot of a tower) and lays the engines' heat on
 *        what is near a nozzle.
 */
void weather( MeshB &mb, const Relief &relief, const ModelMesh &out, float reach )
{
    static const Vector2 dirs[8] = { { 1, 0 }, { 0.7f, 0.7f }, { 0, 1 }, { -0.7f, 0.7f }, { -1, 0 }, { -0.7f, -0.7f }, { 0, -1 }, { 0.7f, -0.7f } };
    const float          far1 = std::max( relief.m_cell * 1.5f, reach * 0.05f ), far2 = far1 * 2.4f;
    for ( size_t v = 0; v * 3 + 2 < mb.m_pos.size(); ++v )
    {
        float x = mb.m_pos[v * 3], y = mb.m_pos[v * 3 + 1], z = mb.m_pos[v * 3 + 2];
        if ( mb.m_col[v * 4 + 3] < 80 && mb.m_nrm[v * 3 + 1] > -0.2f )
        {
            float occ = 0.0f;
            for ( const Vector2 &d : dirs )
            {
                occ += clampf( ( relief.at( x + d.x * far1, z + d.y * far1 ) - y ) / ( far1 * 1.3f ), 0.0f, 1.0f );
                occ += clampf( ( relief.at( x + d.x * far2, z + d.y * far2 ) - y ) / ( far2 * 1.3f ), 0.0f, 1.0f ) * 0.6f;
            }
            float k = 1.0f - 0.62f * std::min( 1.0f, occ / 6.4f );
            for ( int c = 0; c < 3; ++c ) mb.m_col[v * 4 + c] = (unsigned char)( mb.m_col[v * 4 + c] * k );
        }
        float heat = 0.0f;
        for ( const Vector3 &e : out.m_engines )
        {
            float dx = std::fabs( x - e.x ) / ( reach * 0.09f + 1.5f ), dz = ( e.z - z ) / ( reach * 0.28f + 4.0f );
            if ( dx > 2.2f || dz > 1.7f ) continue;
            heat = std::max( heat, std::exp( -dx * dx ) * ( dz < 0 ? 1.0f : std::exp( -dz * dz * 2.0f ) ) );
        }
        mb.m_uv2[v * 2 + 1] += std::min( heat, 1.0f ) * 0.95f;
    }
}

/** @brief The stand-in for a missing model: a magenta dart. */
ModelDef standIn()
{
    ModelDef d;
    d.m_name = "?";
    Line h;
    h.m_key = "hull";
    h.m_kv = { { "len", "30" }, { "wid", "16" }, { "hgt", "8" }, { "color", "#e040c0" } };
    d.m_parts.push_back( h );
    return d;
}

}   // namespace

ModelMesh Forge::build( const ModelDef &def, bool upload )
{
    ModelMesh out;
    MeshB     base, head, spin;
    uint32_t  h = 2166136261u;
    for ( char c : def.m_name ) h = ( h ^ (unsigned char)c ) * 16777619u;
    base.m_rng.seed( h );
    head.m_rng.seed( h + 1 );
    spin.m_rng.seed( h + 2 );
    Rng seeds;
    seeds.seed( h + 3 );
    float reach = 1.0f;
    for ( const Line &p : def.m_parts )
    {
        std::string group = p.str( "group", "base" );
        MeshB      &mb = group == "head" ? head : group == "spin" ? spin : base;
        if ( group == "head" && p.has( "pivot" ) )
        {
            float px = 0, pz = 0;
            sscanf( p.str( "pivot" ).c_str(), "%f,%f", &px, &pz );
            out.m_pivot = { px * def.m_scale, 0, pz * def.m_scale };
        }
        if ( group == "spin" ) out.m_spinSpeed = p.num( "spin", out.m_spinSpeed );
        bool mirror = p.integer( "mirror", ( p.m_key == "wing" ) || ( ( p.m_key == "engine" || p.m_key == "gun" ) && p.num( "x" ) != 0 ) ? 1 : 0 ) != 0;
        mb.m_seed = seeds.unit();
        mb.m_scale = def.m_scale;
        for ( int m = 0; m < ( mirror ? 2 : 1 ); ++m )
        {
            Xf xf;
            xf.m_at = { p.num( "x" ), p.num( "y" ), p.num( "z" ) };
            xf.m_yaw = p.num( "rot", 0.0f );
            xf.m_pitch = p.num( "pitch", 0.0f );
            xf.m_roll = p.num( "roll", 0.0f );
            xf.m_flip = m == 1;
            size_t before = mb.m_pos.size();
            buildPart( mb, p, xf, out, def.m_skin );
            for ( size_t i = before; i < mb.m_pos.size(); ++i ) mb.m_pos[i] *= def.m_scale;
        }
    }
    for ( Vector3 &e : out.m_engines ) e = Vector3Scale( e, def.m_scale );
    for ( MeshB *mb : { &base, &head, &spin } )
        for ( size_t i = 0; i + 2 < mb->m_pos.size(); i += 3 )
            reach = std::max( reach, std::sqrt( mb->m_pos[i] * mb->m_pos[i] + mb->m_pos[i + 2] * mb->m_pos[i + 2] ) );
    out.m_radius = reach;
    Relief relief( reach );
    for ( MeshB *mb : { &base, &head } ) relief.add( mb->m_pos );
    for ( MeshB *mb : { &base, &head, &spin } ) weather( *mb, relief, out, reach );
    // Where it burns when it is hurt: places on its upper side, well apart.
    Rng spots;
    spots.seed( h + 4 );
    for ( int tries = 0; tries < 160 && out.m_spots.size() < 10; ++tries )
    {
        Vector3 s = { spots.range( -0.8f, 0.8f ) * reach, 0, spots.range( -0.8f, 0.8f ) * reach };
        s.y = relief.at( s.x, s.z );
        bool ok = s.y > -Far * 0.5f;
        for ( const Vector3 &o : out.m_spots ) ok = ok && std::hypot( o.x - s.x, o.z - s.z ) > reach * 0.3f;
        if ( ok ) out.m_spots.push_back( s );
    }
    if ( out.m_spots.empty() ) out.m_spots.push_back( { 0, 0, 0 } );
    out.m_hasBase = !base.m_pos.empty();
    out.m_hasHead = !head.m_pos.empty();
    out.m_hasSpin = !spin.m_pos.empty();
    if ( out.m_hasBase ) out.m_base = base.mesh( upload );
    if ( out.m_hasHead ) out.m_head = head.mesh( upload );
    if ( out.m_hasSpin ) out.m_spin = spin.mesh( upload );
    return out;
}

bool Forge::topAt( const ModelMesh &m, float x, float z, float &y )
{
    return m.m_hasBase && topAt( m.m_base.vertices, m.m_base.triangleCount, x, z, y );
}

bool Forge::topAt( const float *corners, int triangles, float x, float z, float &y )
{
    bool found = false;
    for ( int t = 0; t < triangles; ++t )
    {
        const float *a = corners + t * 9, *b = a + 3, *c = a + 6;
        float        area = ( b[0] - a[0] ) * ( c[2] - a[2] ) - ( c[0] - a[0] ) * ( b[2] - a[2] );
        if ( std::fabs( area ) < 1e-6f ) continue;
        float u = ( ( x - a[0] ) * ( c[2] - a[2] ) - ( c[0] - a[0] ) * ( z - a[2] ) ) / area;
        float v = ( ( b[0] - a[0] ) * ( z - a[2] ) - ( x - a[0] ) * ( b[2] - a[2] ) ) / area;
        if ( u < 0 || v < 0 || u + v > 1 ) continue;
        float h = a[1] + u * ( b[1] - a[1] ) + v * ( c[1] - a[1] );
        y = found ? std::max( y, h ) : h;
        found = true;
    }
    return found;
}

void Forge::let( ModelMesh &m )
{
    if ( m.m_hasBase ) UnloadMesh( m.m_base );
    if ( m.m_hasHead ) UnloadMesh( m.m_head );
    if ( m.m_hasSpin ) UnloadMesh( m.m_spin );
    m = {};
}

void Forge::clear()
{
    for ( auto &[n, m] : m_cache ) let( m );
    for ( auto &[n, k] : m_kept ) let( k.m_mesh );
    m_cache.clear();
    m_kept.clear();
}

const ModelMesh &Forge::get( const Catalog &cat, const std::string &name )
{
    auto it = m_cache.find( name );
    if ( it != m_cache.end() ) return it->second;
    const ModelDef *d = cat.model( name );
    ModelMesh       m = d ? build( *d ) : build( standIn() );
    return m_cache[name] = m;
}

const ModelMesh *Forge::kept( const std::string &key )
{
    auto it = m_kept.find( key );
    if ( it == m_kept.end() ) return nullptr;
    it->second.m_used = ++m_clock;
    return &it->second.m_mesh;
}

const ModelMesh &Forge::keep( const std::string &key, const ModelDef &def )
{
    // The workshop's test range shows gun after gun: only the last ones asked for stay.
    if ( m_kept.size() >= 24 )
    {
        auto old = std::min_element( m_kept.begin(), m_kept.end(),
                                     []( const auto &a, const auto &b ) { return a.second.m_used < b.second.m_used; } );
        let( old->second.m_mesh );
        m_kept.erase( old );
    }
    Kept &k = m_kept[key];
    k.m_mesh = build( def );
    k.m_used = ++m_clock;
    return k.m_mesh;
}

}   // namespace zenith
