#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_FloatArray : public Graphics::IMemoryFootprint {
public:
    C_FloatArray();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_FloatArray();
    C_FloatArray* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CC7C0
Physics::C_FloatArray* Physics::C_FloatArray::ScalarDeletingDtor(unsigned flags)
{
    this->C_FloatArray::~C_FloatArray();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
