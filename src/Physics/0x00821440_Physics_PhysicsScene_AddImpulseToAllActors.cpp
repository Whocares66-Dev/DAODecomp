#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Physics/PhysicsScene.h"
#include "Multithreading/ScopedLock.h"

namespace Physics {
float* __cdecl ToNxVec3(float* dst, const float* src);  // 0x00837A40
}

// FUNCTION: 0x00821440
void Physics::PhysicsScene::AddImpulseToAllActors(float* param_1, float* param_2)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = nxScene->getNbActors();
    NxActor** actors = nxScene->getActors();
    for (unsigned int i = 0; i < count; ++i) {
        float a[3];
        float b[3];
        actors[i]->addForceAtPos(*(NxVec3*)ToNxVec3(b, param_1), *(NxVec3*)ToNxVec3(a, param_2), NX_IMPULSE, true);
    }
}