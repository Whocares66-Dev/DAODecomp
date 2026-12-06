// The original translation unit of the object 0x00A2C4F0..0x00A2C560 (tools/tu_map.py), functions in exe order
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

// FUNCTION: 0x00A2C4F0
float Math::SphereVolume(float radius)
{
    return (float)(radius * 4.188790446185777 * radius * radius);
}

// FUNCTION: 0x00A2C510
float __cdecl Math::BoxVolume(float *extents)
{
    return extents[1] * extents[0] * extents[2];
}

// FUNCTION: 0x00A2C530
float __cdecl Math::CapsuleVolume(float length, float radius)
{
    float fVar1;

    fVar1 = SphereVolume(radius);
    return radius * 3.1415927410125732 * radius * length + fVar1;
}
