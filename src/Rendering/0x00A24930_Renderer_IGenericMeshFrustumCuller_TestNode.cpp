#include <xmmintrin.h>

__declspec(align(16)) struct Vec3 { float x, y, z, w; };
__declspec(align(16)) struct Matrix { float a0,a1,a2,a3,b0,b1,b2,b3,c0,c1,c2,c3,d0,d1,d2,d3; };
struct Four { float x,y,z,w; };

namespace Math {
class AABB {
public:
    virtual ~AABB() {}
    int pad0[(0x110 - 4) / 4];
    float x, y, z; int pad110; float a,b,c; int pad120; float d,e,f; int pad130;
    AABB() : x(0),y(0),z(0),a(0),b(0),c(0),d(0),e(0),f(0) {}
};

__declspec(align(16)) class Sphere {
public:
    Sphere();
    virtual ~Sphere() {}
    float pad0[3];
    float x, y, z;
    float pad1;
    float radius;
};

class Vector4f {
public:
    Vector4f() : x(0), y(0), z(0) {}
    void* NormalizedW(float* source);
    float x, y, z, w;
};
}

namespace Math { class Matrix4x4f { public: static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v); }; }

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    unsigned int GetModelGroupCount();
};

class ObjectNodeCloth {
public:
    void* GetBoundingSphere();
};
}

class IObjectNode {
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
    virtual bool vf84();
    virtual void vf88(Math::Sphere* s, Math::AABB* box);
};

class IRenderable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual float* GetMatrix();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int GetKind();
};

namespace Renderer {
class ICuller {
public:
    virtual void SetCamera() = 0;
    virtual void vf04() = 0;
    virtual ~ICuller();
    virtual void FilterNodes() = 0;
    virtual void FilterObjects() = 0;
    virtual bool TestNode(IRenderable* renderableInterface) = 0;
    virtual void TestObject() = 0;
    virtual bool TestSphere(Vec3* center, float radius) = 0;
    int pad04[(0x20 - 4) / 4];
};

class IGenericMeshFrustumCuller : public ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual bool TestNode(IRenderable* renderableInterface);
    virtual void TestObject();
    virtual bool TestSphere(Vec3* center, float radius);
    int pad1[(0x290 - 0x20) / 4];
};
}

// FUNCTION: 0x00A24930
bool Renderer::IGenericMeshFrustumCuller::TestNode(IRenderable* const renderableInterface)
{
    Math::Vector4f c;
    Four v, out;
    Matrix rows;
    Math::AABB box;
    Math::Sphere sphere;
    int kind = renderableInterface->GetKind();
    if (kind == 1) {
        IRenderable* adjusted = (IRenderable*)((char*)renderableInterface - 0x180);
        IObjectNode* node = (IObjectNode*)adjusted;
        if (node->vf84() != 0) {
            node->vf88(&sphere, &box);
            float* m = ((IRenderable*)((char*)adjusted + 0x180))->GetMatrix();
            *(__m128*)&rows.a0 = *(__m128*)(m + 0); v.x = sphere.x;
            *(__m128*)&rows.b0 = *(__m128*)(m + 4); v.y = sphere.y;
            *(__m128*)&rows.c0 = *(__m128*)(m + 8); v.z = sphere.z; v.w = 1.0f;
            *(__m128*)&rows.d0 = *(__m128*)(m + 12);
            c.NormalizedW(Math::Matrix4x4f::MultiplyVector4((float*)&out, (float*)&rows, (float*)&v));
            return TestSphere((Vec3*)&c, sphere.radius) != 0;
        }
        return true;
    }
    if (kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14)
        return true;
    if (kind == 0xb) {
        if (((GraphicsStructures::SpeedTreeForest*)renderableInterface)->GetModelGroupCount() != 0)
            { float radius = *(float*)((char*)renderableInterface + 0x130); return TestSphere((Vec3*)((char*)renderableInterface + 0x120), radius); }
        return false;
    }
    if (kind == 10) {
        IRenderable* adjusted = (IRenderable*)((char*)renderableInterface - 0x180);
        char* p = (char*)((GraphicsStructures::ObjectNodeCloth*)adjusted)->GetBoundingSphere();
        float radius = *(float*)(p + 0x20);
        if (!TestSphere((Vec3*)(p + 0x10), radius)) {
            *((char*)adjusted + 0x446) = 0; return false;
        }
        *((char*)adjusted + 0x446) = 1; return true;
    }
    return true;
}

