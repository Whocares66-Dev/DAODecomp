#pragma once
#include "Physics/IPhysicsJoint.h"
#include "ECBase/ECString.h"
class NxJoint;
namespace Physics
{
class PhysicsActor;
class Joint : public IPhysicsJoint
{
  public:
    Joint(NxJoint *joint);
    virtual ~Joint();
    virtual void GetActors(PhysicsActor **out1, PhysicsActor **out2);
    virtual const wchar_t *SetProperty(ECBase::ECString &name, const ECBase::ECString &value);
    Joint *ScalarDelete(unsigned char flags);
    NxJoint *nxJoint;
};
} // namespace Physics
