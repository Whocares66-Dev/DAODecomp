#include "Physics/IPhysicsJoint.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Physics {


class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors();
    virtual void SetProperty();
};

class DistanceJoint : public Joint {
public:
    virtual ~DistanceJoint() {}
    DistanceJoint* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x00831FF0
DistanceJoint* DistanceJoint::ScalarDelete(unsigned char flags)
{
    this->DistanceJoint::~DistanceJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
