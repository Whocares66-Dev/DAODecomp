#include <math.h>

// Computes a radial intersection value from a point and stored circle parameters.
// FUNCTION: 0x009CE2F0
float __fastcall FUN_009CE2F0(float* p, void*, float x, float y)
{
    x -= p[1];
    y -= p[2];
    float cross = x * p[2] - p[1] * y;
    float value = (x*x + y*y) * p[3] - cross*cross;
    value = (float)fabs(value);
    value = (float)sqrt(value);
    return (p[1]*x + y*p[2] + value) * p[4];
}
