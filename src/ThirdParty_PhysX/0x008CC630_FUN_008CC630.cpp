#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_IntArray : public Graphics::IMemoryFootprint {
public:
    C_IntArray();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_IntArray();
    C_IntArray* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CC630
Physics::C_IntArray* Physics::C_IntArray::ScalarDeletingDtor(unsigned flags)
{
    this->C_IntArray::~C_IntArray();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
