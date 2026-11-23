#define Vector4f AABBBoundsVector4f
#include "Math/AABB.h"
#undef Vector4f
// Candidate for 0x0055AD80 GraphicsStructures::ObjectNodeMesh::BakeWorldPlacement.

#include <new>
#include <intrin.h>
#include <xmmintrin.h>
void* operator_new(unsigned int size);


namespace Math {
struct Vector4f { float x,y,z,w; Vector4f() : x(0.0f),y(0.0f),z(0.0f) {} explicit Vector4f(int) {} };
class __declspec(align(16)) Sphere { public:
    virtual ~Sphere() {}
    Sphere();
    int unk4,unk8,unkC;
    Vector4f center;
    float radius;
    Sphere(const void* c, float r) : center(0) {
        center.x=((const float*)c)[0]; center.y=((const float*)c)[1]; center.z=((const float*)c)[2]; radius=r;
    }
};
class Matrix4x4f { public: static float* __cdecl MultiplyVector4(float*,float*,float*); };
struct __declspec(align(16)) Vec { float x,y,z,w; Vec() : x(0.0f),y(0.0f),z(0.0f) {} };

}
namespace Graphics {
class IRenderableNode { public: virtual void GetPrimitiveCount(); virtual void GetVertexCount(); virtual float* GetWorldMatrix(); };
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    __forceinline int Size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { T* data = first; if (i < (unsigned)(data == 0 ? 0 : last-data)) { _ReadWriteBarrier(); return data[i]; } return s_default; }
};
}

namespace GraphicsStructures {
class ObjectNode;
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode();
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
    virtual void GetBounds(void* sphere, void* aabb);

    int pad0[3];
    ECBase::ECDynArray<ObjectNode*> children;
    int pad1[(0x164 - 0x1c) / 4];
    Math::Sphere* boundSphere164;
    char pad2[0x179 - 0x168];
    unsigned char baked179;
    char pad3[0x180 - 0x17a];
    Graphics::IRenderableNode sub180;
};

class ObjectNodeMesh : public ObjectNode {
public:
    virtual void BakeWorldPlacement();
};
}

// FUNCTION: 0x0055AD80
void GraphicsStructures::ObjectNodeMesh::BakeWorldPlacement()
{
    Math::Sphere sphere;
    Math::Sphere* sph = &sphere;
    Math::AABB box;
    struct V { float x,y,z,w; };
    V res;
    V out;
    V v;
    res.x = 0.0f;
    res.y = 0.0f;
    res.z = 0.0f;
    res.w = 1.0f;

    this->GetBounds(sph, &box);
    float* m = sub180.GetWorldMatrix();
    v.x = sph->center.x;
    v.y = sph->center.y;
    v.z = sph->center.z;
    v.w = 1.0f;
    float* p = Math::Matrix4x4f::MultiplyVector4(&out.x, m, &v.x);
    if (&res.x != p) { res = *(V*)p; }
    float inv;
    if (res.w != 0.0f) {
        inv = 1.0f / res.w;
    } else {
        inv = 1.0f;
    }
    Math::Sphere* oldSphere = boundSphere164;
    v.x = inv * res.x;
    v.y = (volatile float&)res.y * inv;
    v.z = inv * res.z;

    if (oldSphere != 0) {
        delete oldSphere;
        boundSphere164 = 0;
    }
    void* mem = operator_new(0x30);
    Math::Sphere* ns;
    if (mem != 0) {
        ns = (Math::Sphere*)mem;
        ns->Math::Sphere::Sphere(&v, sph->radius);
    } else {
        ns = 0;
    }
    boundSphere164 = ns;

    int count = children.Size();
    for (int i = 0; i < count; ++i) {
        children[i]->BakeWorldPlacement();
    }
    baked179 = 1;
}



inline Math::CollisionObject::~CollisionObject() {}
