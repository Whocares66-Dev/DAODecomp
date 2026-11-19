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

class PulleyJoint : public Joint {
public:
    virtual ~PulleyJoint() {}
    PulleyJoint* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x008320E0
Physics::PulleyJoint* Physics::PulleyJoint::ScalarDelete(unsigned char flags)
{
    this->PulleyJoint::~PulleyJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
