#pragma once

#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    operator float*() { return &x; }
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
    explicit Vector4f(int) {}
};
}

namespace Math {
__declspec(align(16)) class Sphere {
public:
    virtual ~Sphere();
    Sphere();
    void SetCenterRadius(const void* centerRadius);
    void Set(const __m128* c, const float* r);
    Sphere& operator=(const Sphere& other);
    Sphere(const void* center, const void* radius);
    char pad_0004[0xC];  // +0x4 unproven
    Vector4f center;
    float radius;  // +0x20 own, 5 files
};
}



