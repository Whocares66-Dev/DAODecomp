#include "../../include/VisualEffectCache.h"

void* operator_new(unsigned int size);

// From src/Rendering/0x007EAE20_VisualEffectCache_CreateEntry.cpp
// FUNCTION: 0x007EAE20
VisualEffectCache::VisualEffectEntry* VisualEffectCache::CreateEntry()
{
    return new VisualEffectEntry();
}

VisualEffectCache* CreateVisualEffectCacheForVerification() { return new VisualEffectCache; }
