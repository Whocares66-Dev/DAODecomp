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

// FUNCTION: 0x0082C770
void Physics::PhysicsScene::SetActorGlobalPosition(NxActor* actor, const NxVec3& position)
{
    Multithreading::ScopedLock guard(&mutex, false);
    guard.Lock(-1);
    PhysicsNxActorVariableSet<NxVec3>* set = s_nxVec3VariableSetPool.Acquire();
    bool a = simulationEnabled;
    bool b = muteActorPoseErrors;
    set->nxActor = actor;
    PhysicsNxActorVariableSet<NxVec3>* released = set;
    set->value = position;
    set->unk38 = a;
    set->muteErrors = b;
    if (!resultsPending) {
        set->Apply();
        s_nxVec3VariableSetPool.Release(&released);
    } else {
        IPhysicsVariableSet* queued = set;
        variableSets.push_back(queued);
    }
}
