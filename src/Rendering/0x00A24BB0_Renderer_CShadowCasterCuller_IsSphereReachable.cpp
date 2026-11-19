#include <xmmintrin.h>

namespace Renderer {

struct Vec3f {
    float x, y, z;
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

class ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~ICuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    int pad0[(0x20 - 4) / 4];
};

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
    virtual void TestSphere();
    bool TestSphere(float* center, float radius);
    int pad1[(0x290 - 0x20) / 4];
};

class CShadowCasterCuller : public IGenericMeshFrustumCuller {
public:
    CShadowCasterCuller();
    virtual void SetCamera();
    virtual ~CShadowCasterCuller();
    virtual void TestNode();
    virtual void TestObject();
    bool IsSphereReachable(float* center, float radius);
    bool SweepSphereAgainstPlane(float* a, float* b, int plane, float* center, float radius);
    Vec3f sunDirection;
    int pad2;
    unsigned long long terrainCategoryMask;
    float sweepLimit;
    float rangeSquared;
    Vec4f anchor;
};

}

// FUNCTION: 0x00A24BB0
bool Renderer::CShadowCasterCuller::IsSphereReachable(float* center, float radius)
{
    __declspec(align(16)) Vec4f d;
    __m128 a = _mm_load_ps(&anchor.x);
    __m128 c = _mm_load_ps(center);
    __m128 r = _mm_sub_ps(c, a);
    _mm_store_ps(&d.x, r);
    float dist = (d.y * d.y + d.x * d.x) + d.z * d.z;
    if (!(dist > rangeSquared)) {
        if (!IGenericMeshFrustumCuller::TestSphere(center, radius)) {
        int plane = 0;
        Vec3f p;
        p.x = 0.0f;
        p.y = 0.0f;
        p.z = 0.0f;
        do {
            float t18;
            float t14;
            if (SweepSphereAgainstPlane(&t18, &t14, plane, center, radius)) {
                float t = -1.0f;
                if (t18 >= 0.0f && t18 < sweepLimit) {
                    t = t18;
                }
                if (t14 >= 0.0f && t14 < sweepLimit) {
                    t = t14;
                }
                if (t >= 0.0f) {
                    p.x = sunDirection.x * t + center[0];
                    p.y = sunDirection.y * t + center[1];
                    p.z = t * sunDirection.z + center[2];
                    float r2 = radius * 1.100000023841858;
                    if (IGenericMeshFrustumCuller::TestSphere((float*)&p, r2)) {
                        return true;
                    }
                }
            }
            plane = plane + 1;
        } while (plane < 6);
        }
        else {
            return true;
        }
    }
    return false;
}
