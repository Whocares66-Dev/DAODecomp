#include <math.h>

#include "Math/Vector3.h"

// FUNCTION: 0x004EE5A0
float __cdecl Vector3::Elevation(const Vector3* v)
{
    float x = v->x;
    float y = v->y;
    double z = v->z;
    float xx = x * x;
    float yy = y * y;
    float s = yy + xx;
    float r = (float)sqrt((double)s);
    float a = (float)atan2(z, (double)r);
    return (float)(a * 57.29582595825195);
}
