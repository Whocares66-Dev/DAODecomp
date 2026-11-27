#pragma once
#include "ILodRecycler.h"
#include "LodBand.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include <utility>
class LodOwner;

class LodManager : public ILodRecycler {
public:
    virtual ~LodManager();  // override slot 0, 0x00618DA0
    virtual bool AcquireObject(unsigned int level, unsigned int id);  // override slot 1, 0x00618BF0
    virtual void ReleaseObject(unsigned int level, unsigned int id);  // override slot 2, 0x006186E0
    float BandDistance(LodOwner* obj, bool flag);  // 0x006170F0
    void BandOfDistance(float* obj);  // 0x00618B60
    int BandOfObject(LodOwner* obj, bool flag);  // 0x006173C0
    void ClassifyDistancesTimed();  // 0x00618F80
    static char* LevelOrderRow(int row);  // 0x00617020
    LodManager();  // 0x00618CC0
    void PutInBand(LodEntry* entry, int band, LodOwner* obj);  // 0x006184E0
    void SetBandEdge(unsigned int band, float edge, float far);  // 0x00616FF0
    void Update(float deltaTime);  // 0x00619060
    void UpdateObjectBand(unsigned int id);  // 0x00618A90
    bool UpdateOrigin();  // 0x006170B0
    void RebuildBands();  // 0x00618DC0

    char pad_0004[0xC];  // +0x4 nothing proves a field here
    char origin[16];  // +0x10, type __m128 not declarable here
    char pad_0020[0x4];  // +0x20 nothing proves a field here
    float bandPassTimer;  // +0x24
    char pad_0028[0x1];  // +0x28 nothing proves a field here
    bool skipDistanceScale;  // +0x29
    char pad_002A[2];  // +0x2A
    ECBase::ECDynArray<std::pair<unsigned int, float> > lists[3];  // +0x2C..+0x5C
    LodBand bands[4];  // +0x5C..+0x14C
    ECBase::ECDynArray<unsigned int> tail;  // +0x14C..+0x15C
    char updatePending;  // +0x15C
    char pad_015D[3];  // +0x15D nothing proves a field here
    int field160;  // +0x160 (the constructor 0x00618CC0 stores a dword here; extent 0x164)
};
typedef char LodManager_off_origin[offsetof(LodManager, origin) == 0x10 ? 1 : -1];
typedef char LodManager_off_bandPassTimer[offsetof(LodManager, bandPassTimer) == 0x24 ? 1 : -1];
typedef char LodManager_off_skipDistanceScale[offsetof(LodManager, skipDistanceScale) == 0x29 ? 1 : -1];
typedef char LodManager_off_bands[offsetof(LodManager, bands) == 0x5C ? 1 : -1];
typedef char LodManager_off_updatePending[offsetof(LodManager, updatePending) == 0x15C ? 1 : -1];
