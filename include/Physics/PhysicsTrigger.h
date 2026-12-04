#pragma once
#include "Physics/IPhysicsTrigger.h"

namespace Physics
{
class PhysicsTrigger : public Physics::IPhysicsTrigger
{
  public:
    virtual ~PhysicsTrigger();
    PhysicsTrigger(int p);
    PhysicsTrigger *ScalarDelete(unsigned char flags);
    int unk4; // +0x4
};
} // namespace Physics
