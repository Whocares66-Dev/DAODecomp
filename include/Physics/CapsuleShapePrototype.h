#pragma once

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
}

class Vec4f {
public:
    float x, y, z, w;
    Vec4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
class Quaternion;

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int kind, const Vec4f& pos, const Quaternion& rot);
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int*, int*);
    virtual ShapePrototype* Clone();
    void CopyCommonFieldsTo(void* dest);
    int pad0[55];
};

class CapsuleShapePrototype : public ShapePrototype {
public:
    CapsuleShapePrototype();
    CapsuleShapePrototype(float radius, float height);
    virtual ~CapsuleShapePrototype();
    virtual void GetMemoryFootprint(int*, int*);
    virtual CapsuleShapePrototype* Clone();
    static float s_capsuleAxisRotation;
    float field_0xE0;
    float field_0xE4;
    char pad1[8];
};
}
