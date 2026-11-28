#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Physics
{
class PhysicsScene;
// Interface base of PhysicsObject; its only data member is the owning scene,
// just after the vftable.
class IPhysicsObject : public Graphics::IMemoryFootprint
{
  public:
    IPhysicsObject()
    {
    }
    ~IPhysicsObject()
    {
    }
    PhysicsScene *scene; // +0x4
};
} // namespace Physics
