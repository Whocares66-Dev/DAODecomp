#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Math/Vector3.h"
#include "Physics/PhysicsScene.h"
#include "Multithreading/ScopedLock.h"

namespace Physics {
NxVec3 ToNxVec3(const Vector3& v);  // 0x00837A40
}

// FUNCTION: 0x00822540
void Physics::PhysicsScene::AddRadialImpulse(const float* position, float magnitude, float radius)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    NxVec3 center = ToNxVec3(*(const Vector3*)position);
    NxSphere sphere(center, radius);
    static NxShape** s_shapeBuffer = new NxShape*[200];
    unsigned count = nxScene->overlapSphereShapes(sphere, NX_ALL_SHAPES, 200, s_shapeBuffer, 0);
    for (unsigned i = 0; i < count; ++i) {
        NxShape* shape = s_shapeBuffer[i];
        if (shape->getActor().isDynamic() && !shape->getActor().readBodyFlag(NX_BF_KINEMATIC)) {
            NxVec3 p = shape->getGlobalPosition();
            NxVec3 force = p - center;
            force.normalize();
            force = force * magnitude;
            shape->getActor().addForceAtPos(force, center, NX_IMPULSE, true);
        }
    }
}