#pragma once
// Math::Point4f: a homogeneous point, a Vector4f whose default is the origin
// (0, 0, 0, 1). The name is ours: nothing in the exe names the type
// (dev/2026-11-23-math-types.md).
// - Its constructor is inline: RenderContext's constructor builds its +0x130
// member with inline fldz / fld1 stores.
// - Its out-of-line instance 0x00462180 serves the vector constructor iterator
// (16-byte elements): GraphicsStructures::
//   Array<Math::Point4f>::operator= 0x005728C0 and SetCapacity 0x00572980, and
//   CCPlaceable::GetModelTopHeight's 8 box corners, whose addresses go to the
//   model's get-corners slot as Vector4f*.
// - It is a Vector4f (16-aligned; GetModelTopHeight aligns its frame) and is
// passed as one.
#include "Math/Vector4f.h"

namespace Math
{

class Point4f : public Vector4f
{
  public:
    __forceinline Point4f()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
    } // 0x00462180 out of line
};

} // namespace Math
