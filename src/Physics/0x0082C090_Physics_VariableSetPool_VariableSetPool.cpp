#include "Physics/VariableSetPool.h"
namespace Physics { class PhysicsNxActorVariableSet_Unknown16; }

// FUNCTION: 0x0082C090
template<> Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16 >::VariableSetPool(unsigned int capacity)
    : blocks(0), items(0), count(0), mutex(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}