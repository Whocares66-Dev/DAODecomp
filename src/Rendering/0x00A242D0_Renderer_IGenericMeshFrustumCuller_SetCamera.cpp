#include <math.h>
#include <xmmintrin.h>

namespace Math {
class AABB {
public:
    virtual ~AABB();
    int pad0[(0x110 - 4) / 4];
    float f130, f134;
    float f138;
    int pad13c;
    float f140, f144, f148;
    int pad14c;
    float f150, f154, f158;
    int pad15c;
    void UpdateCenter();
};

class Plane {
public:
    Plane();
    ~Plane();
    float pad[8];
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Renderer {
class ICameraInternal;
__declspec(align(16)) struct Vec4f {
    float x, y, z;
    int pad;
};

class ICuller {
public:
    __forceinline ICuller(int k) {
        Math::AABB* vol = (Math::AABB*)volumeRaw;
        kind = k;
        flagsMask = 0;
        vol->f130 = 0.0;
        vol->f134 = 0.0;
        new (vol) Math::AABB();
        vol->f138 = 0.0;
        vol->f140 = 0.0;
        vol->f144 = 0.0;
        vol->f148 = 0.0;
        vol->f150 = 0.0;
        vol->f154 = 0.0;
        vol->f158 = 0.0;
    }
    virtual void SetCamera();
    virtual void vf04();
    virtual ~ICuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    int pad04[3];
    int kind;
    unsigned int flagsMask;
    int pad18[2];
    int volumeRaw[0x140 / 4];
};

class IGenericMeshFrustumCuller : public ICuller {
public:
    IGenericMeshFrustumCuller(int kind);
    virtual void SetCamera(ICameraInternal* camera);
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    Math::Plane frustumPlanes[6];
    bool isPerspective;
    int pad224[3];
    Vec4f cameraPosition;
    Vec4f cameraForward;
    Vec4f cameraRight;
    Vec4f cameraUp;
    float tanSideWide;
    float tanSideHigh;
    float secSideWide;
    float secSideHigh;
    float nearDistance;
    float farDistance;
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

// FUNCTION: 0x00A242D0
void Renderer::IGenericMeshFrustumCuller::SetCamera(ICameraInternal* camera)
{
    isPerspective = camera->IsPerspective();
    if (isPerspective) {
        camera->GetPosition(&cameraPosition);
        Vec4f* fwd = &cameraForward;
        camera->GetForward(fwd);
        camera->GetRight(&cameraRight);
        struct { float unused, halfFov, aspect; volatile float temp; __m128 up; } v;
        v.up.m128_f32[0] = cameraRight.y * fwd->z - cameraRight.z * fwd->y;
        double fx = ((volatile Vec4f*)fwd)->x;
        v.up.m128_f32[1] = fx * cameraRight.z - cameraRight.x * fwd->z;
        v.up.m128_f32[2] = cameraRight.x * fwd->y - fwd->x * cameraRight.y;
        *(__m128*)&cameraUp = v.up;
        v.halfFov = (float)(camera->GetFieldOfView() * 0.5);
        v.aspect = camera->GetAspectRatio();
        v.temp = cos((double)v.halfFov);
        secSideHigh = 1.0 / v.temp;
        v.temp = v.aspect * v.halfFov;
        v.temp = cos((double)v.temp);
        secSideWide = 1.0 / v.temp;
        v.temp = tan((double)v.halfFov);
        v.temp = v.temp;
        double tanH = v.temp;
        tanSideHigh = tanH;
        tanSideWide = tanH * v.aspect;
        nearDistance = camera->GetNear();
        farDistance = camera->GetFar();
    }
    camera->GetFrustumPlanes(frustumPlanes);
    Math::AABB* vol = (Math::AABB*)volumeRaw;
    vol->f130 = 9.999999944957273e+32f;
    vol->f134 = 9.999999944957273e+32f;
    vol->f138 = 9.999999944957273e+32f;
    vol->UpdateCenter();
    vol->f140 = -9.999999944957273e+32f;
    vol->f144 = -9.999999944957273e+32f;
    vol->f148 = -9.999999944957273e+32f;
    vol->UpdateCenter();
}
