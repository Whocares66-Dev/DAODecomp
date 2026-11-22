#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Select the SDK header instead of the repository stand-in.
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/pfiles/nvidia corporation/nvidia physx sdk/v2.8.1/sdks/foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <xmmintrin.h>
#include <math.h>
#include <float.h>

__declspec(align(16)) struct Vec4A { float x, y, z, w; };
struct Vec3F { float x, y, z; };

class Vector3 {
public:
    static void* DivideScalar(void* out, void* v, float s);
};

namespace Physics {
float* __cdecl ToNxVec3(float* dst, const float* src);

class RaycastReportClosest : public NxUserRaycastReport {
public:
    RaycastReportClosest(int o, unsigned a, unsigned b, float d) : owner(o), unk8(a), unkC(b), unk10(0), dist(d), maxDist(FLT_MAX) {}
    virtual bool onHit(const NxRaycastHit&);
    int owner;
    unsigned unk8;
    unsigned unkC;
    int unk10;
    float dist;
    float maxDist;
};

class PhysicsScene {
public:
    virtual void Step();
    virtual ~PhysicsScene();
    virtual void CreatePhysicsObject();
    virtual class PhysicsTrigger* CreateTrigger(int a, int b);
    virtual void CreateController();
    virtual void RaycastClosestSegment();
    virtual bool RaycastClosestSegmentMasked(int p1, const float* start, const float* end, unsigned p4, unsigned p5, bool masked);
    virtual void RaycastAllSegment();
    virtual void RaycastClosestRay();
    virtual void RaycastAllRay();
    virtual void RaycastAnySegment();
    virtual void RaycastAnyRay();
    virtual void RaycastActor();
    virtual void OverlapSphere();
    virtual void OverlapCapsule();
    virtual void OverlapBox();
    virtual void SweepCapsule();
    virtual void SweepBox();
    virtual void CreateMaterial();
    virtual void ReleaseMaterial();
    virtual void ReleaseMaterialAndPrototype();
    virtual void ReleaseAllMaterials();
    virtual void EnableSimulation();
    virtual void DisableSimulation();
    virtual bool IsSimulationEnabled();
    virtual void Pause();
    virtual void Resume();
    virtual void SetTriggerReport();
    virtual bool vfunction28();
    virtual void vfunction29(bool value);
    virtual void SetMuteActorPoseErrors(bool value);
    virtual void GetPromoteStaticToKinematic();
    virtual void SetPromoteStaticToKinematic(bool value);
    virtual void GetContacts();
    virtual void GetFilteredContacts(void* out);
    virtual void LoadEnvStatPhys();
    virtual void SaveStaticPhysics();
    virtual void LoadStaticPhysics();
    virtual bool IsStaticPhysicsLoaded();
    char pad0[0x20];
    NxScene* unk24;
    void PushFilter(bool a, NxGroupsMask* b, NxGroupsMask* c);
    void PushFilterOps(int a, int b, int c);
    void PopFilterOps();
    void PopFilter();
};
}

// FUNCTION: 0x0082E1C0
namespace Physics {
bool PhysicsScene::RaycastClosestSegmentMasked(int p1, const float* start, const float* end, unsigned p4, unsigned p5, bool masked)
{
    Multithreading::ScopedLock lock(&pad0, false);
    lock.Lock(-1);
    Vec4A d;
    __m128 a = *(const __m128*)start;
    *(__m128*)&d = _mm_sub_ps(*(const __m128*)end, a);
    float len2 = (d.x * d.x + d.y * d.y) + d.z * d.z;
    if (len2 <= 1e-6f) {
        return false;
    }
    {
        float len = sqrtf(len2);
        if (len <= 1e-6f) {
            return false;
        }
        {
            Vec4A nd;
            Vec3F dn;
            Vec3F og;
            float* pn = ToNxVec3((float*)&dn, (const float*)Vector3::DivideScalar(&nd, &d, len));
            float* po = ToNxVec3((float*)&og, start);
            NxRay ray;
            ray.orig.x = po[0];
            ray.orig.y = po[1];
            ray.orig.z = po[2];
            ray.dir.x = pn[0];
            ray.dir.y = pn[1];
            ray.dir.z = pn[2];
            NxGroupsMask f;
            f.bits0 = p4;
            f.bits1 = 0;
            f.bits2 = 0;
            f.bits3 = 0;
            RaycastReportClosest rep(p1, p4, p5, len);
            PushFilter(1, &f, &f);
            PushFilterOps(0, 0, 0);
            unsigned hit;
            if (masked) {
                hit = unk24->raycastAllBounds(ray, rep, NX_ALL_SHAPES, 0xffffffff, len, 0xffffffff, &f);
            } else {
                hit = unk24->raycastAllShapes(ray, rep, NX_ALL_SHAPES, 0xffffffff, len, 0xffffffff, &f);
            }
            PopFilterOps();
            PopFilter();
            return hit > 0;
        }
    }
    return false;
}
}
