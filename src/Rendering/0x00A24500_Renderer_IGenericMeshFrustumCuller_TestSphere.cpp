#include "Renderer/ICuller.h"
#include <xmmintrin.h>
#include <math.h>
namespace Math { class Plane { public: float pad[8]; }; }
namespace Renderer {
struct Vec4f { float x, y, z; int pad; };
class IGenericMeshFrustumCuller : public ICuller {
public:
    IGenericMeshFrustumCuller(int kind);
    virtual void SetCamera();
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual bool TestSphere(float* center, float radius);
    int pad24[(0x160 - sizeof(ICuller)) / 4];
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

__forceinline float Dot(const Renderer::Vec4f& a, const Renderer::Vec4f& b) { return a.z*b.z + (a.x*b.x + a.y*b.y); }

// FUNCTION: 0x00A24500
bool Renderer::IGenericMeshFrustumCuller::TestSphere(float* center, float radius)
{
    if (isPerspective) {
        __declspec(align(16)) struct Quad { float x, y, z, w; } dq;
        *(__m128*)&dq = _mm_sub_ps(*(__m128*)center, *(__m128*)&cameraPosition.x);
        float fwd = cameraForward.z * dq.z + (cameraForward.x * dq.x + cameraForward.y * dq.y);
        if (fwd > radius + farDistance || fwd < nearDistance - radius)
            return false;
        float r = cameraRight.y * dq.y + cameraRight.x * dq.x + cameraRight.z * dq.z;
        r = fabsf(r);
        if (r > (float)(tanSideWide * fwd) + (float)(secSideWide * radius))
            return false;
        float u = fabsf(cameraUp.y * dq.y + cameraUp.x * dq.x + cameraUp.z * dq.z);
        if (u > (float)(tanSideHigh * fwd) + (float)(secSideHigh * radius))
            return false;
    } else {
        unsigned int i = 0;
        float* p = frustumPlanes[0].pad + 6;
        do {
            float v = Dot(*(Renderer::Vec4f*)(p-2), *(Renderer::Vec4f*)center) + p[1];
            if (v <= -radius)
                return false;
            i = i + 1;
            p = p + 8;
        } while (i < 6);
    }
    return true;
}

