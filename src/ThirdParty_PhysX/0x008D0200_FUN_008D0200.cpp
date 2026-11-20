#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_Scene : public Graphics::IMemoryFootprint {
public:
    C_Scene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_Scene();
    C_Scene* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008D0200
Physics::C_Scene* Physics::C_Scene::ScalarDeletingDtor(unsigned flags)
{
    this->C_Scene::~C_Scene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
