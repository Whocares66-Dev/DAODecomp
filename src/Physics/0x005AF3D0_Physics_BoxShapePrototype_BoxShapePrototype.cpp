namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
    Vec4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int kind, const Vec4f& a, const Vec4f& b);
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
};

class BoxShapePrototype : public Physics::ShapePrototype {
public:
    BoxShapePrototype();
    virtual ~BoxShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    virtual void Clone();
    int pad4[(0xe0 - 4) / 4];
    float unkE0;
    float unkE4;
    float unkE8;
};
}

// FUNCTION: 0x005AF3D0
Physics::BoxShapePrototype::BoxShapePrototype()
    : Physics::ShapePrototype(2, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    this->unkE0 = 1.0f;
    this->unkE4 = 1.0f;
    this->unkE8 = 1.0f;
}
