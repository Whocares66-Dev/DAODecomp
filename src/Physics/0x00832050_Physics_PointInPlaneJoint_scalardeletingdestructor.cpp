#include "Physics/IPhysicsJoint.h"  // verified class header (tools/adopt.py)
void __cdecl operator delete(void*);

namespace Physics {


class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors();
    virtual void SetProperty();
};

class PointInPlaneJoint : public Joint {
public:
    virtual ~PointInPlaneJoint() {}
    PointInPlaneJoint* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x00832050
PointInPlaneJoint* PointInPlaneJoint::ScalarDelete(unsigned char flags)
{
    this->PointInPlaneJoint::~PointInPlaneJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
