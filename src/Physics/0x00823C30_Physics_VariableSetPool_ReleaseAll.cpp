#include "Physics/VariableSetPool.h"
class NxVec3;
namespace Physics { template<class T> class PhysicsNxActorVariableSet; }

// FUNCTION: 0x00823C30
template<> void Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxVec3> >::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            Release(i < items.InlineSize() ? items.RawFirst() + i : &ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3>*>::s_default);
            ++i;
        } while (i < count);
    }
    count = 0;
}