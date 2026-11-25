#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/RaycastReportRay.h"
#include "Multithreading/ScopedLock.h"

namespace Physics {
float* __cdecl ToNxVec3(float* dst, const float* src);  // 0x00837A40
}

// FUNCTION: 0x0082E830
void Physics::PhysicsScene::RaycastAllRay(void* hits, const float* origin, const float* dir, unsigned mask, int p5)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    float a[3];
    float b[3];
    float* pb = ToNxVec3(a, dir);
    float* po = ToNxVec3(b, origin);
    NxRay ray;
    ray.orig.x = po[0];
    ray.orig.y = po[1];
    ray.orig.z = po[2];
    ray.dir.x = pb[0];
    ray.dir.y = pb[1];
    ray.dir.z = pb[2];
    RaycastReportRay report((int)hits);
    NxGroupsMask groups;
    groups.bits0 = mask;
    groups.bits1 = 0;
    groups.bits2 = 0;
    groups.bits3 = 0;
    PushFilter(1, groups, groups);
    PushFilterOps(0, 0, 0);
    nxScene->raycastAllShapes(ray, report, NX_ALL_SHAPES, 0xffffffff, NX_MAX_F32, 0xffffffff, &groups);
    PopFilterOps();
    PopFilter();
}
