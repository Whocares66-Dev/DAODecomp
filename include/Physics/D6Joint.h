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
class D6Joint : public Physics::Joint {
public:
    virtual ~D6Joint() {}
    D6Joint* ScalarDelete(unsigned char flags);
};
}
