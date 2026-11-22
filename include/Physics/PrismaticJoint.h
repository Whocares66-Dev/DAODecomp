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
class PrismaticJoint : public Physics::Joint {
public:
    virtual ~PrismaticJoint() {}
    PrismaticJoint* ScalarDelete(unsigned char flags);
};
}
