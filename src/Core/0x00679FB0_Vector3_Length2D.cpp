#include <math.h>

#include "Math/Vector3.h"

// FUNCTION: 0x00679FB0
float Vector3::Length2D(float* v)
{
    __declspec(align(16)) Vector3 t(v[0], v[1], 0.0f);
    return sqrtf(t.Dot(t));
}
