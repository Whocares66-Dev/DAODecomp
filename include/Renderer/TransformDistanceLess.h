#pragma once

#include <xmmintrin.h>
#include "Math/Vector4f.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class TransformDistanceLess
{
  public:
    TransformDistanceLess()
    {
    }
    __forceinline TransformDistanceLess(const Math::Vector4f &p) : x(p.x), y(p.y), z(p.z)
    {
    }
    TransformDistanceLess(const TransformDistanceLess &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    __declspec(noalias) bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b);
    float x;
    float y;
    float z;
    float w;
};
} // namespace Renderer
