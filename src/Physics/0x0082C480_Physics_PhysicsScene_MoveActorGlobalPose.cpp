#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Multithreading/ScopedLock.h"
// out of line in the exe (0x0049D170)
template<> void std::vector<Physics::IPhysicsVariableSet*>::push_back(Physics::IPhysicsVariableSet* const& value);

// FUNCTION: 0x0082C480
void Physics::PhysicsScene::MoveActorGlobalPose(NxActor* actor, const NxMat34& pose)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsNxActorVariableSet<NxMat34>* v = s_nxMat34VariableSetPool.Acquire();
    __declspec(align(4)) bool mute = muteActorPoseErrors;
    PhysicsNxActorVariableSet<NxMat34>* tmp;
    v->nxActor = actor;
    v->value = pose;
    v->unk38 = true;
    v->muteErrors = mute;
    tmp = v;
    if (resultsPending == false) {
        v->Apply();
        s_nxMat34VariableSetPool.Release(&tmp);
    } else {
        IPhysicsVariableSet* queued = v;
        variableSets.push_back(queued);
    }
}
