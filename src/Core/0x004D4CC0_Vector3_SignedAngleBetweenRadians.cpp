// Candidate for 0x004D4CC0 Vector3::SignedAngleBetweenRadians. Check: python tools/daocheck.py <this file>

#include "Math/Vector3.h"

// FUNCTION: 0x004D4CC0
float Vector3::SignedAngleBetweenRadians(void* a, void* b)
{
    float result = AngleBetweenUnit(a, b);
    float* pa = (float*)a;
    float* pb = (float*)b;
    float r = (pb[1] * pa[0] - pa[1] * pb[0] < 0.0) ? -result : result;
    return r;
}
