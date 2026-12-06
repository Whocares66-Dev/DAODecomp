// The original translation unit of the object 0x0063BF60..0x0063BFA0 (tools/tu_map.py), functions in exe order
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

// FUNCTION: 0x0063BF60
float __stdcall Math::Lerp(float fraction, float from, float to)
{
    return from + fraction * (to - from);
}

// FUNCTION: 0x0063BF80
float __stdcall Math::InverseLerp(float value, float from, float to)
{
    return (value - from) / (to - from);
}
