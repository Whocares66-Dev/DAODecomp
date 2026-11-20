#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    JointPrototype* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x00915EF0
Physics::JointPrototype* Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
