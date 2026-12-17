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
    void CollectModelFiles(const ECBase::ECDynArray<ECBase::ECString> *modelNames); // 0x00A68400
    void CollectModelFilesForLevel(const ECBase::ECDynArray<ECBase::ECString> *modelNames, unsigned int level,
                                   ECBase::ECDynArray<ECBase::ECString> *outFileNames,
                                   ECBase::ECDynArray<unsigned int> *outHashes); // 0x00A68100
    void DeleteAllLodSlots();                                                    // 0x00A67920
    int GetOwnerLodLevel();                                                      // 0x00A67AB0
    bool HasAnyLodSlot();                                                        // 0x00A67A90
    bool LoadCrustModel(ECBase::ECString *modelName, ECBase::ECString *effectName, int objectId, int actorObjectId,
                        int groupsMask,
                        Graphics::IBaseObject *crustTarget); // 0x00A68D50
    // 0x00A68B30: the second argument is a name (AnimBaseWield::LoadWeapon
    // 0x00A67359 pushes the address of an L"weapon" ECString temporary; LoadModel
    // hands it on to IGraphicsInternal::CreateModelNode as an ECString)
    bool LoadModel(const ECBase::ECString *modelName, const ECBase::ECString &role, int objectId, int actorObjectId,
                   int groupsMask, int async);
    // 0x00A68C60: the second argument is a name, like LoadModel's
    // (AnimBase::LoadModels 0x00A5D012 pushes the address of its ECString local
    // filled by FormatModelKey)
    bool LoadModels(const ECBase::ECDynArray<ECBase::ECString> *modelNames, const ECBase::ECString &name, int objectId,
                    int actorObjectId, int groupsMask, bool async, Graphics::IBaseObject *readyModel);
    int ModelFileForLevel(const ECBase::ECString *name, unsigned int level,
                          ECBase::ECString *out);          // 0x00A67BE0
    void ReleaseCurrentLod();                              // 0x00A67960
    void ReleaseCurrentLodsInMask(unsigned int levelMask); // 0x00A67A20
    void ReleasePendingLod(unsigned int level);            // 0x00A679C0
    void RequestLodLikeCurrent(int lod, int reason);       // 0x00A68640
    void RequestLodModel(int level, int role, const ECBase::ECString *name, int objectId, int actorObjectId,
                         int groupsMask);     // 0x00A68430
    void ReloadModel(bool band);              // 0x00A68DB0
    void ReleaseCurrentModel(bool recycle);   // 0x00A67D80
    void ReleaseModelLod(int level);          // 0x00A67CF0
    void RequestModelLod(int level, bool keep,
                         bool async);         // 0x00A686E0
    void Reset();                             // 0x00A67FC0
    void PollLoads();                         // 0x00A68A40
    void Queue(Graphics::IBaseObject *model); // 0x00A67B00 (all 7 exe callers
                                              // pass AnimModelLods* in ecx)

    AnimBase *owner;                     // +0x00
    Graphics::IBaseObject *currentModel; // +0x04: the GraphicsStructures::Object's IBaseObject base
                                         // (+8)
    Graphics::IBaseObject *pendingModel; // +0x08
    // Reset queues the models retained by level in each map.
    typedef Map<int, Graphics::IBaseObject *> ModelMap;
    ModelMap mapA;                                    // +0x0C
    ModelMap mapB;                                    // +0x20
    ECBase::ECDynArray<ECBase::ECString> lodNames[4]; // +0x34: the model file names per level (Reset clears each)
    ECBase::ECDynArray<unsigned int> lodHashes[4];    // +0x74
    int ownerLodLevel;                                // +0xB4
    AnimModelLod *lodSlots[4];                        // +0xB8
};
