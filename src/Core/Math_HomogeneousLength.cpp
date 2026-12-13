// The original translation unit of the object 0x004EAD30..0x004EADB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Vector3f.h"
#include <math.h>

namespace Math
{
// FUNCTION: 0x004EAD30
float __cdecl HomogeneousLength(float *v)
{
    const float scale = v[3] != 0.0f ? 1.0f / v[3] : 1.0f;
    const Vector3f point(v[0] * scale, v[1] * scale, v[2] * scale);
    const float y = point.y;
    const float x = point.x;
    const float z = point.z;
    const float lengthSquared = x * x + y * y + z * z;
    return sqrtf(lengthSquared);
}
} // namespace Math
