#pragma once
#include "Physics/IPhysicsTrigger.h"

namespace Physics
{
class PhysicsTrigger : public Physics::IPhysicsTrigger
{
  public:
    virtual ~PhysicsTrigger();
    PhysicsTrigger(Physics::IPhysicsTrigger * p);
    PhysicsTrigger *ScalarDelete(unsigned char flags);
    Physics::IPhysicsTrigger * unk4; // +0x4
};
} // namespace Physics
