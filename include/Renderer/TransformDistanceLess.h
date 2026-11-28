#pragma once

#include <xmmintrin.h>
#include "Math/Vector4f.h"

struct Transform
{
    float m[4][4];
};

class Transformable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual Transform *GetTransform();
};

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
    bool operator()(Transformable *a, Transformable *b);
    float x;
    float y;
    float z;
    float w;
};
} // namespace Renderer
