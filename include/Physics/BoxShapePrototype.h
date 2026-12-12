#pragma once
#include "Physics/ShapePrototype.h"
#include "Math/Vector3f.h"

namespace Physics
{
class BoxShapePrototype : public ShapePrototype
{
  public:
    BoxShapePrototype(const Vector3f &src);
    BoxShapePrototype();
    virtual ~BoxShapePrototype()
    {
    }
    virtual void GetMemoryFootprint(int *size, int *extra);
    virtual BoxShapePrototype *Clone();
    Vector3f dimensions; // +0xE0, NxBoxShapeDesc half-extents
};
} // namespace Physics
