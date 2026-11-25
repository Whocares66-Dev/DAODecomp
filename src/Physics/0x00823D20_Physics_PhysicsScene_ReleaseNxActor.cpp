#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"

namespace Physics {
void __cdecl DestroyShapeUserRecord(NxShape* shape);  // 0x0081C940
void __cdecl DestroyActorUserRecord(NxActor* actor);  // 0x0081C8E0

// FUNCTION: 0x00823D20
void PhysicsScene::ReleaseNxActor(NxActor* nxActor)
{
    // the exe keeps a copy in a register; RemoveValue gets the argument's address
    NxActor* actor = nxActor;
    if (actor != 0) {
        loadedActors.RemoveValue(nxActor);
        unsigned int count = actor->getNbShapes();
        NxShape* const* shapes = actor->getShapes();
        unsigned int i = 0;
        if (count > 0) {
            do {
                DestroyShapeUserRecord(shapes[i]);
                i = i + 1;
            } while (i < count);
        }
        DestroyActorUserRecord(actor);
        nxScene->releaseActor(*actor);
    }
}
}