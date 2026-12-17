#pragma once
#include "ILodRecycler.h"
#include "LodBand.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
#include <stddef.h>
#include <utility>
class CCObject;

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

    virtual ~LodManager(); // 0x00618A00; scalar deleting destructor in slot 0 at
                           // 0x00618DA0
    virtual bool AcquireObject(unsigned int level,
                               unsigned int id); // override slot 1, 0x00618BF0
    virtual void ReleaseObject(unsigned int level,
                               unsigned int id);                       // override slot 2, 0x006186E0
    float BandDistance(CCObject *obj, bool flag);                      // 0x006170F0
    void BandOfDistance(DistanceEntry *entry);                         // 0x00618B60
    int BandOfObject(CCObject *obj, bool flag);                        // 0x006173C0
    void ClassifyDistancesTimed();                                     // 0x00618F80
    static const int *LevelOrderRow(int row);                          // 0x00617020
    LodManager();                                                      // 0x00618CC0
    void PutInBand(DistanceEntry *entry, int band, CCObject *obj);     // 0x006184E0
    void SetBandEdge(unsigned int band, float edge, float costBudget); // 0x00616FF0
    void Update(float deltaTime);                                      // 0x00619060
    void UpdateObjectBand(unsigned int id);                            // 0x00618A90
    bool UpdateOrigin();                                               // 0x006170B0
    void RebuildBands();                                               // 0x00618DC0

    Pathfinding::Vector4f origin;               // +0x10 (16-byte aligned via __m128)
    float distanceScale;                        // +0x20
    float bandPassTimer;                        // +0x24
    bool enabled;                               // +0x28
    bool skipDistanceScale;                     // +0x29
    ECBase::ECDynArray<DistanceEntry> lists[3]; // +0x2C..+0x5C
    LodBand bands[4];                           // +0x5C..+0x14C
    ECBase::ECDynArray<unsigned int> tail;      // +0x14C..+0x15C
    char updatePending;                         // +0x15C
    int classifyTimeLimit;                      // +0x160: ClassifyDistancesTimed stops after this many ticks
                                                // (0: no limit); the constructor 0x00618CC0 zeroes it; extent 0x164
};
