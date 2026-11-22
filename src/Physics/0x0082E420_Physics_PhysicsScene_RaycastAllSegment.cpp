#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Isolate the repository's thin declaration before loading the PhysX SDK.
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
#include <math.h>
#include <xmmintrin.h>

__forceinline void Subtract(__m128& d, const __m128& o, const __m128& e) { d = _mm_sub_ps(e,o); }

struct Locals { Multithreading::ScopedLock lock; NxGroupsMask filter; __forceinline Locals(void* p) : lock(p, false) {} };

class Vector3 {
public:
    static void* __cdecl DivideScalar(void* out, void* v, float s);
};

namespace Physics {
struct Ray6 {
    float ox, oy, oz;
    float dx, dy, dz;
};

class RaycastReportAll : public NxUserRaycastReport {
public:
    RaycastReportAll(int a, float b, int c, int d, const Ray6* e, bool f);
    virtual bool onHit(const NxRaycastHit&);
    int pad[12];
};


float* __cdecl ToNxVec3(float* dst, const float* src);

class PhysicsScene {
public:
    virtual void Step();
    virtual ~PhysicsScene();
    virtual void CreatePhysicsObject();
    virtual class PhysicsTrigger* CreateTrigger(int a, int b);
    virtual void CreateController();
    virtual void RaycastClosestSegment();
    virtual void RaycastClosestSegmentMasked();
    virtual void RaycastAllSegment(int p1, const float* origin, const float* end, unsigned p4, int p5, bool p6);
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
    Multithreading::Mutex mutex;
    NxScene* nxScene;
    void PushFilter(bool a, NxGroupsMask* b, NxGroupsMask* c);
    void PushFilterOps(int a, int b, int c);
    void PopFilterOps();
    void PopFilter();
};
}

// FUNCTION: 0x0082E420
namespace Physics {
void PhysicsScene::RaycastAllSegment(int p1, const float* origin, const float* end, unsigned p4, int p5, bool p6)
{
    const float* b = end;
    const float* a = origin;
    Locals locals(&mutex);
    locals.lock.Lock(-1);
    __declspec(align(16)) float d[4];
    Subtract(*(__m128*)d, *(const __m128*)a, *(const __m128*)b);
    float len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (len2 <= 0.000001f) return;
    {
        float len = sqrtf(len2);
        if (len <= 0.000001f) return;
        {
            struct Buffers { float dir[3]; float org[3]; int scaled[7]; } buffers;
            float* dirp = ToNxVec3(buffers.dir, (float*)Vector3::DivideScalar(buffers.scaled, d, len));
            float* orgp = ToNxVec3(buffers.org, a);
            Ray6 ray;
            ray.ox = orgp[0];
            ray.oy = orgp[1];
            ray.oz = orgp[2];
            ray.dx = dirp[0];
            ray.dy = dirp[1];
            ray.dz = dirp[2];
            NxGroupsMask& filter = locals.filter;
            filter.bits0 = p4;
            filter.bits1 = 0;
            filter.bits2 = 0;
            filter.bits3 = 0;
            RaycastReportAll report(p1, len, p4, p5, &ray, p6);
            PushFilter(1, &filter, &filter);
            PushFilterOps(0, 0, 0);
            nxScene->raycastAllShapes(*(NxRay*)&ray, report, NX_ALL_SHAPES, 0xffffffff, len, 0xffffffff, &filter);
            PopFilterOps();
            PopFilter();
        }
    }
}
}

