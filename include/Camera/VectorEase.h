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

    VectorEase() : from(0, 0, 0), to(0, 0, 0), current(0, 0, 0), unk40(0, 0, 0)
    {
        fraction = 0.0f;
        elapsed = 0.0f;
        length = 0.0f;
        active = 0;
        unk40.v = Math::Vector4f(0, 0, 0).v;
    }
    void Start(const Math::Vector4f &from, const Math::Vector4f &to, float seconds); // 0x0076EE00
    void Update(float dt);
};
} // namespace Camera
