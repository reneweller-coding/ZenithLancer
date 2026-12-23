/**
 * @file TerrainSite.cpp
 * @brief The place of a mission's landmark on the ground (Terrain's part): finds a stretch that suits it, and levels
 *        the ground there: no hill stands in it, no wood or house of the ground grows on it. The World looks for it
 *        at the start (Settle.cpp), the Renderer hands it to the ground it draws.
 * @author Rene Weller
 */
#include "Terrain.h"

#include <algorithm>
#include <cmath>

namespace zenith
{

GroundSite Terrain::findSite( float g, float r, bool afloat ) const
{
    // Everywhere the field can show it, a little before and after the wanted place: water below a ship, dry and
    // rather level land under all else.
    GroundSite best;
    float      half = FieldW * 0.5f / GroundFactor - r - 26.0f, wl = m_water > -1e8f ? m_water * m_relief : -1e9f;
    float      bestScore = -1e9f;
    // The hexagon's corners as numbers, not as sines: the place must come out the same with every compiler.
    static const float ring[6][2] = { { 1.0f, 0.0f }, { 0.5f, 0.8660254f }, { -0.5f, 0.8660254f }, { -1.0f, 0.0f }, { -0.5f, -0.8660254f }, { 0.5f, -0.8660254f } };
    for ( int j = -4; j <= 4; ++j )
        for ( int i = -4; i <= 4; ++i )
        {
            float x = FieldW * 0.5f + half * 0.25f * (float)i, cg = g + 90.0f * (float)j;
            float sum = 0.0f, lo = 1e9f, hi = -1e9f;
            int   wet = 0, n = 0;
            for ( int k = 0; k < 13; ++k )
            {
                const float *a = ring[k % 6];
                float        d = k == 0 ? 0.0f : k < 7 ? r * 0.5f : r;
                float        h = wildHeight( x + a[0] * d, cg + a[1] * d );
                if ( h < wl + 1.0f ) ++wet;
                sum += h;
                lo = std::min( lo, h );
                hi = std::max( hi, h );
                ++n;
            }
            float score = ( afloat ? 1.0f : -1.0f ) * 6.0f * (float)wet - ( afloat ? 0.0f : ( hi - lo ) / std::max( 1.0f, m_relief ) * 14.0f ) -
                          2.0f * (float)std::abs( j ) - ( i == 0 ? 1.5f : 0.0f );
            if ( score <= bestScore ) continue;
            bestScore = score;
            best.m_x = x;
            best.m_g = cg;
            best.m_r = r;
            best.m_level = sum / (float)n;
        }
    // Where nothing suits it the ground is made to: a basin for a ship, a terrace above the water for the others.
    if ( wl > -1e8f ) best.m_level = afloat ? wl - 14.0f : std::max( best.m_level, wl + 7.0f );
    best.m_level = std::round( best.m_level * 8.0f ) / 8.0f;
    best.m_on = !m_look.m_space;
    return best;
}

float Terrain::siteMask( float x, float g ) const
{
    if ( !m_site.m_on ) return 0.0f;
    float dx = x - m_site.m_x, dg = g - m_site.m_g, q = m_site.m_r * 1.5f;
    if ( std::fabs( dx ) >= q || std::fabs( dg ) >= q ) return 0.0f;
    float d = std::sqrt( dx * dx + dg * dg ) / m_site.m_r;
    float t = clampf( ( 1.5f - d ) / 0.42f, 0.0f, 1.0f );
    return t * t * ( 3.0f - 2.0f * t );
}

float Terrain::ownHeight( float x, float g ) const
{
    float h = wildHeight( x, g ), k = siteMask( x, g );
    return k > 0.0f ? h + ( m_site.m_level - h ) * k : h;
}

void Terrain::setSite( const GroundSite &s )
{
    if ( s.m_on == m_site.m_on && ( !s.m_on || ( s.m_x == m_site.m_x && s.m_g == m_site.m_g && s.m_r == m_site.m_r ) ) ) return;
    // Chunks built without it go (at a mission's start it lies far ahead of them all).
    if ( !m_chunks.empty() || m_pending.valid() ) releaseChunks();
    m_site = s;
}

}   // namespace zenith
