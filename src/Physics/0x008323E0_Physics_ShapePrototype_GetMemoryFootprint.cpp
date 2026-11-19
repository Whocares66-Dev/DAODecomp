// Candidate for 0x008323E0 Physics::ShapePrototype::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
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

// FUNCTION: 0x008323E0
void Physics::ShapePrototype::GetMemoryFootprint(unsigned int* size, unsigned int* other)
{
    *size = 0xe0;
    *other = 0;
}
