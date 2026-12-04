#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"

// From src/Core/0x00810EA0_Math_VectorUA4f_Add.cpp
// FUNCTION: 0x00810EA0
void *Math::VectorUA4f::Add(void *out, void *other)
{
    float *o = (float *)out;
    float *b = (float *)other;
    o[0] = b[0] + x;
    o[1] = b[1] + y;
    o[2] = b[2] + z;
    o[3] = b[3] + w;
    return out;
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
