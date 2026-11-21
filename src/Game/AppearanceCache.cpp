#include "../../include/AppearanceCache.h"

void* operator_new(unsigned int size);

// From src/Game/0x0074A320_AppearanceCache_CreateEntry.cpp
// FUNCTION: 0x0074A320
AppearanceCache::AppearanceEntry* AppearanceCache::CreateEntry()
{
    return new AppearanceEntry();
}

void AppearanceCache_EmitVftable() { AppearanceCache cache; }
