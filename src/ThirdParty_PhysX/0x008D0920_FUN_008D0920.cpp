#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_PhysicsModel : public Graphics::IMemoryFootprint {
public:
    C_PhysicsModel();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_PhysicsModel();
    C_PhysicsModel* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008D0920
Physics::C_PhysicsModel* Physics::C_PhysicsModel::ScalarDeletingDtor(unsigned flags)
{
    this->C_PhysicsModel::~C_PhysicsModel();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
