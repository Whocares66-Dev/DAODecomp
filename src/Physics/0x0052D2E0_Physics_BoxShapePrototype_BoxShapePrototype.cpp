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
    ShapePrototype(int kind, float* a, float* b);
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};

class BoxShapePrototype : public Physics::ShapePrototype {
public:
    BoxShapePrototype(float* src);
    virtual ~BoxShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    virtual void Clone();
    int pad4[(0xe0 - 4) / 4];
    float unkE0;
    float unkE4;
    float unkE8;
};
}

__declspec(align(16)) struct Vec4T {
    float x, y, z, w;
    Vec4T(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    float* p() { return &x; }
};

// FUNCTION: 0x0052D2E0
Physics::BoxShapePrototype::BoxShapePrototype(float* src)
    : Physics::ShapePrototype(2, Vec4T(0.0f, 0.0f, 0.0f, 1.0f).p(), Vec4T(0.0f, 0.0f, 0.0f, 1.0f).p())
{
    unkE0 = src[0];
    unkE4 = src[1];
    unkE8 = src[2];
}
