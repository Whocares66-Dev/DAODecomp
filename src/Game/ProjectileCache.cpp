#include "../../include/ProjectileCache.h"

// From src/Game/0x007E8B30_ProjectileCache_CreateEntry.cpp
// FUNCTION: 0x007E8B30
ProjectileCache::ProjectileEntry* ProjectileCache::CreateEntry()
{
    return new ProjectileEntry();
}

ProjectileCache* CreateProjectileCacheForVerification() { return new ProjectileCache; }
