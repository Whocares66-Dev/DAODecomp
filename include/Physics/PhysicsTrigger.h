#pragma once
#include "Physics/IPhysicsTrigger.h"
#include "Physics/PhysicsActor.h"

namespace Physics
{
class PhysicsTrigger : public Physics::IPhysicsTrigger
{
  public:
    virtual ~PhysicsTrigger();
    PhysicsTrigger(Physics::PhysicsActor *p);
    PhysicsTrigger *ScalarDelete(unsigned char flags);
    Physics::PhysicsActor *actor; // +0x4
};
} // namespace Physics
