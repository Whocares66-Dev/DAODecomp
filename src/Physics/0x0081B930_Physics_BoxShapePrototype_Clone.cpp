#include <xmmintrin.h>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int kind, float* a, float* b);
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void CopyCommonFieldsTo(void* dest);
};
}

__declspec(align(16)) struct Vec4T {
    float x, y, z, w;
};

struct Vec3T {
    float x, y, z;
    int w;
    Vec3T(float a, float b, float c) : x(a), y(b), z(c) {}
    float* p() { return &x; }
};

namespace Physics {
class BoxShapePrototype : public Physics::ShapePrototype {
public:
    BoxShapePrototype(float* src);
    virtual ~BoxShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    virtual BoxShapePrototype* Clone();
    int pad4[(0xe0 - 4) / 4];
    Vec4T vec0E0;
};
}

// FUNCTION: 0x0081B930
Physics::BoxShapePrototype* Physics::BoxShapePrototype::Clone()
{
    BoxShapePrototype* dest = new BoxShapePrototype(Vec3T(0.0f, 0.0f, 0.0f).p());
    CopyCommonFieldsTo(dest);
    *(__m128*)&dest->vec0E0 = *(__m128*)&this->vec0E0;
    return dest;
}
