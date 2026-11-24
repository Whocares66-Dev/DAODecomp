#pragma once
#include <xmmintrin.h>

#include "Math/SineEase.h"
namespace Math { struct Vector4f { float x, y, z, w; }; }  // plain 16 bytes, 4-aligned: the includers' views of the camera state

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
    Math::SineEase curve;

    void Start(const __m128* from, const __m128* to, float seconds);
    void Update(float dt);
};
}
