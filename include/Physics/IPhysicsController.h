#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Physics
{
struct ControllerShapeHit;
struct ControllersHit;

class IControllerHitHandler
{
  public:
    virtual ~IControllerHitHandler() // slot 0, deleted by CCCreature::DestroyPhysicsController
    {
    }
    virtual int onShapeHit(ControllerShapeHit *hit) = 0;  // slot 1, called by the report at 0x00837C39
    virtual int onControllerHit(ControllersHit *hit) = 0; // slot 2, called by the report at 0x00837C97
};

// No vftable of its own in the exe; the controller classes
// (PhysicsControllerBox, PhysicsControllerCapsule) declare their slots after
// IMemoryFootprint's.
class IPhysicsController : public Graphics::IMemoryFootprint
{
};
} // namespace Physics
