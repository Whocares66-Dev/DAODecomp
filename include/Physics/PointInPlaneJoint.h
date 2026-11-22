#pragma once

#include "Physics/IPhysicsJoint.h"  // verified class header (tools/adopt.py)

namespace Physics {
class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors();
    virtual void SetProperty();
};
}

namespace Physics {
class PointInPlaneJoint : public Physics::Joint {
public:
    virtual ~PointInPlaneJoint() {}
    PointInPlaneJoint* ScalarDelete(unsigned char flags);
};
}
