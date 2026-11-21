#pragma once
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
    Vec4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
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
    ShapePrototype(int kind, const Vec4f& a, const Vec4f& b);
    virtual ShapePrototype* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void CopyCommonFieldsTo(void* dest);
};
class BoxShapePrototype : public ShapePrototype {
public:
    BoxShapePrototype(float* src);
    BoxShapePrototype();
    virtual ~BoxShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    virtual BoxShapePrototype* Clone();
    int pad4[(0xe0 - 4) / 4];
    union {
        struct { float unkE0, unkE4, unkE8, unkEC; };
        __m128 vec0E0;
    };
};
}
