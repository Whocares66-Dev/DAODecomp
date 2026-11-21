#include "../../include/AnimBase/TreeClipCache.h"

namespace ECMemory {
void operator_delete(void* p);
}

// From src/Animation/0x00A61610_AnimBase_TreeClipCache_TreeClipCache.cpp
// FUNCTION: 0x00A61610
AnimBase::TreeClipCache::TreeClipCache()
{
    refCount = 0;
}

// From src/Animation/0x00A616B0_AnimBase_TreeClipCache_TreeClipCache.cpp
// FUNCTION: 0x00A616B0
AnimBase::TreeClipCache::~TreeClipCache()
{
    gadByRow.clear();
    eventsByRow.clear();
}
