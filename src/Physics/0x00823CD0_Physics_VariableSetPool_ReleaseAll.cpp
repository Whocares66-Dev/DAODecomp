#include "Physics/VariableSetPool.h"
namespace Physics { template<class T> class PhysicsNxClothVariableSet; }

// FUNCTION: 0x00823CD0
template<> void Physics::VariableSetPool<Physics::PhysicsNxClothVariableSet<float> >::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0) {
        do {
            Release(i < items.InlineSize() ? items.RawFirst() + i : &ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float>*>::s_default);
            ++i;
        } while (i < count);
    }
    count = 0;
}