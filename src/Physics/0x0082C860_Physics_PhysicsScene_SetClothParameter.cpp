#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsNxClothVariableSet.h"
#include "Multithreading/ScopedLock.h"
// out of line in the exe (0x0049D170)
template<> void std::vector<Physics::IPhysicsVariableSet*>::push_back(Physics::IPhysicsVariableSet* const& value);

// FUNCTION: 0x0082C860
void Physics::PhysicsScene::SetClothParameter(NxCloth* nxCloth, float value, int parameter)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsNxClothVariableSet<float>* p = s_nxClothFloatVariableSetPool.Acquire();
    p->nxCloth = nxCloth;
    p->value = value;
    p->parameter = parameter;
    PhysicsNxClothVariableSet<float>* slot = p;
    if (!resultsPending) {
        p->Apply();
        s_nxClothFloatVariableSetPool.Release(&slot);
    } else {
        IPhysicsVariableSet* queued = p;
        variableSets.push_back(queued);
    }
}
