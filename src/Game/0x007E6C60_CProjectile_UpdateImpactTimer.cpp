#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// Isolate the auxiliary cache skeleton from the full cache API.
#define TwoDimArrayCache ProjectileCacheHeaderBase
#include "ProjectileCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

extern ProjectileCache g_projectileCache;

struct CProjectile {
    char pad0[0x474];
    float arrivedSeconds;
    char pad1[0x4a4 - 0x478];
    int projectileRow;
    int BeginCessation();
    void UpdateImpactTimer(float dt);
};

// FUNCTION: 0x007E6C60
void CProjectile::UpdateImpactTimer(float dt)
{
    arrivedSeconds += dt;
    ProjectileCache::ProjectileEntry* entry = static_cast<ProjectileCache::ProjectileEntry*>(reinterpret_cast<TwoDimArrayCache*>(&g_projectileCache)->GetEntry(projectileRow));
    if (arrivedSeconds >= entry->impactTimeout) {
        BeginCessation();
    }
}
