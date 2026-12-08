#pragma once
#include <xmmintrin.h>

#include "Math/SineEase.h"
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"

namespace Camera
{
class VectorEase
{
  public:
    // The three eased vectors are assigned with a bare movaps (Start 0x0076EE00), like MovementPath's: the vector
    // type whose inline operator= is `v = o.v`.
    Pathfinding::Vector4f from; // +0x00
    Pathfinding::Vector4f to;   // +0x10
    float length;
    int pad0[(0x30 - 0x24) / 4];
    Pathfinding::Vector4f current; // +0x30
    Math::Vector4f unk40;          // +0x40, initialized by the explore camera
    float elapsed;
    float fraction;
    unsigned char active;
    Math::SineEase curve;

    __forceinline VectorEase()
    {
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        to.x = 0;
        to.y = 0;
        to.z = 0;
        current.x = 0.0f;
        current.y = 0.0f;
        current.z = 0.0f;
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
    void Start(const Math::Vector4f &from, const Math::Vector4f &to, float seconds); // 0x0076EE00
    void Update(float dt);
};
} // namespace Camera
