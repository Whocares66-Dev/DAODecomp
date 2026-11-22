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
class PointOnLineJoint : public Physics::Joint {
public:
    virtual ~PointOnLineJoint() {}
    PointOnLineJoint* ScalarDelete(unsigned char flags);
};
}
