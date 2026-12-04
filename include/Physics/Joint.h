#pragma once
#include "Physics/IPhysicsJoint.h"
#ifndef WIN32
#define WIN32
#endif
#define NX_DISABLE_FLUIDS
#define NX_DISABLE_CLOTH
#define NX_DISABLE_SOFTBODY
#include <string.h>
namespace nx_header_workaround
{
#include <NxMat34.h>
}
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "ECBase/ECString.h"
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
