#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_LibraryPhysicsScenes : public Graphics::IMemoryFootprint {
public:
    C_LibraryPhysicsScenes();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsScenes();
    C_LibraryPhysicsScenes* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFC90
Physics::C_LibraryPhysicsScenes* Physics::C_LibraryPhysicsScenes::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsScenes::~C_LibraryPhysicsScenes();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
