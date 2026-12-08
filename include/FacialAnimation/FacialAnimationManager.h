#pragma once
// FacialAnimationManager: the FaceFX facial animation singleton
// (FacialAnimationManager::Get::s_instance at 0x00C39F30, 0xCC bytes up to its
// init guard 0x00C39FFC; constructor 0x0084D7E0, vftable 0x00B2B4EC). Its
// vtable carries Graphics::IMemoryFootprint's two slots, then fourteen of its
// own (the library has a typeinfo for an abstract IFacialAnimationManager but
// no table of it, so the slots are declared here).
#include "FacialAnimation/IFacialAnimationManager.h"
#include "Multithreading/Mutex.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class Resources;
namespace OC3Ent
{
namespace Face
{
class FxAnimSet;
}
} // namespace OC3Ent

namespace FacialAnimation
{
class FacialAnimationBlueprint;
class FacialAnimationPlayer;

class FacialAnimationManager : public IFacialAnimationManager
{
  public:
    FacialAnimationManager();                      // 0x0084D7E0
    virtual ~FacialAnimationManager();             // slot 0, 0x0084D380 (scalar deleting),
                                                   // body 0x0084D2F0
    virtual void GetMemoryFootprint(int *, int *); // slot 1, 0x0084CD70
    virtual bool Initialize();                     // slot 2, 0x0084C720
    virtual bool Shutdown();                       // slot 3, 0x0084DDB0
    virtual FacialAnimationBlueprint *GetBlueprint(ECBase::ECString *name, bool create); // slot 4, 0x0084D870
    virtual bool UnloadBlueprintsOf(FacialAnimationBlueprint *blueprint);                                    // slot 5, 0x0084CC50
    virtual bool UnloadBlueprint(ECBase::ECString *name);                                // slot 6, 0x0084D1A0
    virtual bool LoadAnimSetFromHandle(ECBase::ECString *name,
                                       Resources *resource); // slot 7, 0x0084E070
    virtual bool LoadAnimSet(ECBase::ECString *name);        // slot 8, 0x0084E1E0
    virtual bool UnloadAnimSet(ECBase::ECString *name);                  // slot 9, 0x0084E6C0
    virtual float GetAnimDuration(ECBase::ECString *name);   // slot 10, 0x0084E3F0
    virtual FacialAnimationPlayer *CreatePlayer(FacialAnimationBlueprint *blueprint);             // slot 11, 0x0084D3A0
    virtual bool DestroyPlayer(FacialAnimationPlayer *player);                // slot 12, 0x0084D060
    virtual bool Update(double dt);                          // slot 13, 0x0084CB60
    virtual void vf38();                                     // slot 14, 0x005BDCF0 (a shared stub)
    virtual void SetIgnoreVoicePosition(unsigned char flag); // slot 15, 0x0084D370

    static FacialAnimationManager *Get();                  // 0x0084DCB0
    static void *__cdecl Allocate(unsigned int size);      // 0x0084C600
    static void *__cdecl AllocateDebug(unsigned int size); // 0x0084C620
    static void __cdecl Free(void *p, unsigned int size);  // 0x0084C630
    static void __fastcall DeleteAllBlueprints(
        StringMap<FacialAnimationBlueprint *, ECBase::ECString>::Map &blueprints); // 0x0084DD20
    bool UpdatePlayers(double dt);                                                 // 0x0084CAF0
    void EraseBlueprint(const ECBase::ECString &name);                             // 0x0084D120
    bool LoadAnimSetFromResource(ECBase::ECString *name, Resources *res);                      // 0x0084DBA0
    bool LoadAnimSetInternal(ECBase::ECString *name);                              // 0x0084DEA0
    bool UnloadAnimSetInternal(ECBase::ECString *name);                            // 0x0084E270

    static unsigned int s_allocatedBytes;
    static ECBase::ECString s_fxaExtension;
    static ECBase::ECString s_fxeExtension; // 0x00C39F0C

    unsigned char hasShutDown;                                       // +0x4
    unsigned char sdkInitialized;                                    // +0x5
    StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString> animSets; // +0x8: loaded animation sets (0x48 bytes)
    ECBase::ECDynArray<FacialAnimationPlayer *> players; // +0x50 (0x10 bytes, constructor 0x0040D610; element type
                                                         // INFERRED, as the library notes for
                                                         // ECDynArray<FacialAnimationPlayer*>::s_default 0x00C39F28)
    StringMap<FacialAnimationBlueprint *, ECBase::ECString> blueprints; // +0x60: blueprints by name (0x48 bytes)
    Multithreading::Mutex mutexA8;                                      // +0xA8 (0x20 bytes, constructor 0x004CB280)
    unsigned char ignoreVoicePosition;                                  // +0xC8
    char pad_00C9[0x3];                                                 // +0xC9 to the end, nothing proves a field
};
} // namespace FacialAnimation
#include <stddef.h>
typedef char FacialAnimationManager_size[sizeof(FacialAnimation::FacialAnimationManager) == 0xCC ? 1 : -1];
typedef char FacialAnimationManager_o8[offsetof(FacialAnimation::FacialAnimationManager, animSets) == 0x8 ? 1 : -1];
typedef char FacialAnimationManager_o50[offsetof(FacialAnimation::FacialAnimationManager, players) == 0x50 ? 1 : -1];
typedef char FacialAnimationManager_o60[offsetof(FacialAnimation::FacialAnimationManager, blueprints) == 0x60 ? 1 : -1];
typedef char FacialAnimationManager_oA8[offsetof(FacialAnimation::FacialAnimationManager, mutexA8) == 0xA8 ? 1 : -1];
typedef char
    FacialAnimationManager_oC8[offsetof(FacialAnimation::FacialAnimationManager, ignoreVoicePosition) == 0xC8 ? 1 : -1];
