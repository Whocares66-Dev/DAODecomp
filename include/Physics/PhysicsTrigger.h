#pragma once
#include "Physics/IPhysicsTrigger.h"

inline Physics::IPhysicsTrigger::~IPhysicsTrigger()
{
}

namespace Physics
{
class PhysicsTrigger : public Physics::IPhysicsTrigger
{
  public:
    virtual ~PhysicsTrigger();
    PhysicsTrigger(int p);
    PhysicsTrigger *ScalarDelete(unsigned char flags);
    int unk4; // +0x4 own, 2 files [type?]; also: int unk4 (used, 2 files)
};
} // namespace Physics
