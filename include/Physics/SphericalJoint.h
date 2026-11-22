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
class SphericalJoint : public Physics::Joint {
public:
    virtual ~SphericalJoint() {}
    SphericalJoint* ScalarDelete(unsigned char flags);
};
}
