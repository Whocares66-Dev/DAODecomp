#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
void __cdecl DestroyActorUserRecord(NxActor* actor);  // 0x0081C8E0
void __cdecl DestroyShapeUserRecord(NxShape* shape);  // 0x0081C940
}

// FUNCTION: 0x0081EAA0
void Physics::PhysicsActor::ReleaseNxActorAt(unsigned int index) {
    NxActor* actor = nxActors[index];
    if (actor != 0) {
        if (actor->userData != 0) {
            DestroyActorUserRecord(actor);
            actor->userData = 0;
        }
        unsigned int count = actor->getNbShapes();
        NxShape* const* shapes = actor->getShapes();
        for (unsigned int i = 0; i < count; i++) {
            DestroyShapeUserRecord(shapes[i]);
        }
        for (unsigned int j = 0; j < count; j++) {
            const char* shapeName = shapes[j]->getName();
            shapes[j]->setName(0);
            ::operator delete((void*)shapeName);
        }
        const char* actorName = actor->getName();
        actor->setName(0);
        ::operator delete((void*)actorName);
        PhysicsScene* s = scene;
        if (s != 0) {
            s->nxScene->releaseActor(*actor);
        }
        nxActors.RemoveAt(index);
    }
}