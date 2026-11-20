#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_PhysicsScene : public Graphics::IMemoryFootprint {
public:
    C_PhysicsScene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_PhysicsScene();
    C_PhysicsScene* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFB80
Physics::C_PhysicsScene* Physics::C_PhysicsScene::ScalarDeletingDtor(unsigned flags)
{
    this->C_PhysicsScene::~C_PhysicsScene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
