#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_Mesh : public Graphics::IMemoryFootprint {
public:
    C_Mesh();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Mesh();
    C_Mesh* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CF180
Physics::C_Mesh* Physics::C_Mesh::ScalarDeletingDtor(unsigned flags)
{
    this->C_Mesh::~C_Mesh();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
