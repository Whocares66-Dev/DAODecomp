#pragma once
// Pathfinding::Vector4f: the movement code's 16-byte vector. INFERRED:
// structs.csv's notes on MovementPath's members name it so
// (dev/2026-11-23-math-types.md).
// - Its assignment is an inline bare movaps (`v = o.v`), without
// Math::Vector4f's self check: MovementPath::SetStart
//   0x00A62990 and SetGoal 0x00A629C0 assign their members so. Writing `.v`
//   copies by hand gives the same instructions in another order; only an inline
//   function gives the original's.
// - It is a Math::Vector4f in layout and is passed as one.
#include "Math/Vector4f.h"

namespace Pathfinding
{

class Vector4f : public Math::Vector4f
{
  public:
    __forceinline Vector4f()
    {
    }
    __forceinline Vector4f(float x_, float y_, float z_) : Math::Vector4f(x_, y_, z_)
    {
    }
    __forceinline Vector4f &operator=(const Vector4f &o)
    {
        v = o.v;
        return *this;
    }
    __forceinline Vector4f &operator=(const Math::Vector4f &o)
    {
        v = o.v;
        return *this;
    }
};

} // namespace Pathfinding
