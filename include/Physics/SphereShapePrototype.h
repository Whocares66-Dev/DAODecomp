#pragma once
#include <windows.h>
struct Vec4;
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
    ShapePrototype(int a, const Vec4& b, const Vec4& c);
    virtual void* Clone();
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int* size, int* other);
    void CopyCommonFieldsTo(void* dest);
    int pad0[0x37];
};
class SphereShapePrototype : public ShapePrototype {
public:
    SphereShapePrototype(float radius);
    SphereShapePrototype();
    virtual ~SphereShapePrototype() {}
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* Clone();
    SphereShapePrototype* ScalarDelete(unsigned int flags);
    union { float radius; float unkE0; };
    int unkE4[2];
    int unkEC;
};
}

