#include "Math/Vector3.h"

// FUNCTION: 0x004D4A10
void* Vector3::FromSphericalVector(void* out, void* v)
{
    Vector3* src = (Vector3*)v;
    FromSpherical(out, src->x, src->y, src->z);
    return out;
}
