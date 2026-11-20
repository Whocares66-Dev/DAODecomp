#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class C_LibraryVisualScenes : public Graphics::IMemoryFootprint {
public:
    C_LibraryVisualScenes();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_LibraryVisualScenes();
    C_LibraryVisualScenes* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFFA0
Physics::C_LibraryVisualScenes* Physics::C_LibraryVisualScenes::ScalarDeletingDtor(unsigned flags)
{
    this->C_LibraryVisualScenes::~C_LibraryVisualScenes();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
