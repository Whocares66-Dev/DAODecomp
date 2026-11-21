#pragma once

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const VectorUA4f& o);
    static int __cdecl Equals4(float* a, float* b);
    static bool __cdecl NotEquals4(float* a, float* b);
    static float __cdecl Dot4(float* a, float* b);
    static int __cdecl EqualsHomogeneous(void* a, void* b);
    static bool __cdecl NotEqualsHomogeneous(void* a, void* b);
    VectorUA4f(float x, float y, float z, float w);
    void Set(float x, float y, float z, float w);
    void* Add(void* out, void* other);
    VectorUA4f(const void* src);
    VectorUA4f();
    float x;
    float y;  // +0x4 own, 20 files; also: ? y (used, 32 files), ? key (used, 1 files)
    float z;  // +0x8 own, 20 files; also: ? z (used, 32 files), ? a (used, 1 files)
    float w;  // +0xC own, 20 files; also: float x, y, z, w (used, 7 files), float x,y,z, w (used, 1 files), ? w (used, 24 files)
};
}



