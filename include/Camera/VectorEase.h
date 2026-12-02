#pragma once
#include <xmmintrin.h>

#include "Math/SineEase.h"
#include "Math/Vector4f.h"

namespace Camera
{
class VectorEase
{
  public:
    __m128 from;
    Math::Vector4f to;
    float length;
    int pad0[(0x30 - 0x24) / 4];
    __m128 current;
    Math::Vector4f unk40; // +0x40, initialized by the explore camera
    float elapsed;
    float fraction;
    unsigned char active;
    Math::SineEase curve;

    __forceinline VectorEase()
    {
        from.m128_f32[0] = 0.0f;
        from.m128_f32[1] = 0.0f;
        from.m128_f32[2] = 0.0f;
        to.x = 0;
        to.y = 0;
        to.z = 0;
        current.m128_f32[0] = 0.0f;
        current.m128_f32[1] = 0.0f;
        current.m128_f32[2] = 0.0f;
        unk40.x = 0;
        unk40.y = 0;
        unk40.z = 0;
        static_cast<volatile float &>(fraction) = 0;
        static_cast<volatile unsigned char &>(active) = 0;
        static_cast<volatile float &>(elapsed) = 0;
        length = 0;
        Math::Vector4f zero(0, 0, 0);
        unk40.v = zero.v;
    }
    void Start(const __m128 *from, const __m128 *to, float seconds);
    void Update(float dt);
};
} // namespace Camera
