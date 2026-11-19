void* __cdecl operator new(unsigned int);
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
    Joint* ScalarDelete(unsigned char flags);
};

// FUNCTION: 0x0083A740
Joint* Joint::ScalarDelete(unsigned char flags)
{
    this->Joint::~Joint();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
