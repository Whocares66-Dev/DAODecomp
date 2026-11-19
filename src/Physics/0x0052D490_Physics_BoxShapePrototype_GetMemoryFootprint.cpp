// Candidate for 0x0052D490 Physics::BoxShapePrototype::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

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
}

namespace Physics {
class BoxShapePrototype : public Physics::ShapePrototype {
public:
    virtual ~BoxShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    virtual void Clone();
};
}

// FUNCTION: 0x0052D490
void Physics::BoxShapePrototype::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0xf0;
    *extra = 0;
}
