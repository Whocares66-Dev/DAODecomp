// The original translation unit of the object 0x00A2C4F0..0x00A2C560 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Math.h"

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
