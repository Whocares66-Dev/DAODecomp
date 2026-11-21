#include "Physics/IPhysicsJoint.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Physics {


class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors();
    virtual void SetProperty();
};

class FixedJoint : public Joint {
public:
    virtual ~FixedJoint() {}
    FixedJoint* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x00832020
FixedJoint* FixedJoint::ScalarDelete(unsigned char flags)
{
    this->FixedJoint::~FixedJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
