#pragma once
#include "ILodRecycler.h"
#include "LodBand.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include <utility>
class CCObject;
typedef CCObject LodOwner; // Name used by existing BandOfObject callers.

class LodManager : public ILodRecycler
{
  public:
    struct DistanceEntry
    {
        DistanceEntry();                                // 0x00616F90: first ~0, second 0
        DistanceEntry(unsigned int id, float distance); // 0x00616FA0

        unsigned int first;
        float second;
    };
    static DistanceEntry s_defaultEntry;

    virtual ~LodManager(); // 0x00618A00; scalar deleting destructor in slot 0 at
                           // 0x00618DA0
    virtual bool AcquireObject(unsigned int level,
                               unsigned int id); // override slot 1, 0x00618BF0
    virtual void ReleaseObject(unsigned int level,
                               unsigned int id);                   // override slot 2, 0x006186E0
    float BandDistance(CCObject *obj, bool flag);                  // 0x006170F0
    void BandOfDistance(DistanceEntry *entry);                     // 0x00618B60
    int BandOfObject(CCObject *obj, bool flag);                    // 0x006173C0
    void ClassifyDistancesTimed();                                 // 0x00618F80
    static char *LevelOrderRow(int row);                           // 0x00617020
    LodManager();                                                  // 0x00618CC0
    void PutInBand(DistanceEntry *entry, int band, CCObject *obj); // 0x006184E0
    void SetBandEdge(unsigned int band, float edge, float far);    // 0x00616FF0
    void Update(float deltaTime);                                  // 0x00619060
    void UpdateObjectBand(unsigned int id);                        // 0x00618A90
    bool UpdateOrigin();                                           // 0x006170B0
    void RebuildBands();                                           // 0x00618DC0

    char pad_0004[0xC];                         // +0x4 nothing proves a field here
    float origin[4];                            // +0x10, aligned SIMD load/store in UpdateOrigin
    float distanceScale;                        // +0x20
    float bandPassTimer;                        // +0x24
    bool enabled;                               // +0x28
    bool skipDistanceScale;                     // +0x29
    char pad_002A[2];                           // +0x2A
    ECBase::ECDynArray<DistanceEntry> lists[3]; // +0x2C..+0x5C
    LodBand bands[4];                           // +0x5C..+0x14C
    ECBase::ECDynArray<unsigned int> tail;      // +0x14C..+0x15C
    char updatePending;                         // +0x15C
    char pad_015D[3];                           // +0x15D nothing proves a field here
    int field160;                               // +0x160 (the constructor 0x00618CC0 stores a dword here;
                                                // extent 0x164)
};
typedef char LodManager_off_origin[offsetof(LodManager, origin) == 0x10 ? 1 : -1];
typedef char LodManager_off_distanceScale[offsetof(LodManager, distanceScale) == 0x20 ? 1 : -1];
typedef char LodManager_off_bandPassTimer[offsetof(LodManager, bandPassTimer) == 0x24 ? 1 : -1];
typedef char LodManager_off_enabled[offsetof(LodManager, enabled) == 0x28 ? 1 : -1];
typedef char LodManager_off_skipDistanceScale[offsetof(LodManager, skipDistanceScale) == 0x29 ? 1 : -1];
typedef char LodManager_off_bands[offsetof(LodManager, bands) == 0x5C ? 1 : -1];
typedef char LodManager_off_updatePending[offsetof(LodManager, updatePending) == 0x15C ? 1 : -1];
