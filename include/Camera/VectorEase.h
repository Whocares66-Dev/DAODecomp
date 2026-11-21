#pragma once
#include <xmmintrin.h>

class Math {
public:
    struct Vector4f { float x, y, z, w; };
    void* SineEaseVector(void* out, void* from, void* to, float t);
};

namespace Camera {
class VectorEase {
public:
    __m128 from;
    Math::Vector4f to;
    float length;
    int pad0[(0x30 - 0x24) / 4];
    __m128 current;
    int pad1[(0x50 - 0x40) / 4];
    float elapsed;
    float fraction;
    unsigned char active;
    Math curve;

    void Start(const __m128* from, const __m128* to, float seconds);
    void Update(float dt);
};
}
