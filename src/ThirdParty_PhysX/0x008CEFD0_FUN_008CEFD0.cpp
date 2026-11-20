#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_Triangles : public Graphics::IMemoryFootprint {
public:
    C_Triangles();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Triangles();
    C_Triangles* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CEFD0
Physics::C_Triangles* Physics::C_Triangles::ScalarDeletingDtor(unsigned flags)
{
    this->C_Triangles::~C_Triangles();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
