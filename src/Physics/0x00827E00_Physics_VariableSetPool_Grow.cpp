#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/VariableSetPool.h"
#include "Physics/PhysicsNxActorVariableSet.h"
// out of line in the exe
template<> void std::vector<Physics::PhysicsNxActorVariableSet<NxQuat>*>::resize(size_type);

// FUNCTION: 0x00827E00
template<> bool Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxQuat> >::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    PhysicsNxActorVariableSet<NxQuat>* p = (PhysicsNxActorVariableSet<NxQuat>*)::operator new(n * sizeof(PhysicsNxActorVariableSet<NxQuat>));
    if (p == 0) {
        return false;
    }
    blocks.push_back(p);
    unsigned int used = items.InlineSize();
    items.resize(used + n);
    for (unsigned int i = 0; i < n; ++i) {
        items[used + i] = &p[i];
    }
    return true;
}