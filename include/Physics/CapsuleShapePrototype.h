#pragma once
#include "Physics/ShapePrototype.h"

namespace Physics
{
class CapsuleShapePrototype : public ShapePrototype
{
  public:
    CapsuleShapePrototype();
    CapsuleShapePrototype(float radius, float height);
    virtual ~CapsuleShapePrototype()
    {
    }
    virtual void GetMemoryFootprint(int *, int *);
    virtual CapsuleShapePrototype *Clone();
    static const float s_capsuleAxisRotation;
    float radius;
    float height;
    char pad1[8];
};
} // namespace Physics
