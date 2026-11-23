#include "../../include/CCCreature/LockedQueue.h"

template<> std::vector<void*>::vector(size_type);
template<> std::vector<void*>::~vector();

// From src/Game/0x006B9CB0_CCCreature_LockedQueue_LockedQueue.cpp
// FUNCTION: 0x006B9CB0
CCCreature::LockedQueue::LockedQueue(unsigned int capacity)
    : blocks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (capacity > 0) {
        ChunkPool<8>::Grow(capacity);
    }
}

