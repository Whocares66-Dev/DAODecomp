// The original translation unit of the object 0x004EAD30..0x004EADB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>
#include "Angle.h"
#include "Quaternion.h"
#include "Math/SineFade.h"
#include "Math/Math.h"

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

__forceinline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

struct __declspec(align(16)) QuatCrossVec
{
    float x, y, z, w;
};

namespace Math
{
// FUNCTION: 0x004EAD30
float __cdecl HomogeneousLength(float *v)
{
    __declspec(align(16)) float t[3];
    float zero = 0.0f;
    float scale = (v[3] != zero) ? 1.0f / v[3] : 1.0f;
    t[0] = v[0] * scale;
    t[1] = v[1] * scale;
    t[2] = v[2] * scale;
    float y = t[1];
    float x = t[0];
    float s = (x * x + y * y) + t[2] * t[2];
    return sqrtf(s);
}
} // namespace Math
