#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/VariableSetPool.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x00827D10
template<> Physics::PhysicsNxActorVariableSet<NxMat34>* Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxMat34> >::Allocate()
{
    PhysicsNxActorVariableSet<NxMat34>* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int size = items.InlineSize();
        unsigned int idx = count;
        if (idx < size) {
            count = idx + 1;
            result = items[idx];
        } else {
            if (size <= 1) {
                size = 1;
            }
            if (Grow(size)) {
                idx = count;
                count = idx + 1;
                result = *(PhysicsNxActorVariableSet<NxMat34>**)items.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}
