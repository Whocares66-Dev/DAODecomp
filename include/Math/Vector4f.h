#pragma once
#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    Vector4f() {}
    __forceinline Vector4f(const Vector4f& o) { *(__m128*)this = *(__m128*)&o; }
    Vector4f* NormalizedW(const Vector4f*);
    static float __cdecl Distance(void*, void*);
    static void* __cdecl SubHomogeneous(void*, void*, void*);
    static void* __cdecl AddHomogeneous(void*, void*, void*);
    static float* __cdecl NormalizedXYZ(float*, float*);
    __declspec(noalias) static Vector4f* __cdecl SubHomogeneous(Vector4f*, const Vector4f*, const Vector4f*);
    __forceinline Vector4f(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector4f(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    static float Distance2D(const Vector4f*, const Vector4f*);
    float x, y, z, w;
};
}
