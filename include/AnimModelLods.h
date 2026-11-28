#pragma once
// AnimModelLods: the AnimBase's four model levels (AnimBase +0x18, 0xC8 bytes;
// constructor 0x00A68220).
#include <stddef.h>
#include "Map.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "AnimBase.h"
#include "Graphics/IBaseObject.h"
class AnimModelLod;
class AnimModelLods
{
  public:
    AnimModelLods(AnimBase *owner);                                           // 0x00A68220
    ~AnimModelLods();                                                         // 0x00A68320
    bool ActivatePendingModel(int mode, int level);                           // 0x00A68910
    void CollectModelFiles(ECBase::ECDynArray<ECBase::ECString> *modelNames); // 0x00A68400
    void CollectModelFilesForLevel(ECBase::ECDynArray<ECBase::ECString> *modelNames, unsigned int level,
                                   ECBase::ECDynArray<ECBase::ECString> *outFileNames,
                                   ECBase::ECDynArray<unsigned int> *outHashes); // 0x00A68100
    void DeleteAllLodSlots();                                                    // 0x00A67920
    int GetOwnerLodLevel();                                                      // 0x00A67AB0
    bool HasAnyLodSlot();                                                        // 0x00A67A90
    bool LoadCrustModel(int a, int b, int c, int d, int e,
                        void *crustTarget); // 0x00A68D50
    // 0x00A68B30: the second argument is a name (AnimBaseWield::LoadWeapon
    // 0x00A67359 pushes the address of an L"weapon" ECString temporary; LoadModel
    // hands it on to IGraphicsInternal::CreateModelNode as an ECString)
    bool LoadModel(void *modelNames, const ECBase::ECString &role, int a, int b, int c, int d);
    // 0x00A68C60: the second argument is a name, like LoadModel's
    // (AnimBase::LoadModels 0x00A5D012 pushes the address of its ECString local
    // filled by FormatModelKey)
    bool LoadModels(void *modelNames, const ECBase::ECString &name, int b, int c, int d, int async, void *readyModel);
    int ModelFileForLevel(ECBase::ECString *name, unsigned int level,
                          ECBase::ECString *out);          // 0x00A67BE0
    void ReleaseCurrentLod();                              // 0x00A67960
    void ReleaseCurrentLodsInMask(unsigned int levelMask); // 0x00A67A20
    void ReleasePendingLod(unsigned int level);            // 0x00A679C0
    void RequestLodLikeCurrent(int lod, int reason);       // 0x00A68640
    void RequestLodModel(int level, int role, int a, int b, int c,
                         int d);            // 0x00A68430
    void ReloadModel(bool band);            // 0x00A68DB0
    void ReleaseCurrentModel(bool recycle); // 0x00A67D80
    void FUN_00A67CF0(unsigned int level);  // 0x00A67CF0 (unnamed)
    void FUN_00A686E0(unsigned int level, bool role,
                      bool flag);             // 0x00A686E0 (unnamed)
    void Reset();                             // 0x00A67FC0
    void PollLoads();                         // 0x00A68A40
    void Queue(Graphics::IBaseObject *model); // 0x00A67B00 (all 7 exe callers
                                              // pass AnimModelLods* in ecx)

    AnimBase *owner;                     // +0x00
    Graphics::IBaseObject *currentModel; // +0x04: the GraphicsStructures::Object's IBaseObject base
                                         // (+8)
    Graphics::IBaseObject *pendingModel; // +0x08
    // level -> the vectors Reset hands to ModelDeleteTask::Queue (0x00A67FC0
    // walks keys 0..size-1 of each)
    Map<int, ECBase::ECDynArray<unsigned int> *> mapA; // +0x0C
    Map<int, ECBase::ECDynArray<unsigned int> *> mapB; // +0x20
    ECBase::ECDynArray<ECBase::ECString> lodNames[4];  // +0x34: the model file names per level (Reset clears each)
    ECBase::ECDynArray<unsigned int> lodHashes[4];     // +0x74
    int ownerLodLevel;                                 // +0xB4
    AnimModelLod *lodSlots[4];                         // +0xB8
};
typedef char AnimModelLods_mapB_at_0x20[offsetof(AnimModelLods, mapB) == 0x20 ? 1 : -1];
typedef char AnimModelLods_lodNames_at_0x34[offsetof(AnimModelLods, lodNames) == 0x34 ? 1 : -1];
typedef char AnimModelLods_lodHashes_at_0x74[offsetof(AnimModelLods, lodHashes) == 0x74 ? 1 : -1];
typedef char AnimModelLods_ownerLodLevel_at_0xB4[offsetof(AnimModelLods, ownerLodLevel) == 0xB4 ? 1 : -1];
typedef char AnimModelLods_lodSlots_at_0xB8[offsetof(AnimModelLods, lodSlots) == 0xB8 ? 1 : -1];
typedef char AnimModelLods_size_0xC8[sizeof(AnimModelLods) == 0xC8 ? 1 : -1];
