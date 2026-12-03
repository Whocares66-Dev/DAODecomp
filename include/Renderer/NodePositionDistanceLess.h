#pragma once

#include <xmmintrin.h>
#include "Math/Vector4f.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class NodePositionDistanceLess
{
  public:
    NodePositionDistanceLess()
    {
    }
    __forceinline NodePositionDistanceLess(const Math::Vector4f &p) : x(p.x), y(p.y), z(p.z)
    {
    }
    NodePositionDistanceLess(const NodePositionDistanceLess &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b);
    float x;
    float y;  // +0x4 own, 3 files; also: ? y (used, 4 files)
    float z;  // +0x8 own, 3 files; also: float x, y, z (used, 3 files), ? z (used,
              // 1 files)
    int unk3; // +0xC used, 3 files; also: ? unkC (used, 1 files)
};
} // namespace Renderer
