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
class Axis3 {
public:
    float x, y, z, w;
    Axis3(float a, float b, float c) : x(a), y(b), z(c) {}
};
__declspec(align(16)) class Quaternion {
public:
    float x, y, z, w;
    Quaternion() {}
    Quaternion* FromAxisAngle(const Axis3& axis, float angle);
};
namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    ShapePrototype(int kind, const Vec4f& pos, const Quaternion& rot);
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int*, int*);
    virtual ShapePrototype* Clone();
    int pad0[55];
};
class CapsuleShapePrototype : public ShapePrototype {
public:
    CapsuleShapePrototype(float radius, float height);
    virtual ~CapsuleShapePrototype();
    virtual void GetMemoryFootprint(int*, int*);
    virtual CapsuleShapePrototype* Clone();
    static float s_capsuleAxisRotation;
    float field_0xE0;
    float field_0xE4;
};
}
// FUNCTION: 0x0052D380
Physics::CapsuleShapePrototype::CapsuleShapePrototype(float radius, float height)
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, height * 0.5 + radius, 1.0f),
                     *Quaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation))
{
    field_0xE0 = radius;
    field_0xE4 = height;
}
