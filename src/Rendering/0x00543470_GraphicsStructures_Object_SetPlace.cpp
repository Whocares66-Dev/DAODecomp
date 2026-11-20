#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace Physics {
class PhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void SetPosition(const void* position);
};
}

namespace GraphicsStructures {
class Object {
public:
    void SetPlace(const void* place);
private:
    int pad0[0xE4 / 4];
    bool placeChanged;
    bool transformsPending;
    char pad1[0xF8 - 0xE6];
    Math::Vector4f place;
    Math::Vector4f lastPlace;
    int pad2[(0x1B4 - 0x118) / 4];
    Physics::PhysicsObject* physicsObject;
};
}

namespace {
__declspec(align(16)) struct AlignedVec3 {
    float x;
    float y;
    float z;
};
}

static __forceinline void Homog(const Math::Vector4f& v, AlignedVec3& out)
{
    float inv = (v.w != 0.0f) ? 1.0f / v.w : 1.0f;
    out.x = inv * v.x;
    out.y = v.y * inv;
    out.z = inv * v.z;
}

// FUNCTION: 0x00543470
void GraphicsStructures::Object::SetPlace(const void* placeArg)
{
    const Math::Vector4f* src = (const Math::Vector4f*)placeArg;
    if (&place != src) {
        place = *src;
    }
    placeChanged = true;
    transformsPending = true;
    if (physicsObject != 0) {
        AlignedVec3 t;
        Homog(lastPlace, t);
        AlignedVec3 u;
        Homog(*src, u);
        _mm_store_ps((float*)&t, _mm_sub_ps(_mm_load_ps((float*)&u), _mm_load_ps((float*)&t)));
        Physics::PhysicsObject* phys = physicsObject;
        phys->SetPosition(&t);
    }
    if (&lastPlace != &place) {
        int* dst = (int*)&lastPlace;
        const int* srcInt = (const int*)&place;
        dst[0] = srcInt[0];
        dst[1] = srcInt[1];
        dst[2] = srcInt[2];
        dst[3] = srcInt[3];
    }
}
