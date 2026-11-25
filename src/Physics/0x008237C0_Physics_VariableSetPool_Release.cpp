#include "Physics/VariableSetPool.h"
#include "Multithreading/ScopedLock.h"

namespace Physics {
// no header: the fourth actor set type, known only by the library's name for its pool's members
class PhysicsNxActorVariableSet_Unknown16 {
public:
    virtual ~PhysicsNxActorVariableSet_Unknown16();
};
}

// FUNCTION: 0x008237C0
template<> void Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16>::Release(PhysicsNxActorVariableSet_Unknown16** item)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = items.IndexOf(*item);
    if (idx == 0xffffffff)
        return;
    if (idx >= count)
        return;
    (*item)->~PhysicsNxActorVariableSet_Unknown16();
    count = count - 1;
    items[idx] = items[count];
    items[count] = *item;
    *item = 0;
}
