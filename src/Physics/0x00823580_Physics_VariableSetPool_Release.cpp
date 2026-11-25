#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/VariableSetPool.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x00823580
template<> void Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxQuat> >::Release(PhysicsNxActorVariableSet<NxQuat>** item)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = items.IndexOf(*item);
    if (idx == 0xffffffff) return;
    if (idx >= count) return;
    (*item)->~PhysicsNxActorVariableSet();
    count = count - 1;
    items[idx] = items[count];
    items[count] = *item;
    *item = 0;
}
