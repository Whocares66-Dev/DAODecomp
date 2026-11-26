#include "GameModeLoading.h"
#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)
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
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#define HasMember(arg) HasMember(arg); static const int hasMemberPureFlag
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureFlag
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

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
