#pragma once
#include "Math/Plane.h"
#include <math.h>
#include <xmmintrin.h>
__declspec(align(16)) struct Vec3 { float x,y,z,w; };
class IObjectStandIn {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual bool vf1C(Vec3*, float*);
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual unsigned int vfA0(); virtual unsigned int vfA4();
};
class IRenderable;
namespace std { template<class T> class vector { public: int _Myproxy; T* _Myfirst; T* _Mylast; T* _Myend; void push_back(const T&); }; }
namespace Math {
class CollisionObject { public:
    CollisionObject() : x(0), y(0) {}
    virtual ~CollisionObject() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool FUN_004D31C0(void* from, void* to, void* hit, void* params, void* extra) = 0;
    virtual void SetMatrixA(void*);
    virtual void SetMatrixB(void*);
    int pad0[(0x110 - 4) / 4];
    union { float f130; float x; }; union { float f134; float y; }; union { float f138; float z; }; int pad13c;
    union { float f140; float a; }; union { float f144; float b; }; union { float f148; float c; }; int pad14c;
    union { float f150; float d; }; union { float f154; float e; }; union { float f158; float f; }; int pad15c;
};
// The address library names 0x004D31C0 Math::CollisionObject::IntersectSegment.
// CollisionObject's corresponding slot is pure virtual (0x008E17D6), so
// Use the concrete slot address until ownership of IntersectSegment is resolved.
class AABB : public CollisionObject { public:
    virtual ~AABB() {}
    virtual void vf0C();
    virtual bool FUN_004D31C0(void* from, void* to, void* hit, void* params, void* extra);
    AABB() { z=0; a=0; b=0; c=0; d=0; e=0; f=0; }
    void UpdateCenter();
};
}
namespace Renderer {
class ICameraInternal;
__declspec(align(16)) struct Vec4f { float x,y,z; int pad; };
class ICuller {
public:
    __forceinline ICuller(int k) : kind(k), flagsMask(0), volume() {}
    virtual void SetCamera(ICameraInternal*) = 0; virtual void vf04() = 0; virtual ~ICuller() {}
    virtual void FilterNodes(std::vector<unsigned int>*, std::vector<unsigned int>*) = 0; virtual void FilterObjects(std::vector<unsigned int>*, std::vector<unsigned int>*) = 0;
    virtual bool TestNode(IRenderable*) = 0; virtual bool TestObject(IObjectStandIn*) = 0; virtual bool TestSphere(float*, float) = 0;
    int pad04[3]; int kind; unsigned int flagsMask; int pad18[2]; Math::AABB volume;
};
class IGenericMeshFrustumCuller : public ICuller {
public:
    IGenericMeshFrustumCuller(int kind);
    virtual void SetCamera(ICameraInternal*); virtual void vf04(); virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes(std::vector<unsigned int>*, std::vector<unsigned int>*); virtual void FilterObjects(std::vector<unsigned int>*, std::vector<unsigned int>*);
    virtual bool TestNode(IRenderable*); virtual bool TestObject(IObjectStandIn*); virtual bool TestSphere(float*, float);
    bool MatchesCategory(IObjectStandIn*);
    Math::Plane frustumPlanes[6]; bool isPerspective; int pad224[3]; Vec4f cameraPosition, cameraForward, cameraRight, cameraUp;
    float tanSideWide, tanSideHigh, secSideWide, secSideHigh, nearDistance, farDistance;
};
}

namespace Renderer {
class ICameraInternal {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual float GetAspectRatio();
    virtual void vf20(); virtual void vf24(); virtual void vf28();
    virtual void GetForward(Renderer::Vec4f* out);
    virtual void vf30();
    virtual void GetRight(Renderer::Vec4f* out);
    virtual void GetPosition(Renderer::Vec4f* out);
    virtual void vf3C();
    virtual float GetFar();
    virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void GetFrustumPlanes(Math::Plane* planes);
    virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64();
    virtual void vf68(); virtual void vf6C();
    virtual bool vf70();
    virtual bool IsPerspective();
    virtual void vf78(); virtual void vf7C();
    virtual void vf80();
    virtual float GetFieldOfView();
    virtual void vf88(); virtual void vf8C();
    virtual void vf90();
    virtual float GetNear();
};

}


__declspec(align(16)) struct Matrix { float a0,a1,a2,a3,b0,b1,b2,b3,c0,c1,c2,c3,d0,d1,d2,d3; };
struct Four { float x,y,z,w; };

namespace Math {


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
