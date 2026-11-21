#include <math.h>

namespace Bezier {
// FUNCTION: 0x007CCDF0
float __cdecl SolveParameter(void* points, float t)
{
    const float*& p = (const float*&)points;
    float hi = 1.0f;
    float lo = 0.0f;
    unsigned char n = 0;
    float zero = 0.0f;
    float mid;
    float u;
    float err;
    do {
        n = n + 1;
        mid = (hi - lo) * 0.5 + lo;
        u = 1.0 - mid;
        float a = 3.0 * u * u * mid; float b = u * u * u; float c = 3.0 * u * mid * mid; float d = mid * mid * mid; float value = a * p[2] + b * p[0] + c * p[4] + d * p[6]; err = value - t;
        if (fabsf(err) <= 1e-05f) {
            break;
        }
        if (err > zero) {
            hi = mid;
        } else {
            lo = mid;
        }
    } while (n < 0x14);
    return mid;
}
}

