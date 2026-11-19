void __cdecl operator delete(void*);

namespace Physics {
class IPhysicsJoint {
public:
    virtual ~IPhysicsJoint();
    virtual void GetActors() = 0;
    virtual void SetProperty() = 0;
};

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
