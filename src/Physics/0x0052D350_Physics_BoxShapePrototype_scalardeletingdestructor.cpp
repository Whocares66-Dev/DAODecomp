void __cdecl operator delete(void*);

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
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
};

class BoxShapePrototype : public Physics::ShapePrototype {
public:
    virtual ~BoxShapePrototype() {}
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual void Clone();
    BoxShapePrototype* ScalarDeletingDestructor(unsigned int flags);
};

// FUNCTION: 0x0052D350
BoxShapePrototype* BoxShapePrototype::ScalarDeletingDestructor(unsigned int flags)
{
    this->BoxShapePrototype::~BoxShapePrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
