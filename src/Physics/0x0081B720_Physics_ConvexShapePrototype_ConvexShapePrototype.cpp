#include <windows.h>

namespace ECMemory {
void operator_delete(void* p);
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    virtual Physics::ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};

class ConvexShapeData {
public:
    virtual void Release(int freeMemory);
};

class ConvexShapePrototype : public Physics::ShapePrototype {
public:
    virtual ~ConvexShapePrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual Physics::ShapePrototype* Clone();
    int pad0[(0xF4 - 4) / 4];
    void* field_0xF4;
    void* field_0xF8;
    Graphics::IMemoryFootprint* field_0xFC;
};
}

// FUNCTION: 0x0081B720
Physics::ConvexShapePrototype::~ConvexShapePrototype()
{
    ECMemory::operator_delete(field_0xF4);
    void* q = field_0xF8;
    ECMemory::operator_delete(q);
    if (field_0xFC) {
        void** vt = *(void***)field_0xFC;
        ((void (__thiscall*)(void*, int))vt[0])(field_0xFC, 1);
    }
}
