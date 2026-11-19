void operator delete(void* p);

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
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};

class ConvexShapePrototype : public Physics::ShapePrototype {
public:
    virtual ~ConvexShapePrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Clone();
    void* ScalarDeletingDestructor(unsigned int flags);
};

// What the compiler emits as ??_G (`scalar deleting destructor'), written out by hand
// because the checker cannot map an annotation to a compiler-generated proc.
// FUNCTION: 0x0081BE00
void* ConvexShapePrototype::ScalarDeletingDestructor(unsigned int flags)
{
    this->ConvexShapePrototype::~ConvexShapePrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
}
