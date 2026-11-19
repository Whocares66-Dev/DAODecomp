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

class D6Joint : public Joint {
public:
    virtual ~D6Joint() {}
    D6Joint* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x00831FC0
D6Joint* D6Joint::ScalarDelete(unsigned char flags)
{
    this->D6Joint::~D6Joint();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
