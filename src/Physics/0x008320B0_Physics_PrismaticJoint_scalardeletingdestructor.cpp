#include "Physics/IPhysicsJoint.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Physics {


class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors();
    virtual void SetProperty();
};

class PrismaticJoint : public Joint {
public:
    virtual ~PrismaticJoint() {}
    PrismaticJoint* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x008320B0
Physics::PrismaticJoint* Physics::PrismaticJoint::ScalarDelete(unsigned char flags)
{
    this->PrismaticJoint::~PrismaticJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
