#pragma once
#include "Physics/IPhysicsJoint.h"
#include "ECBase/ECString.h"
class NxJoint;
namespace Physics
{
class JointOwner;
class Joint : public IPhysicsJoint
{
  public:
    Joint(void *owner);
    virtual ~Joint();
    virtual void GetActors(void **out1, void **out2);
    virtual const wchar_t *SetProperty(ECBase::ECString &name, const ECBase::ECString &value);
    Joint *ScalarDelete(unsigned char flags);
    union {
        JointOwner *field4;
        NxJoint *nxJoint;
    };
};
} // namespace Physics
