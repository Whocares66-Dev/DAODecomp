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

class PointOnLineJoint : public Joint {
public:
    virtual ~PointOnLineJoint() {}
    PointOnLineJoint* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x00832080
PointOnLineJoint* PointOnLineJoint::ScalarDelete(unsigned char flags)
{
    this->PointOnLineJoint::~PointOnLineJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
