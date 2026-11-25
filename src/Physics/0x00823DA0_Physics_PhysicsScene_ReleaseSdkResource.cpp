#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"

// FUNCTION: 0x00823DA0
void Physics::PhysicsScene::ReleaseSdkResource(NxTriangleMesh* triangleMesh)
{
    // the exe keeps a copy in a register; RemoveValue gets the argument's address
    NxTriangleMesh* mesh = triangleMesh;
    if (mesh != 0) {
        loadedMeshes.RemoveValue(triangleMesh);
        nxScene->getPhysicsSDK().releaseTriangleMesh(*mesh);
    }
}