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
class FixedJoint : public Physics::Joint {
public:
    virtual ~FixedJoint() {}
    FixedJoint* ScalarDelete(unsigned char flags);
};
}
