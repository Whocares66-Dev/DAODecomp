#pragma once
#include "Physics/ShapePrototype.h"
#include <windows.h>

namespace Physics
{
class SphereShapePrototype : public ShapePrototype
{
  public:
    SphereShapePrototype(float radius);
    SphereShapePrototype();
    virtual ~SphereShapePrototype()
    {
    }
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual ShapePrototype *Clone();
    float radius; // +0xE0
    int unkE4[2];
    int unkEC;
};
} // namespace Physics
