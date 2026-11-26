#include "Physics/VariableSetPool.h"
#include "Multithreading/ScopedLock.h"

namespace Physics {
// no header: the fourth actor set type, known only by the library's name for its pool's members
class PhysicsNxActorVariableSet_Unknown16 {
public:
    virtual ~PhysicsNxActorVariableSet_Unknown16();
};
}

class NxVec3;
namespace Physics { template<class T> class PhysicsNxActorVariableSet; }

namespace Physics { template<class T> class PhysicsNxClothVariableSet; }

namespace Physics {
class PhysicsNxActorVariableSet_Unknown16;  // 16 bytes (Grow's stride); not declared yet
}

// out of line in the exe
template<> void std::vector<Physics::PhysicsNxActorVariableSet_Unknown16*>::resize(size_type);

namespace Physics { class PhysicsNxActorVariableSet_Unknown16; }

// From src/Physics/0x008237C0_Physics_VariableSetPool_Release.cpp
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

// From src/Physics/0x00823C30_Physics_VariableSetPool_ReleaseAll.cpp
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

// From src/Physics/0x00823CD0_Physics_VariableSetPool_ReleaseAll.cpp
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

// From src/Physics/0x00828150_Physics_VariableSetPool_Grow.cpp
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

// From src/Physics/0x0082C090_Physics_VariableSetPool_VariableSetPool.cpp
// FUNCTION: 0x0082C090
template<> Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16 >::VariableSetPool(unsigned int capacity)
    : blocks(0), items(0), count(0), mutex(false, 0)
{
    if (capacity > 0) {
        Grow(capacity);
    }
}
