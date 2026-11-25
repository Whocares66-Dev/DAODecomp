#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/VariableSetPool.h"
#include "Physics/PhysicsNxClothVariableSet.h"

// FUNCTION: 0x0082C120
template<> Physics::VariableSetPool<Physics::PhysicsNxClothVariableSet<float> >::VariableSetPool(unsigned int capacity)
    : blocks(0), items(0), count(0), mutex(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}
