// The original translation unit of the object 0x005D4A50..0x007F3120 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GameMode.h"
#include "MapWithDescriptor.h"
#include "TutorialControl.h"
#include "GameModeData.h"
#include "GameModeFlyCam.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "NextPageMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PrevPageMessage.h"
#include "CameraRig.h"
#include "GameModeController.h"
#include "LodManager.h"
#include "GameModeDialog.h"
#include "GameModeExplore.h"
#include "PlayerSteering.h"
#include <windows.h>
#include "InputModes.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "Input.h"
#include "SaveLoadProxy.h"
#include "CAmbientDialogManager.h"
#include "SmartData/TokenManager.h"
#include "Eclipse/IPlatform.h"
#include "GUI/DragonAgeGUISystem.h"

Messages::ClassInfo GameMode::s_classInfo = {-1, 0};

#undef GameModeData

LodManager g_lodManager;

void *GetControlledCreature();

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

class GameModeController;

class CameraRig;

extern CClientExoApp *g_clientExoApp;

static __forceinline void SetCursorText(IGUISystem *gui, const ECBase::ECString &text)
{
    gui->SetCursor(const_cast<ECBase::ECString *>(&text));
}

static __forceinline int GetLastAxisX(const GameMode *mode)
{
    return mode->lastAxis.x;
}

static __forceinline int GetLastAxisY(const GameMode *mode)
{
    return mode->lastAxis.y;
}

// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" DWORD __stdcall GetTickCount();

unsigned int GameMode::s_timeInModes[13];

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

static __forceinline void SetPlatformCursor(const ECBase::ECString &name)
{
    GetPlatform(EclipseGame::Get())->SetCursorByName(const_cast<ECBase::ECString *>(&name));
}

// The token manager's object is cleared by name: the name is the caller's
// temporary.
static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

#undef CreateDirectory
#include <time.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "Console/Console.h"
#include "InputMapper.h"
#include "SpellRimSlots.h"
#include "GameModeCombat.h"
#include "GameModeDead.h"
#include "GameModeCutscene.h"
#include "GameModeFixed.h"
#include "GameModeGUI.h"
#include "GameModePregame.h"
#include "GameModeLoading.h"
#include "GameModeMovie.h"
#include "GameModePartyPicker.h"
#include "IGUISystem.h"
#include "ClientAIMaster.h"
#include "AIMaster.h"
#include "Math/SineFade.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "ShutDownToStartMenuMessage.h"
#include "GameModeCharGen.h"
#include "GUI/GUIMessage.h"
#include "OpenConsoleMessage.h"
#include "PauseMessage.h"
#include "UnpauseMessage.h"
#include "UserTogglePauseMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "RawInputMessage.h"
#include "SetGameModeMessage.h"
#include "TakeScreenshotMessage.h"
#include "CameraControllerExplore.h"
#include "CCArea.h"
#include "CCPlaceable.h"
#include "CScriptEvent.h"
#include "ECBase/ECDynArray.h"
#include "Eclipse/GroupedInputMappings.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "LocString.h"
#include "SaveGame.h"
#include "CCParty.h"
#include "CCCreatureStats.h"
#include "DateTimeLocalization.h"
#include "Renderer/ShaderParameter.h"

bool IsLogSuppressed();

// The request queue as the engine array it is used as (the header declares the
// std::vector it derives from).
typedef ECBase::ECDynArray<GameModeRequest> RequestArray;

// Out of line in the exe: the queue's sized constructor (the constructor) and
// its release (the destructor).
template __declspec(noinline) std::vector<GameModeRequest>::vector(size_type count);

template __declspec(noinline) std::vector<GameModeRequest>::~vector();

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

extern const unsigned short DAT_00AF02C0;

typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage,
                                                        &GameModeController::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeController::HandleMessage_GameMessage);
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    SmartData::IAttribute *tokens = &manager->tokens;
    manager->ClearObject(tokens->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

#include "AnimationEvent.h"
#include "GdaTables.h"
#include "AnimationRequest.h"
#include "GameModes.h"
#include "EffectMatcherVector.h"
#include "CCObject.h"

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

namespace
{

class EffectMatchers : public EffectMatcherVector
{
  public:
    __forceinline EffectMatchers(EffectMatcher::Predicate test, int kind, bool inverted) : EffectMatcherVector(0)
    {
        EffectMatcher matcher(test, kind, inverted);
        push_back(matcher);
    }
};

} // namespace

// FUNCTION: 0x005D4A50
Messages::ClassInfo *CClientExoApp::StaticClassInfo(){DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// Emit the shared virtual destructor and vftable for verification.
// FUNCTION: 0x005D4AB0 GameModeData::~GameModeData
GameModeData *CreateGameModeDataForVtable()
{
    return new GameModeData;
}

// FUNCTION: 0x00694210
GameMode::GameMode(int arg1, void *camera)
{
    cameraRig = (CameraRig *)camera;
    field_0x6C = 0.75f;
    field_0x60 = 0;
    positionBlendFlag = 0;
    idleTime = 0.0f;
    disablesSaving = 0;
    enablesSaving = 0;
    field_0x80 = 0;
    enterTime = 0;
    modeNumber = -1;
}

// From src/GameModes/0x00694280_GameMode_GameMode.cpp
// FUNCTION: 0x00694280
GameMode::~GameMode()
{
}

// From src/GameModes/0x006942A0_GameMode_AcceptData.cpp
// FUNCTION: 0x006942A0
bool GameMode::AcceptData(void *data)
{
    if (data != 0)
    {
        static_cast<GameModeData *>(data)->FreeContents();
    }
    return true;
}

// From src/GameModes/0x006942C0_GameMode_UpdateCamera.cpp
// FUNCTION: 0x006942C0
void GameMode::UpdateCamera(float dt)
{
    if (cameraRig != 0)
    {
        cameraRig->Update(dt);
    }
}

// From src/GameModes/0x006942E0_GameMode_SetLodBandEdges.cpp
// FUNCTION: 0x006942E0
void GameMode::SetLodBandEdges()
{
    g_lodManager.SetBandEdge(0, 1e+01f, 1e+01f);
    g_lodManager.SetBandEdge(1, 0.0f, 0.0f);
    g_lodManager.SetBandEdge(2, 29.0f, 1e+01f);
    g_lodManager.skipDistanceScale = false;
}

// FUNCTION: 0x00694340
void GameMode::ResetTimeInModes()
{
    for (int i = 0; i < 13; ++i)
    {
        s_timeInModes[i] = 0;
    }
}

// FUNCTION: 0x00694390
void GameMode::SendTimeInModesTelemetry()
{
    ECBase::ECString s;
    ECBase::ECString::Format(&s, L"Explore_%u", s_timeInModes[0] / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, L"Combat_%u", s_timeInModes[1] / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, L"Dialog_%u", s_timeInModes[4] / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, L"Cutscene_%u", s_timeInModes[5] / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, L"Chargen_%u", s_timeInModes[11] / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    ECBase::ECString::Format(&s, L"PartyPick_%u", s_timeInModes[12] / 1000);
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x5449444c, &s, 0);

    GameMode::ResetTimeInModes();
}

// FUNCTION: 0x006945A0
void GameMode::Leave(int arg)
{
    int idx = modeNumber;
    DWORD now = GetTickCount();
    s_timeInModes[idx] = s_timeInModes[idx] + (now - enterTime);
    ClearTokenObject(L"GameMode");
}

// FUNCTION: 0x00694640
void GameMode::Update(float dt)
{
    UpdateCamera(dt);
    if (ShouldUpdateLod())
    {
        g_lodManager.Update(dt);
    }
    UpdateInputContext();
    UpdateCursorShape(dt);
    CAmbientDialogManager::Get()->Update(dt);
    if (g_clientExoApp->GetModule() != 0)
    {
        if (UpdatesModule())
        {
            g_clientExoApp->GetModule()->Update(dt);
        }
    }
}

// From src/GameModes/0x006946E0_GameMode_OnPausedChanged.cpp
// FUNCTION: 0x006946E0
void GameMode::OnPausedChanged(bool paused)
{
    if (!paused)
    {
        CCModule *m = g_clientExoApp->GetModule();
        if (m != 0)
        {
            if (g_clientExoApp->GetModule()->field_0x498 != 0)
            {
                g_clientExoApp->GetModule()->field_0x498->ClearPendingFlag();
            }
        }
    }
}

// FUNCTION: 0x00694730
void GameMode::UpdateInputContext()
{
    if (g_clientExoApp->guiSystem->MouseOverInterface())
    {
        ActivateInputMode(2, L"CursorOverGUI");
    }
    else
    {
        DeactivateInputMode(2, L"CursorOverGUI");
    }
}

// FUNCTION: 0x00694800
void GameMode::UpdateCursorShape(float dt)
{
    SetCursorText(g_clientExoApp->guiSystem, L"");
}

// FUNCTION: 0x00694880
void GameMode::UpdateIdleCursor(float dt)
{
    int axis = 0x2b;
    AxisPair p;
    Input::Get()->AxisPair((int *)&p, &axis);
    bool changed = (p.x != GetLastAxisX(this) || p.y != GetLastAxisY(this));
    if (changed)
    {
        idleTime = 0.0f;
        SetPlatformCursor(L"standard");
    }
    else
    {
        dt = idleTime + dt;
        idleTime = dt;
        if (dt > 3.0f)
        {
            SetPlatformCursor(L"hidden_cursor");
        }
    }
    static_cast<AxisPair &>(lastAxis) = p;
}

// FUNCTION: 0x00694990
void *GetControlledCreature()
{
    return g_clientExoApp->GetControlledCreature();
}

// FUNCTION: 0x006949A0
void GameMode::ProcessGUIRequest()
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->ShowPendingDialogBox();
    }
}

// From src/GameModes/0x006949C0_GameModeController_RequestCameraReset.cpp
// FUNCTION: 0x006949C0
void __fastcall GameModeController::RequestCameraReset(GameMode *)
{
    g_clientExoApp->gameModeController->cameraController->resetPending = true;
}

// From src/GameModes/0x006949E0_GameMode_RegisterHandler_NextPageMessage.cpp
// FUNCTION: 0x006949E0
void GameMode::RegisterHandler_NextPageMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, NextPageMessage, &GameMode::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(sizeof(Handler));
    if (h != 0)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(&GameMode::HandleMessage_NextPageMessage);
    }
    else
    {
        h = 0;
    }
    if ((NextPageMessage::GetType::s_guard & 1) == 0)
    {
        NextPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        NextPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(GameMode::StaticClassInfo(), &NextPageMessage::s_classInfo, h);
}

// From src/GameModes/0x00694A60_GameMode_RegisterHandler_PrevPageMessage.cpp
// FUNCTION: 0x00694A60
void GameMode::RegisterHandler_PrevPageMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, PrevPageMessage, &GameMode::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(&GameMode::HandleMessage_PrevPageMessage);
    }
    else
    {
        h = 0;
    }
    if ((PrevPageMessage::GetType::s_guard & 1) == 0)
    {
        PrevPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PrevPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(GameMode::StaticClassInfo(), &PrevPageMessage::s_classInfo, h);
}

// FUNCTION: 0x00694AE0
void GameMode::Enter()
{
    GetPlatform(EclipseGame::Get())->ReleaseCursor();
    RegisterClass();
    SmartData::TokenManager::Get()->RegisterToken(L"GameMode", this);
    SetLodBandEdges();
    g_lodManager.bandPassTimer = -1.0f;
    SaveLoadProxy *proxy;
    if (disablesSaving != 0)
    {
        proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 0;
    }
    else
    {
        if (enablesSaving == 0)
            goto done;
        proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 1;
    }
    proxy->PublishSavingEnabled();
done:
    DWORD t = GetTickCount();
    idleTime = s_idleCursorSeconds;
    enterTime = t;
    int key = 0x2b;
    int out[2];
    int *pair = Input::Get()->AxisPair(out, &key);
    lastAxis.x = pair[0];
    lastAxis.y = pair[1];
}

// From src/GameModes/0x00694C20_GameMode_RegisterMessageHandlers.cpp
// FUNCTION: 0x00694C20
void GameMode::RegisterMessageHandlers()
{
    GameMode *self = (GameMode *)MessageRegistry::Get();
    self->RegisterHandler_NextPageMessage();
    self = (GameMode *)MessageRegistry::Get();
    self->RegisterHandler_PrevPageMessage();
}

const float GameMode::s_idleCursorSeconds = 3.0f;

// Both handlers only return true: the linker folded them into Stub::ReturnTrue_4 (0x00722AE0).
bool GameMode::HandleMessage_NextPageMessage(void *message)
{
    return true;
}

bool GameMode::HandleMessage_PrevPageMessage(void *message)
{
    return true;
}

// the exe folds these trivial bodies with Stub::ReturnTrue (0x004137C0)
bool GameMode::RunsWorld()
{
    return true;
}

bool GameMode::ShouldUpdateLod()
{
    return true;
}

bool GameMode::UpdatesModule()
{
    return true;
}

// the exe folds these trivial bodies with Stub::ReturnFalse (0x005C5E80)
bool GameMode::IsBaseMode()
{
    return false;
}

bool GameMode::RunsAmbientDialog()
{
    return false;
}

bool GameMode::RunsPerception()
{
    return false;
}

bool GameMode::ShouldShowSelectionRings()
{
    return false;
}

// the exe folds these trivial bodies with Stub::NoOp (0x005BDCF0)
void GameMode::RetargetCamera()
{
}

void GameMode::vf6C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GameMode::GetCameraPose(void *, void *)
{
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool GameMode::SetLoadKind(unsigned short)
{
    return false;
}

// From src/Animation/0x00694C40_AnimationEvent_GetAnimationId.cpp
// FUNCTION: 0x00694C40
int AnimationEvent::GetAnimationId()
{
    return GdaTables::GetAnimId(this->name18);
}

// From src/Game/0x00694CB0_AnimationRequest_AnimationRequest.cpp
// FUNCTION: 0x00694CB0
AnimationRequest::AnimationRequest()
{
    speed = 1.0f;
    state = 0;
    animId = 0;
    durationMs = 0;
    flag = 0;
    counter = 0;
}

// FUNCTION: 0x007F2FF0
void __cdecl GameModes::ClearType2EffectVisualsInArea()
{
    CCArea *first = g_clientExoApp->GetModule()->CurrentArea();
    if (first != 0)
    {
        CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> &ids = area->objectIds;
        if (ids.size() > 0)
        {
            do
            {
                CCObject *obj = g_clientExoApp->GetObjectById(ids[i]);
                if (obj != 0 && obj->ShouldShowInteractiveEffect())
                {
                    EffectMatchers vec(&EffectMatcher::TypeIs, 2, false);
                    obj->StopEffectVisualsMatching(&vec);
                }
                ++i;
            } while (i < ids.size());
        }
    }
}

// FUNCTION: 0x00AD1170 `dynamic initializer for 'DAT_00c35174''
// FUNCTION: 0x00AD6FF0 `dynamic atexit destructor for 'DAT_00c35174''
MapWithDescriptor DAT_00c35174((LocString()));
