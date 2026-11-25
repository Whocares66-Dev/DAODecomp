#include "Physics/VariableSetPool.h"

namespace Physics {
class PhysicsNxActorVariableSet_Unknown16;  // 16 bytes (Grow's stride); not declared yet
}

// out of line in the exe
template<> void std::vector<Physics::PhysicsNxActorVariableSet_Unknown16*>::resize(size_type);

// FUNCTION: 0x00828150
template<> bool Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16>::Grow(unsigned int count)
{
    if (count <= 1) {
        count = 1;
    }
    PhysicsNxActorVariableSet_Unknown16* p = (PhysicsNxActorVariableSet_Unknown16*)::operator new(count << 4);
    if (p == 0) {
        return false;
    }
    blocks.push_back(p);
    unsigned int used = items.InlineSize();
    items.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (PhysicsNxActorVariableSet_Unknown16*)((char*)p + 0x10)) {
        items[used + i] = p;
    }
    return true;
}