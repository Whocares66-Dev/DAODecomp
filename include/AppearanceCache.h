#pragma once
// slot 0 CreateEntry 0x0074A320; the entries it makes are
// AppearanceCache::AppearanceEntry
#include <windows.h>

#include "TwoDimArrayCache.h"
#include <xstring>
#include "ECBase/ECString.h"

class AppearanceCache : public TwoDimArrayCache
{
  public:
    __forceinline AppearanceCache() : TwoDimArrayCache(20)
    {
    }
    class AppearanceEntry : public TwoDimArrayCache::Entry
    {
      public:
        virtual void Load();
        AppearanceEntry();
        ECBase::ECString normalTree;        // +0xC (CCCreature::SetCombatTrees 0x006A7F30)
        ECBase::ECString combatTree;        // +0x28
        ECBase::ECString baseOverlayTree;   // +0x44 (CCCreature::UpdateWeaponTrees 0x006A56B0)
        ECBase::ECString syncTree;          // +0x60 (CCCreature::GetSyncTreeName 0x006A51C0
                                            // copies it with ECString::operator= 0x004C2AB0)
        ECBase::ECString combatOverlayTree; // +0x7C
        bool hasTurnAttacks;                // +0x98
        int restrictionGroup;               // +0x9C
        int defaultEffectFlags;             // +0xA0
        int blockingPriority;               // +0xA4
        // +0xA8: the terrain tilt limits, copied whole (12 bytes) by
        // CCCreature::UpdateTerrainTilt 0x006A7520
        struct TerrainTilt
        {
            float pitchLimit;
            float rollLimit;
            int mode;
            TerrainTilt() : pitchLimit(0.0f), rollLimit(0.0f), mode(0)
            {
            }
        };
        TerrainTilt terrainTilt; // +0xA8
    };
    virtual AppearanceEntry *CreateEntry();
    AppearanceEntry *GetAppearance(int appearanceType)
    {
        return static_cast<AppearanceEntry *>(GetEntry(appearanceType));
    }
};
extern AppearanceCache g_appearanceCache;
