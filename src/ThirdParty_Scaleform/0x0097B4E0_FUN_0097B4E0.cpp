#include <math.h>
// Rotates and scales the two rows of a matrix.
// FUNCTION: 0x0097B4E0
void FUN_0097B4E0(float* m, float x, float y, float angle)
{
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    float a = m[0], b = m[1], d = m[3], e = m[4];
    m[0] = x * (c * a - s * d);
    m[1] = y * (c * b - s * e);
    m[3] = x * (s * a + c * d);
    m[4] = y * (s * b + c * e);
}

