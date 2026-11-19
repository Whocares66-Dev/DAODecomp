namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int kind, const Vec4& a, const Vec4& b);
    virtual void Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
};

class ConvexShapePrototype : public Physics::ShapePrototype {
public:
    ConvexShapePrototype();
    virtual ~ConvexShapePrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Clone();
    void* ScalarDeletingDestructor(unsigned int flags);
    int pad0[(0xe0 - 4) / 4];
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    int unkFC;
    int unk100;
};

// FUNCTION: 0x0081B600
ConvexShapePrototype::ConvexShapePrototype()
    : ShapePrototype(4, Vec4(0.0f, 0.0f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 1.0f))
{
    this->unkE0 = 0;
    this->unkE4 = 0;
    this->unkE8 = 0;
    this->unkEC = 0;
    this->unkF0 = 0;
    this->unkF4 = 0;
    this->unkF8 = 0;
    this->unkFC = 0;
    this->unk100 = 0;
}
}
