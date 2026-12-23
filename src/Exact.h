/**
 * @file Exact.h
 * @brief Sine, cosine, powers and their like that give the same bits everywhere.
 *
 * The C++ library's own differ in their last digit from one compiler to the next. A game that is computed again
 * from its inputs (replays, the golden tests) ends elsewhere after a minute of such digits, so all that decides
 * where something is goes through these: only +, -, * and /, in double, in a fixed order.
 * @author Rene Weller
 */
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

namespace zenith::exact
{

/** @brief Sine and cosine of the rest after whole quarter turns. @param[in] x  radians @param[out] s,c  both @return the quarter (0..3) */
inline int quarter( double x, double &s, double &c )
{
    const double  q = std::floor( x * 0.63661977236758134308 + 0.5 );
    const double  r = ( x - q * 1.57079632673412561417 ) - q * 6.07710050650619224932e-11, z = r * r;
    s = r * ( 1.0 + z * ( -1.0 / 6.0 + z * ( 1.0 / 120.0 + z * ( -1.0 / 5040.0 + z * ( 1.0 / 362880.0 + z * ( -1.0 / 39916800.0 ) ) ) ) ) );
    c = 1.0 + z * ( -0.5 + z * ( 1.0 / 24.0 + z * ( -1.0 / 720.0 + z * ( 1.0 / 40320.0 + z * ( -1.0 / 3628800.0 + z / 479001600.0 ) ) ) ) );
    return (int)( (int64_t)q & 3 );
}

/** @return the sine of x (radians) */
inline float sin( double x )
{
    double    s, c;
    const int k = quarter( x, s, c );
    return (float)( k == 0 ? s : k == 1 ? c : k == 2 ? -s : -c );
}

/** @return the cosine of x (radians) */
inline float cos( double x )
{
    double    s, c;
    const int k = quarter( x, s, c );
    return (float)( k == 0 ? c : k == 1 ? -s : k == 2 ? -c : s );
}

/** @return the angle of (x, y) in radians, -pi to pi */
inline float atan2( double y, double x )
{
    constexpr double Half = 1.57079632679489661923;
    const double     ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    if ( ax == 0.0 && ay == 0.0 ) return 0.0f;
    const bool steep = ay > ax;
    double     t = steep ? ax / ay : ay / ax, base = 0.0;
    // Brought below tan( pi / 12 ), where the series is short.
    if ( t > 0.26794919243112270647 ) t = ( t * 1.73205080756887729353 - 1.0 ) / ( t + 1.73205080756887729353 ), base = 0.52359877559829887308;
    const double z = t * t;
    double       a = base + t * ( 1.0 - z * ( 1.0 / 3.0 - z * ( 0.2 - z * ( 1.0 / 7.0 - z * ( 1.0 / 9.0 - z * ( 1.0 / 11.0 - z * ( 1.0 / 13.0 - z / 15.0 ) ) ) ) ) ) );
    if ( steep ) a = Half - a;
    if ( x < 0 ) a = 2.0 * Half - a;
    return (float)( y < 0 ? -a : a );
}

/** @return the length of (x, y) */
inline float hypot( double x, double y ) { return (float)std::sqrt( x * x + y * y ); }

/** @brief e to the x, in double. @param[in] x  the power @return e^x */
inline double expD( double x )
{
    if ( x < -700.0 ) return 0.0;
    if ( x > 700.0 ) x = 700.0;
    const double n = std::floor( x * 1.44269504088896340736 + 0.5 ), r = x - n * 0.69314718055994530942;
    double       sum = 1.0, term = 1.0;
    for ( int i = 1; i <= 13; ++i ) term *= r / i, sum += term;
    uint64_t bits = (uint64_t)( (int64_t)n + 1023 ) << 52;
    double   two;
    std::memcpy( &two, &bits, sizeof two );
    return sum * two;
}

/** @return e to the x */
inline float exp( double x ) { return (float)expD( x ); }

/** @return the natural logarithm of x > 0 */
inline double logD( double x )
{
    int    e = 0;
    double m = std::frexp( x, &e );   // exact: it only takes the number apart
    if ( m < 0.70710678118654752440 ) m *= 2.0, --e;
    const double t = ( m - 1.0 ) / ( m + 1.0 ), z = t * t;
    double       sum = 0.0;
    for ( int k = 21; k >= 1; k -= 2 ) sum = sum * z + 1.0 / k;
    return 2.0 * t * sum + e * 0.69314718055994530942;
}

/** @return x to the y, for x >= 0 */
inline float pow( double x, double y )
{
    if ( y == 0.0 ) return 1.0f;
    return x <= 0.0 ? 0.0f : (float)expD( y * logD( x ) );
}

}   // namespace zenith::exact
