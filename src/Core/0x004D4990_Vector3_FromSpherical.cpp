#include <dao_x87.h>

#include "Math/Vector3.h"

// FUNCTION: 0x004D4990
void Vector3::FromSpherical(void* out, float r, float a, float b)
{
    __declspec(align(16)) float t[4];
    float cosA;
    float sinA;
    float sinB;
    float cosB;
    DAO_SinCos(a, &sinA, &cosA);
    DAO_SinCos(b, &sinB, &cosB);
    Vector3* v = (Vector3*)out;
    v->x = cosA * r * sinB;
    v->y = sinA * r * sinB;
    v->z = r * cosB;
    t[0] = 0.0f;
}
