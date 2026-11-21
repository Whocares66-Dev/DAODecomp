#include <math.h>
#include <xmmintrin.h>

namespace Physics {
class PhysicsObject {
public:
    int unk0;
};
}

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
namespace Matrix4x4f {
float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
void* __cdecl FromQuaternionTranslationScale(void* out, void* q, void* translation, void* scale);
}
}

// 64-byte matrix storage (4 rows), written by FromQuaternionTranslationScale.
struct Mat4Storage {
    Math::Vector4f r0;
    Math::Vector4f r1;
    Math::Vector4f r2;
    Math::Vector4f r3;
};

namespace GraphicsStructures {
class ObjectNode {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void BakeWorldPlacement();
};

class Renderable {
public:
    virtual void UpdateTransforms(int a);
};

// this = the IBaseObject sub-object (Object + 8); offsets are relative to it.
class Object {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void SetFlagBits(unsigned int bits);
    virtual void ClearFlagBits(unsigned int bits);
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void BakeStatic();
private:
    int pad0[(0x50 - 4) / 4];
    ObjectNode* rootNode;
    float scale;
    int pad1[(0xE4 - 0x58) / 4];
    bool placeChanged;
    bool transformsPending;
    char pad2[0xF8 - 0xE6];
    Math::Vector4f place;
    char pad3[0x118 - 0x108];
    Math::Vector4f orientation;
    char pad4[0x138 - 0x128];
    Math::Vector4f boundsMin;
    Math::Vector4f boundsMax;
    char pad5[0x1A8 - 0x158];
    Physics::PhysicsObject* physicsObject_1B0;
    Physics::PhysicsObject* physicsObject_1B4;
    char pad6[0x2A8 - 0x1B0];
    Math::Vector4f boundingSphereCenter;
    float boundingSphereRadius;
};
}

// FUNCTION: 0x00545E30
void GraphicsStructures::Object::BakeStatic()
{
    Mat4Storage mat;
    Math::Vector4f pos;
    Math::Vector4f sc;
    Math::Vector4f c;
    __declspec(align(16)) Math::Vector4f diff;
    float len;
    int count = physicsObject_1B0 == 0 ? 0 : physicsObject_1B4 - physicsObject_1B0;
    if (count == 0) {
        ClearFlagBits(0x40);
        placeChanged = true;
        transformsPending = true;
        ((Renderable*)((char*)this - 4))->UpdateTransforms(0);
        rootNode->BakeWorldPlacement();
        SetFlagBits(0x40);
        _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&boundsMax.x), _mm_load_ps(&boundsMin.x)));
        len = sqrtf((diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z);
        pos.x = place.x;
        pos.y = place.y;
        pos.z = place.z;
        sc.x = scale;
        sc.y = scale;
        sc.z = scale;
        Math::Matrix4x4f::FromQuaternionTranslationScale(&mat, &orientation, &pos, &sc);
        c.x = (diff.x / 2.0) + boundsMin.x;
        c.y = (diff.y / 2.0) + boundsMin.y;
        c.z = (diff.z / 2.0) + boundsMin.z;
        c.w = 1.0f;
        float* r = Math::Matrix4x4f::MultiplyVector4(&diff.x, &mat.r0.x, &c.x);
        if (&boundingSphereCenter != (Math::Vector4f*)r) {
            boundingSphereCenter = *(Math::Vector4f*)r;
        }
        boundingSphereRadius = (float)(len * 0.5);
        SetFlagBits(0x20000);
    }
}
