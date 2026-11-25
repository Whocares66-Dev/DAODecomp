#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsActor.h"

// FUNCTION: 0x00821080
Physics::PhysicsActor* Physics::PhysicsScene::CreateActor(RigidBodyPrototype* prototype)
{
    PhysicsActor* actor = new PhysicsActor(0, (int)nxScene->userData);
    actor->Create(prototype, 0, 0, 1);
    return actor;
}