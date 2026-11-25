#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsNxClothVariableSet.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x008247B0
void Physics::PhysicsScene::RemoveVariableSetsOfCloth(NxCloth* nxCloth)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int index = variableSets.InlineSize() - 1; index >= 0; --index) {
        IPhysicsVariableSet* variableSet = variableSets[index];
        if (variableSet->vf10() && variableSet->vf14() == nxCloth) {
            ReleaseVariableSet(variableSet);
            variableSets.RemoveAt(index);
        }
    }
}