#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_LibraryPhysicsMaterials : public Graphics::IMemoryFootprint {
public:
    C_LibraryPhysicsMaterials();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryPhysicsMaterials();
    C_LibraryPhysicsMaterials* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008D00B0
Physics::C_LibraryPhysicsMaterials* Physics::C_LibraryPhysicsMaterials::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryPhysicsMaterials::~C_LibraryPhysicsMaterials();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
