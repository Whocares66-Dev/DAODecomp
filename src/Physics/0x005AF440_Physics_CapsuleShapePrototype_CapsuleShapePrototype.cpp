namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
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
    virtual void GetMemoryFootprint(int* size, int* other);
    virtual ShapePrototype* Clone();
    int pad0[55];
};

class CapsuleShapePrototype : public Physics::ShapePrototype {
public:
    CapsuleShapePrototype();
    virtual ~CapsuleShapePrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual CapsuleShapePrototype* Clone();
    static float s_capsuleAxisRotation;
    float field_0xE0;
    float field_0xE4;
};
}

// FUNCTION: 0x005AF440
Physics::CapsuleShapePrototype::CapsuleShapePrototype()
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, 1.5f, 1.0f),
                     *Quaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation))
{
    field_0xE0 = 1.0f;
    field_0xE4 = 1.0f;
}
