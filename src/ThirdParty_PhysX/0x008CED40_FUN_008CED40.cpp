#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_Accessor : public Graphics::IMemoryFootprint {
public:
    C_Accessor();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Accessor();
    C_Accessor* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CED40
Physics::C_Accessor* Physics::C_Accessor::ScalarDeletingDtor(unsigned flags)
{
    this->C_Accessor::~C_Accessor();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
