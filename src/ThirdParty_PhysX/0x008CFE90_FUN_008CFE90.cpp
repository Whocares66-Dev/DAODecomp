#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_VisualScene : public Graphics::IMemoryFootprint {
public:
    C_VisualScene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_VisualScene();
    C_VisualScene* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFE90
Physics::C_VisualScene* Physics::C_VisualScene::ScalarDeletingDtor(unsigned flags)
{
    this->C_VisualScene::~C_VisualScene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
