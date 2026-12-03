#include "GameMode.h"
#include "TutorialControl.h"
#include "GameModeData.h"
#include "GameModeFlyCam.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "Stub.h"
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
    static_cast<InputModes *>(InputModes::Get())->Activate(&slot, name);
}

__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

int Stub_ReturnTrue_4();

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
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x0064CAF0
inline __declspec(noinline) Messages::ClassInfo *GameMode::StaticClassInfo() throw()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// From src/GameModes/0x0064D250_GameMode_GetLoadKind.cpp
// FUNCTION: 0x0064D250
unsigned short GameMode::GetLoadKind()
{
    return 0;
}

// FUNCTION: 0x0064D260
GameMode::GameMode(const GameMode &other)
    : SmartObject(other), cameraRig(other.cameraRig), modeNumber(other.modeNumber), field_0x60(other.field_0x60),
      positionBlendFlag(other.positionBlendFlag), disablesSaving(other.disablesSaving),
      enablesSaving(other.enablesSaving), field_0x6C(other.field_0x6C), enterTime(other.enterTime),
      idleTime(other.idleTime), lastAxis(other.lastAxis), field_0x80(other.field_0x80)
{
}

// From src/GameModes/0x0064D2E0_GameMode_GetClassInfo.cpp
// FUNCTION: 0x0064D2E0
Messages::ClassInfo *GameMode::GetClassInfo()
{
    return (Messages::ClassInfo *)(StaticClassInfo());
}

// From src/GameModes/0x0064D3A0_GameMode_Clone.cpp
// FUNCTION: 0x0064D3A0
SmartData::SmartObject *GameMode::Clone()
{
    return new GameMode(*this);
}

#pragma warning(push)
#pragma warning(disable : 4716)

// FUNCTION: 0x0064D410
int GameMode::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        GameMode::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

// From src/GameModes/0x0068CD50_GameModeDialog_UpdateCursorShape.cpp
// FUNCTION: 0x0068CD50
void GameModeDialog::UpdateCursorShape(float dt)
{
    GameMode::UpdateIdleCursor(dt);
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

// FUNCTION: 0x006949A0
void GameMode::ProcessGUIRequest()
{
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->ShowPendingDialogBox();
    }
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
        struct HandlerTarget
        {
            void *fn;
            int adj;
        } v;
        v.fn = (void *)Stub_ReturnTrue_4;
        v.adj = 0;
        *(HandlerTarget *)&h->handlerFn = v;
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)GameMode::StaticClassInfo(), (unsigned int *)&NextPageMessage::s_classInfo,
                   (unsigned int)h);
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
        struct TargetValue
        {
            void *fn;
            int adj;
        } v;
        v.fn = (void *)Stub_ReturnTrue_4;
        v.adj = 0;
        *(TargetValue *)&h->handlerFn = v;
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)GameMode::StaticClassInfo(), (unsigned int *)&PrevPageMessage::s_classInfo,
                   (unsigned int)h);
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

// From src/GameModes/0x0070AB10_GameModeExplore_SetLodBandEdges.cpp
// FUNCTION: 0x0070AB10
void GameModeExplore::SetLodBandEdges()
{
    GameMode::SetLodBandEdges();
    g_lodManager.skipDistanceScale = true;
}

// From src/GameModes/0x0070B950_GameModeExplore_OnPausedChanged.cpp
// FUNCTION: 0x0070B950
void GameModeExplore::OnPausedChanged(bool paused)
{
    GameMode::OnPausedChanged(paused);
    if ((unsigned char)paused == 0)
    {
        CCCreature *creature = static_cast<CCCreature *>(GetControlledCreature());
        if (creature != 0)
        {
            PlayerSteering *steering = creature->playerSteering;
            steering->StopIfNoInput();
        }
    }
}

// From
// src/GameModes/0x007183A0_GameMode_HandleMessage_ShowPartyPickerMessage.cpp
// FUNCTION: 0x007183A0
bool GameMode::HandleMessage_ShowPartyPickerMessage(void *message)
{
    g_clientExoApp->gameModeController->SetGameMode(0xc, 0, 0);
    return true;
}

// From src/GameModes/0x0076D560_GameModeFlyCam_Leave.cpp
// FUNCTION: 0x0076D560
void GameModeFlyCam::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeFlyCam");
    }
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    camera->SetNearFar(0.25f, g_cameraFarClipDistance);
    GameMode::Leave(arg);
}

const float GameMode::s_idleCursorSeconds = 3.0f;

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameMode::RunsWorld()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameMode::ShouldUpdateLod()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameMode::UpdatesModule()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameMode::IsBaseMode()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameMode::IsFinished()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameMode::IsInterruptible()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameMode::RunsAmbientDialog()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameMode::RunsPerception()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
int GameMode::ShouldShowSelectionRings()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameMode::TakesData()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GameMode::GetCameraPose(void *,void *)
{}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool GameMode::SetLoadKind(unsigned short)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void * GameMode::IsInTargetingMode()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameMode::RetargetCamera()
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameMode::vf6C()
{}
