#include "GameModeLoading.h"
#include "GameModeLoadingState.h" // verified class header (tools/adopt.py)
#include "CCArea.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "IGUISystem.h"
#include "LoadVFXTask.h"
#include "Stub.h"
#include <vector>
#include <hash_map>
#include "Resources.h"
#include "ArrivalPoint.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "Graphics/MaterialShaderManager.h"
#include "Animation/AnimationManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialStateManager.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialManager.h" // verified class header (tools/adopt.py)

namespace TexManager
{
class TextureManager
{
public:
    static TextureManager* Get();
    void FUN_00845A50();
};
}

namespace GraphicsStructures
{
class GraphicsStructuresManager
{
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
};
}

#undef GetClassInfo
#undef RegisterClass
#define HasMember(arg)                                                                                                 \
    HasMember(arg);                                                                                                    \
    static const int hasMemberPureFlag
#define GetMemberId(arg)                                                                                               \
    GetMemberId(arg);                                                                                                  \
    static const int getMemberIdPureFlag
#undef GetMemberId
#undef HasMember

class CProjectileManager;

extern CClientExoApp* g_clientExoApp;

// From src/GameModes/0x006C51E0_GameModeLoading_IsFinished.cpp

// FUNCTION: 0x006C51E0
bool GameModeLoading::IsFinished()
{
    return state->begun == false;
}

// From src/GameModes/0x006C58D0_GameModeLoading_GetLoadKind.cpp
// FUNCTION: 0x006C58D0
unsigned short GameModeLoading::GetLoadKind()
{
    return loadKind;
}

// From src/GameModes/0x006C5E40_GameModeLoading_ResetWorldForLoad.cpp
// FUNCTION: 0x006C5E40
void GameModeLoading::ResetWorldForLoad()
{
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0) {
            area->SetSoundsAndMusicActive(false);
            area->RemoveAllEffects();
        }
    }
    VfxManager::Get()->DestroyAllEffects();
    // 0x00442940: a shared stub calling slot 1 (CProjectileManager::RemoveAllProjectiles) of its this
    reinterpret_cast<Stub*>(g_clientExoApp->projectileManager)->TailCallVirtual_0x4();
    CAmbientDialogManager::Get()->Clear(0xffffffff, true, 1);
    g_clientExoApp->guiSystem->vf12C();
}

// From src/GameModes/0x006C6330_GameModeLoading_GameModeLoading.cpp
// FUNCTION: 0x006C6330
GameModeLoading::~GameModeLoading()
{
    GameModeLoadingState* s = state;
    if (s != 0) {
        s->~GameModeLoadingState();
        ::operator delete(s);
        state = 0;
    }
}

// From src/GameModes/0x006C63F0_GameModeLoading_SetLoadKind.cpp
// FUNCTION: 0x006C63F0
bool GameModeLoading::SetLoadKind(unsigned short kind)
{
    loadKind = kind;
    switch (kind) {
    case 2:
    case 8:
        state->Begin();
        ((Stub*)state)->SetDword_0x64(1);
        SetScreen(0xe);
        return true;
    case 3:
        state->Begin();
        ((Stub*)state)->SetDword_0x70(1);
        SetScreen(0x24);
        return true;
    case 4:
        state->Begin();
        ((Stub*)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen()) {
            SetScreen(0xe);
        }
        break;
    case 5:
        state->Begin();
        ((Stub*)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen()) {
            SetScreen(0x21);
        }
        return true;
    case 6:
        BeginFade();
        return true;
    case 7:
        UseWorldMapAsScreen();
        state->Begin();
        return true;
    case 0:
    case 1:
        state->begun = false;
        return true;
    default:
        return false;
    }
    return true;
}

// From src/GameModes/0x006C5200_GameModeLoading_ReleaseGraphicsCaches.cpp
// FUNCTION: 0x006C5200
void GameModeLoading::ReleaseGraphicsCaches()
{
    TexManager::TextureManager::Get()->FUN_00845A50();
    if (Animation::AnimationManager::Get() != 0) {
        Animation::AnimationManager::Get()->PurgeReleased();
    }
    if (GraphicsStructures::GraphicsStructuresManager::Get() != 0) {
        GraphicsStructures::GraphicsStructuresManager::Get()->vf6C();
    }
    Graphics::MaterialManager::Get()->PurgeExpired();
    Graphics::MaterialStateManager::Get()->PurgeExpired();
    Graphics::MaterialShaderManager::Get()->PurgeReleased();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
}
