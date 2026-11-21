#include "../../include/Math/VectorUA4f.h"

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
};
}

// From src/Core/0x004621A0_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x004621A0
Math::VectorUA4f::VectorUA4f(const VectorUA4f& o)
{
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
}

// From src/Core/0x004CB340_Math_VectorUA4f_Equals4.cpp
// FUNCTION: 0x004CB340
int __cdecl Math::VectorUA4f::Equals4(float* a, float* b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3]) {
        return 1;
    }
    return 0;
}

// From src/Core/0x004CB390_Math_VectorUA4f_NotEquals4.cpp
// FUNCTION: 0x004CB390
bool __cdecl Math::VectorUA4f::NotEquals4(float* a, float* b)
{
    return !(unsigned char)Equals4(a, b);
}

// From src/Core/0x004CB3B0_Math_VectorUA4f_Dot4.cpp
// FUNCTION: 0x004CB3B0
float __cdecl Math::VectorUA4f::Dot4(float* a, float* b)
{
    return a[1] * b[1] + *a * *b + a[2] * b[2] + a[3] * b[3];
}

// From src/Core/0x004D4880_Math_VectorUA4f_EqualsHomogeneous.cpp
// FUNCTION: 0x004D4880
int __cdecl Math::VectorUA4f::EqualsHomogeneous(void* a, void* b)
{
    __declspec(align(16)) Vector4f v[2];
    v[0].x = ((float*)a)[0];
    v[0].y = ((float*)a)[1];
    v[0].z = ((float*)a)[2];
    v[0].w = ((float*)a)[3];
    v[1].x = ((float*)b)[0];
    v[1].y = ((float*)b)[1];
    v[1].z = ((float*)b)[2];
    v[1].w = ((float*)b)[3];
    v[0].NormalizeW();
    v[1].NormalizeW();
    if (v[0].x == v[1].x && v[0].y == v[1].y && v[0].z == v[1].z && v[0].w == v[1].w) {
        return 1;
    }
    return 0;
}

// From src/Core/0x004D4930_Math_VectorUA4f_NotEqualsHomogeneous.cpp
// FUNCTION: 0x004D4930
bool __cdecl Math::VectorUA4f::NotEqualsHomogeneous(void* a, void* b)
{
    bool r = (unsigned char)Math::VectorUA4f::EqualsHomogeneous(a, b);
    return !r;
}

// From src/Core/0x004D4DD0_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x004D4DD0
Math::VectorUA4f::VectorUA4f(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

// From src/Core/0x004D4DF0_Math_VectorUA4f_Set.cpp
// FUNCTION: 0x004D4DF0
void Math::VectorUA4f::Set(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

// From src/Core/0x00810EA0_Math_VectorUA4f_Add.cpp
// FUNCTION: 0x00810EA0
void* Math::VectorUA4f::Add(void* out, void* other)
{
    float* o = (float*)out;
    float* b = (float*)other;
    o[0] = b[0] + x;
    o[1] = b[1] + y;
    o[2] = b[2] + z;
    o[3] = b[3] + w;
    return out;
}

// From src/Core/0x00933D70_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x00933D70
Math::VectorUA4f::VectorUA4f(const void* src)
{
    const int* p = (const int*)src;
    *(int*)&x = p[0];
    *(int*)&y = p[1];
    *(int*)&z = p[2];
    *(int*)&w = p[3];
}

// From src/Core/0x0095BA40_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x0095BA40
Math::VectorUA4f::VectorUA4f()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 0.0f;
}


