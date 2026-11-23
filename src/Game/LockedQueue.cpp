#include "../../include/CCCreature/LockedQueue.h"

// From src/Game/0x006B9CB0_CCCreature_LockedQueue_LockedQueue.cpp
// FUNCTION: 0x006B9CB0
CCCreature::LockedQueue::LockedQueue(unsigned int capacity)
    : ChunkPool<8>(capacity)
{
}
