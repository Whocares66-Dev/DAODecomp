#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <intrin.h>
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
NxMat34* __cdecl ToNxMat34(NxMat34* out, const float* matrix);  // 0x00837AE0
}

// FUNCTION: 0x0081E860
void Physics::PhysicsActor::SetGlobalPose(const float* pose)
{
    NxMat34 buffer(false);
    unsigned i = 0;
    while (i < nxActors.size()) {
        if (scene->simulationEnabled) {
            NxActor** p = &nxActors[i];
            NxMat34* m = ToNxMat34(&buffer, pose);
            PhysicsScene* s = ((PhysicsScene* volatile&)scene);
            _ReadWriteBarrier();
            s->MoveActorGlobalPose(*p, *m);
            ++i;
        } else {
            NxActor** p = &nxActors[i];
            NxMat34* m = ToNxMat34(&buffer, pose);
            PhysicsScene* s = ((PhysicsScene* volatile&)scene);
            _ReadWriteBarrier();
            s->SetActorGlobalPose(*p, *m);
            ++i;
        }
    }
}