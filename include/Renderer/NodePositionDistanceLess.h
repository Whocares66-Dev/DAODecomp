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
    __declspec(noalias) bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b);
    float x;
    float y;  // +0x4
    float z;  // +0x8
    int unk3; // +0xC
};
} // namespace Renderer
