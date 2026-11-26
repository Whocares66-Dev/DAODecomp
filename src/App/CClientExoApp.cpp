#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GameModeController.h"
#include "GameMode.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "ECBase/ECDynArray.h"
#include "Math/SineFade.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include <vector>
#include "SmartData/Attribute.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "SoundManager.h"
#include "ECBase/ECString.h"
#include "CreatureArea.h"
#include "CCCreature.h"
#include "GUI/DialogBoxClosedMessage.h" // verified class header (tools/adopt.py)
#include "LoadModuleSkipUnauthorizedMessage.h" // verified class header (tools/adopt.py)
#include "CCArea.h"

namespace GUI
{

class GUIFloatyLayer
{
public:
    void Update();
};
}

namespace FloatyLayer
{
void* Get();
}

__declspec(align(16)) struct Vec3f {
    float x;
    float y;
    float z;
};

extern CClientOptions* g_ClientOptions;
class CCParty;
class WorldMap;
class Journal;
template <> bool std::vector<unsigned int>::empty() const;

class CCModule;

class CGameObjectArray
{
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

class GameModeDialog
{
public:
    char pad0[0x5c];
    int modeNumber;
    bool IsParticipant(unsigned int creatureId);
};

class GameModeCutscene
{
public:
    bool HasActor(unsigned int objectId);
};

class CCreature
{
public:
    char pad0[0x254];
    unsigned int areaId;
};

class GameModeLoadInfo
{
public:
    char pad0[0x130];
    void* unk130;
};

class TutorialControl
{
public:
    char pad0[0x88];
    int i88;
    char pad1[0x9c - 0x8c];
    int i9c;
    void RefreshPopup();
    void SendEvent(int type, class CScriptEvent* ev);
};

extern CClientExoApp* g_clientExoApp;
// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" unsigned long __stdcall GetTickCount();

namespace
{
// A temporary whose address is taken after the arguments are pushed (as with the original's reference binding): the
// derived constructor inlined, so the call uses the temporary's address, not the base constructor's return value.
struct PathTemp : ECBase::ECString {
    __forceinline PathTemp(const wchar_t* s)
        : ECBase::ECString(s)
    {
    }
};
}

namespace EC
{
class ChunkManager
{
public:
    void RemakeTreeBounds();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

struct CArea {
    char pad0[0x680];
    ECBase::ECDynArray<unsigned> creatures;
};

class TimeScaleHolds
{
public:
    void FUN_005198D0(int v);
};

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

namespace Messages
{

}

#pragma pack(4)
class B1
{
public:
    virtual void a();
};
class B2
{
public:
    virtual void b();
};

typedef bool (CClientExoApp::*HandlerPtr)(const LoadModuleSkipUnauthorizedMessage&);

namespace Messages
{
namespace Private
{
    class MemberFunctionMessageHandler
    {
    public:
        virtual ~MemberFunctionMessageHandler() { }
        void* unk4;
        HandlerPtr handler;
        MemberFunctionMessageHandler(HandlerPtr h)
            : handler(h)
        {
        }
    };
}

class MessageRegistry
{
public:
    void Register(void* a, Messages::ClassInfo* b, Private::MemberFunctionMessageHandler* c);
};
}

// From src/App/0x005D42C0_CClientExoApp_DestroyInstance.cpp

// FUNCTION: 0x005D42C0
void CClientExoApp::DestroyInstance()
{
    if (g_clientExoApp != 0) {
        delete g_clientExoApp;
        g_clientExoApp = 0;
    }
}

// From src/App/0x005D4F20_CClientExoApp_SetGUISystem.cpp
// FUNCTION: 0x005D4F20
void CClientExoApp::SetGUISystem(GUI::DragonAgeGUISystem* sys)
{
    guiSystem = sys;
    sys->Initialize(g_ClientOptions->attr118.GetValueAddress());
}

// From src/App/0x005D5000_CClientExoApp_GetCamera.cpp
// FUNCTION: 0x005D5000
void* CClientExoApp::GetCamera()
{
    GameModeController* gmc = gameModeController;
    if (gmc != 0) {
        GameMode* mode = gmc->currentModeObject;
        if (mode != 0) {
            return mode->cameraRig;
        }
    }
    return 0;
}

// From src/App/0x005D57C0_CClientExoApp_GetParty.cpp
// FUNCTION: 0x005D57C0
CCParty* CClientExoApp::GetParty()
{
    if (player != 0) {
        return player->party;
    }
    return 0;
}

// From src/App/0x005D57E0_CClientExoApp_GetWorldMap.cpp
// FUNCTION: 0x005D57E0
WorldMap* CClientExoApp::GetWorldMap()
{
    WorldMap* result = 0;
    if (GetModule() != 0) {
        result = GetModule()->worldMap;
    }
    return result;
}

// From src/App/0x005D5810_CClientExoApp_GetJournal.cpp
// FUNCTION: 0x005D5810
Journal* CClientExoApp::GetJournal()
{
    Journal* result = 0;
    if (GetModule() != 0) {
        result = GetModule()->journal;
    }
    return result;
}

// From src/App/0x005D5CA0_CClientExoApp_GetControlledCreatureId.cpp
// FUNCTION: 0x005D5CA0
int CClientExoApp::GetControlledCreatureId()
{
    if (player != 0) {
        return player->controlledId;
    }
    return -1;
}

// From src/App/0x005D5E70_CClientExoApp_GetGameMode.cpp
// FUNCTION: 0x005D5E70
int CClientExoApp::GetGameMode()
{
    if (gameModeController != 0) {
        return gameModeController->GetGameMode();
    }
    return -1;
}

// From src/App/0x005D5E90_CClientExoApp_SetGameMode.cpp
// FUNCTION: 0x005D5E90
void CClientExoApp::SetGameMode(int mode, int force, void* data)
{
    gameModeController->SetGameMode(mode, force, (GameModeRequestDataAccess*)(data));
}

// From src/App/0x005D6B30_CClientExoApp_GetControlledCreatureArea.cpp
// FUNCTION: 0x005D6B30
CCArea* CClientExoApp::GetControlledCreatureArea()
{
    return (CCArea*)(GetAreaById(GetControlledCreatureAreaId()));
}

// From src/App/0x005D81C0_CClientExoApp_SetTimeScale.cpp
// FUNCTION: 0x005D81C0
void CClientExoApp::SetTimeScale(float target, float duration, unsigned int id)
{
    if (id != 0xffffffff && !timeScaleHolds.VectorContains(id)) {
        return;
    }
    timeScale.from = timeScale.current;
    timeScale.to = target;
    timeScale.duration = duration;
    timeScale.elapsed = 0.0f;
    if (duration > 0.0f) {
        double c = timeScale.current;
        *(volatile unsigned char*)&timeScale.active = 1;
        timeScale.current = (float)c;
        return;
    }
    timeScale.current = target;
    timeScale.active = 0;
}

// From src/App/0x005D8240_CClientExoApp_ReleaseTimeScale.cpp
// FUNCTION: 0x005D8240
void CClientExoApp::ReleaseTimeScale(unsigned int id)
{
    if (timeScaleHolds.VectorContains(id)) {
        timeScaleHolds.RemoveValue(id);
        if (timeScaleHolds.empty()) {
            SetTimeScale(1.0f, 0.0f, -1);
        }
    }
}

// From src/App/0x005D94E0_CClientExoApp_GetClassInfo.cpp
// FUNCTION: 0x005D94E0
Messages::ClassInfo* CClientExoApp::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/App/0x005DC190_CClientExoApp_Clone.cpp
// FUNCTION: 0x005DC190
SmartData::SmartObject* CClientExoApp::Clone()
{
    return new CClientExoApp(*this);
}

// From src/App/0x005DC380_CClientExoApp_RegisterMessageHandlers.cpp
// FUNCTION: 0x005DC380
void CClientExoApp::RegisterMessageHandlers()
{
    CClientExoApp* self = (CClientExoApp*)MessageRegistry::Get();
    self->RegisterHandler_GUIDialogResultMessage();
    self = (CClientExoApp*)MessageRegistry::Get();
    self->RegisterHandler_LoadModuleSkipUnauthorizedMessage();
}

// From src/App/0x005DCC20_CClientExoApp_CreateInstance.cpp
// FUNCTION: 0x005DCC20
void* CClientExoApp::CreateInstance()
{
    if (g_clientExoApp == 0) {
        g_clientExoApp = new CClientExoApp();
    }
    return g_clientExoApp;
}

// From src/App/0x00745DF0_CClientExoApp_AcquireTimeScale.cpp
// FUNCTION: 0x00745DF0
void CClientExoApp::AcquireTimeScale(unsigned int creatureId)
{
    timeScaleHolds.push_back(creatureId);
}

// From src/App/0x005D4FC0_CClientExoApp_GetModule.cpp
// FUNCTION: 0x005D4FC0
CCModule* CClientExoApp::GetModule()
{
    CGameObject* obj = 0;
    if (objectArray) {
        objectArray->GetGameObject(moduleId, &obj);
        if (obj != 0) {
            return reinterpret_cast<CCModule*>(obj->vf1C());
        }
    }
    return 0;
}

// From src/App/0x005D5600_CClientExoApp_IsObjectInDialogOrCutscene.cpp
// FUNCTION: 0x005D5600
bool CClientExoApp::IsObjectInDialogOrCutscene(unsigned int objectId)
{
    if (gameModeController != 0) {
        GameModeDialog* mode = (GameModeDialog*)(g_clientExoApp->gameModeController->currentModeObject);
        switch (mode->modeNumber) {
        case 4:
            return mode->IsParticipant(objectId);
        case 5:
            return ((GameModeCutscene*)mode)->HasActor(objectId);
        }
    }
    return false;
}

// From src/App/0x005D5CD0_CClientExoApp_GetControlledCreatureAreaId.cpp
// FUNCTION: 0x005D5CD0
unsigned int CClientExoApp::GetControlledCreatureAreaId()
{
    unsigned int r = 0xffffffff;
    CCreature* c = (CCreature*)(GetControlledCreature());
    if (c != 0) {
        r = c->areaId;
    }
    return r;
}

// From src/App/0x005D5EA0_CClientExoApp_GetLoadingData.cpp
// FUNCTION: 0x005D5EA0
void* CClientExoApp::GetLoadingData()
{
    GameMode* mode = (GameMode*)(gameModeController->modes);
    GameModeLoadInfo* info = (GameModeLoadInfo*)(mode->observers);
    if (info != 0) {
        return info->unk130;
    }
    return 0;
}

// From src/App/0x005D6740_CClientExoApp_SetPaused.cpp
// FUNCTION: 0x005D6740
void CClientExoApp::SetPaused(bool paused, bool param2)
{
    if (pausedFlag.Get() == paused) {
        return;
    }
    if (!paused) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m != 0) {
            m = g_clientExoApp->GetModule();
            TutorialControl* tc = m->field_0x498;
            if (tc != 0 && tc->i88 != 0) {
                int ev = tc->i9c;
                if (ev != 0x42d || param2 == paused) {
                    tc->RefreshPopup();
                    return;
                }
                tc->SendEvent(0x42d, 0);
            }
        }
    }
    SetWorldClocksStopped(paused);
    gameModeController->OnPausedChanged(paused);
    if (paused) {
        GameModeController* controller = gameModeController;
        int mode = controller->currentMode;
        if (mode == 1 || mode == 0 || mode == 2 || mode == 4 || mode == 5) {
            {
                SoundManager::Get()->PlayOneShot(&PathTemp(L"audio_categories/ducking/OnGamePause"), 0, false, 0);
            }
        }
        if (mode == 3) {
            {
                SoundManager::Get()->SetCategoryPaused(L"VOambient", true);
            }
            {
                SoundManager::Get()->SetCategoryPaused(L"VOconversation", true);
            }
            {
                SoundManager::Get()->SetCategoryPaused(L"VOnarration", true);
            }
        }
    } else {
        {
            SoundManager::Get()->StopByPath(&PathTemp(L"audio_categories/ducking/OnGamePause"));
        }
        {
            SoundManager::Get()->SetCategoryPaused(L"VOambient", false);
        }
        {
            SoundManager::Get()->SetCategoryPaused(L"VOconversation", false);
        }
        {
            SoundManager::Get()->SetCategoryPaused(L"VOnarration", false);
        }
    }
    pausedFlag.Set(paused);
    secondPausedFlag.Set(param2);
    if (paused) {
        if (param2)
            pausedSince = GetTickCount();
    } else if (pausedSince != 0) {
        pausedTotal += GetTickCount() - pausedSince;
    }
}

// From src/App/0x005D6C20_CClientExoApp_RemakeTreeBounds.cpp
// FUNCTION: 0x005D6C20
void CClientExoApp::RemakeTreeBounds()
{
    CreatureArea* area = (CreatureArea*)GetControlledCreatureArea();
    if (area != 0) {
        EC::ChunkManager* cm = area->chunkManager;
        if (cm != 0) {
            cm->RemakeTreeBounds();
        }
    }
}

// From src/App/0x005D6D10_CClientExoApp_RefreshAreaCreatureLightSubsets.cpp
// FUNCTION: 0x005D6D10
void CClientExoApp::RefreshAreaCreatureLightSubsets(CArea* area)
{
    if (area != 0) {
        int count = area->creatures.size();
        for (int i = 0; (unsigned int)i < (unsigned int)count; ++i) {
            CCCreature* c = GetCreatureById(area->creatures[i]);
            if (c != 0) {
                c->UpdateLightSubsetIndex();
            }
        }
    }
}

// From src/App/0x005D8E50_CClientExoApp_ResetTimeScale.cpp
// FUNCTION: 0x005D8E50
void CClientExoApp::ResetTimeScale()
{
    timeScaleHolds.FUN_005198D0(0);
    SetTimeScale(1.0f, 0.0f, -1);
}

// From src/App/0x005DAD90_CClientExoApp_HandleMessage_LoadModuleSkipUnauthorizedMessage.cpp
// FUNCTION: 0x005DAD90
bool CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage(const ::LoadModuleSkipUnauthorizedMessage& message)
{
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::DialogBoxClosedMessage msg;
        Messages::Send(&msg, gui);
    }
    if (moduleName.size() != 0) {
        field_0x299 = true;
        LoadModule(moduleName, 0);
    }
    return true;
}

// From src/App/0x005DB5A0_CClientExoApp_RegisterHandler_LoadModuleSkipUnauthorizedMessage.cpp
// FUNCTION: 0x005DB5A0
void CClientExoApp::RegisterHandler_LoadModuleSkipUnauthorizedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(
        &CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage);
    if ((LoadModuleSkipUnauthorizedMessage::GetType::s_guard & 1) == 0) {
        LoadModuleSkipUnauthorizedMessage::GetType::s_guard |= 1;
        LoadModuleSkipUnauthorizedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &LoadModuleSkipUnauthorizedMessage::s_classInfo, h);
}

// From src/App/0x005D5460_CClientExoApp_UpdateGUI.cpp
// FUNCTION: 0x005D5460
void CClientExoApp::UpdateGUI(float delta, float time)
{
    guiSystem->Update(delta, time, 0);
    GameModeController* gmc = gameModeController;
    if (gmc != 0 && gmc->currentMode != 9) {
        GUI::GUIFloatyLayer* layer = (GUI::GUIFloatyLayer*)FloatyLayer::Get();
        layer->Update();
    }
}

// From src/App/0x005D54B0_CClientExoApp_UpdateSound.cpp
// FUNCTION: 0x005D54B0
void CClientExoApp::UpdateSound(float dt)
{
    CCModule* module = GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0) {
            SoundManager* sm = (SoundManager*)SoundManager::Get();
            char* listener = *(char**)((char*)sm + 0x90);
            Vec3f pos;
            if (listener != 0) {
                pos.x = *(float*)(listener + 0x10);
                pos.y = *(float*)(listener + 0x14);
                pos.z = *(float*)(listener + 0x18);
            } else {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
            }
            area->UpdateTriggersAtListener(&pos);
        }
    }
    GameModeController* gmc = gameModeController;
    ((SoundManager*)SoundManager::Get())->Update(gmc->GetGameMode(), dt);
}
