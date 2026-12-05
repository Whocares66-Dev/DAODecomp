#include "PCH/CorePCH.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"

// Folded with 0x00933D70 in DAOrigins.exe (unaligned 4-dword copy constructor).
Math::VectorUA4f::VectorUA4f(const VectorUA4f &o)
{
    const int *p = (const int *)&o;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
}

// Folded with 0x00933D70 in DAOrigins.exe (element assignment in MeshLightmapRecord,
// HeadPreset::MaterialVector, ClothAttachment).
Math::VectorUA4f &Math::VectorUA4f::operator=(const VectorUA4f &o)
{
    const int *p = (const int *)&o;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
    return *this;
}

// From src/Core/0x00933D70_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x00933D70
Math::VectorUA4f::VectorUA4f(const void *src)
{
    const int *p = (const int *)src;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
}
