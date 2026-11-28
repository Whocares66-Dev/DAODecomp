#include "Bezier.h"
#include <math.h>

static __forceinline float CubicCoordinate(const float points[4][2], unsigned int coordinate, float s)
{
    float u = 1.0 - s;
    float w0 = u * u * u;
    float w1 = 3.0 * u * u * s;
    float w2 = 3.0 * u * s * s;
    float w3 = s * s * s;
    return w1 * points[1][coordinate] + w0 * points[0][coordinate] + w2 * points[2][coordinate] +
           w3 * points[3][coordinate];
}

// FUNCTION: 0x007CCDF0
float __cdecl Bezier::SolveParameter(const float points[4][2], float t)
{
    float hi = 1.0f;
    float lo = 0.0f;
    unsigned char iterations = 0;
    float mid;
    while (iterations < 20)
    {
        ++iterations;
        mid = (hi - lo) * 0.5 + lo;
        float err = CubicCoordinate(points, 0, mid) - t;
        if (fabsf(err) <= 1e-05f)
        {
            break;
        }
        if (err > 0.0f)
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    return mid;
}

// FUNCTION: 0x007CCEF0
float __cdecl Bezier::ValueAt(const float points[4][2], float t)
{
    float s = SolveParameter(points, t);
    return CubicCoordinate(points, 1, s);
}

// FUNCTION: 0x007CCF90
float __cdecl Bezier::DerivativeAt(const float points[4][2], float t)
{
    float s = SolveParameter(points, t);
    return ((3.0 - s * 12.0) + s * 9.0 * s) * points[1][1] + points[0][1] * ((s * 6.0 - 3.0 * s * s) - 3.0) +
           points[2][1] * (s * 6.0 - s * 9.0 * s) + points[3][1] * (3.0 * s * s);
}
