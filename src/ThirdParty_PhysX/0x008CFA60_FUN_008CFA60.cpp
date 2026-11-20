#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_InstancePhysicsModel : public Graphics::IMemoryFootprint {
public:
    C_InstancePhysicsModel();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_InstancePhysicsModel();
    C_InstancePhysicsModel* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFA60
Physics::C_InstancePhysicsModel* Physics::C_InstancePhysicsModel::ScalarDeletingDtor(unsigned flags)
{
    this->C_InstancePhysicsModel::~C_InstancePhysicsModel();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
