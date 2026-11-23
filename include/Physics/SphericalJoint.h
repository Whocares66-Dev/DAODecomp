#pragma once

#include "Physics/IPhysicsJoint.h"  // verified class header (tools/adopt.py)

namespace Physics {
class Joint : public IPhysicsJoint {
public:
    virtual ~Joint();
    virtual void GetActors(void**, void**);
    virtual const wchar_t* SetProperty(ECBase::ECString&, const std::wstring&);
};
}

namespace Physics {
class SphericalJoint : public Physics::Joint {
public:
    virtual ~SphericalJoint() {}
    SphericalJoint* ScalarDelete(unsigned char flags);
};
}
