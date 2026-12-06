// The original translation unit of the object 0x00717BA0..0x007199D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "FindAbilityChainsMessage.h"
#include "MapWithDescriptor.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include "AreaTransitionMessage.h"
#include "VC8StringOperations.h"
#include "GameModeGUI.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "GUI/GUICharacterRecord.h"
#include "GUI/GUICharGen.h"
#include "HideFullScreenGUIMessage.h"
#include "InputModes.h"
#include "LodManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/TokenManager.h"
#include "TutorialControl.h"
#include "WorldMap.h"
#include "CClientExoApp.h"
#include "GiftItemMessage.h"
#include "CCParty.h"
#include "MessageRegistry.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ExitToStartMenuMessage.h"
#include "GameModeCharGen.h"
#include "PerformAbilityMessage.h"
#include "ShowAllGuiLabelsMessage.h"
#include "ShowPartyPickerMessage.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"

Messages::ClassInfo FindAbilityChainsMessage::s_classInfo = {-1, 0};

unsigned int FindAbilityChainsMessage::GetType::s_guard;

Messages::ClassInfo GameModeGUI::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage,
                                                        &GameModeGUI::HandleMessage>
    GuiFindAbilityChainsHandler;

template <> inline GuiFindAbilityChainsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeGUI::HandleMessage_FindAbilityChainsMessage);
}

extern LodManager g_lodManager;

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

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

template <class T> static __forceinline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

#include "GameMode.h"
#include "GameModeData.h"
#include "GameModeFlyCam.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "NextPageMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "PrevPageMessage.h"
#include "CameraRig.h"
#include "GameModeDialog.h"
#include "GameModeExplore.h"
#include "PlayerSteering.h"
#include <windows.h>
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
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "Input.h"
#include "SaveLoadProxy.h"
#include "CAmbientDialogManager.h"
#include "Eclipse/IPlatform.h"
#undef GameModeData

void *GetControlledCreature();

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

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

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

static __forceinline void SetPlatformCursor(const ECBase::ECString &name)
{
    GetPlatform(EclipseGame::Get())->SetCursorByName(const_cast<ECBase::ECString *>(&name));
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
#include "GameModePregame.h"
#include "GameModeLoading.h"
#include "GameModeMovie.h"
#include "GameModePartyPicker.h"
#include "IGUISystem.h"
#include "ClientAIMaster.h"
#include "Math/SineFade.h"
#include "ShutDownToStartMenuMessage.h"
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
#include "ECBase/ECDynArray.h"
#include "Eclipse/GroupedInputMappings.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "LocString.h"
#include "SaveGame.h"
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

#include "Animation/AnimationManager.h"
#include "CharGenGoBackMessage.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"

Messages::ClassInfo GameModeCharGen::s_classInfo = {-1, 0};

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, FindAbilityChainsMessage,
                                                        &GameModeCharGen::HandleMessage>
    CharGenFindAbilityChainsHandler;

template <> inline CharGenFindAbilityChainsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_FindAbilityChainsMessage);
}

#include "CRules.h"

extern CRules *g_rules;

#include "PCH/GUIPCH.h"

// FUNCTION: 0x00717BA0
void GameModeGUI::SetFinished()
{
    closeSceneCompletely.Set(true);
}

// From src/Messaging/0x00717BC0_ExitToStartMenuMessage_GetType.cpp
// FUNCTION: 0x00717BC0
void *ExitToStartMenuMessage::GetType()
{
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00717C00_FindAbilityChainsMessage_GetType.cpp
// FUNCTION: 0x00717C00
void *FindAbilityChainsMessage::GetType()
{
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00717C40_FindAbilityChainsMessage_InitType.cpp
// FUNCTION: 0x00717C40
void FindAbilityChainsMessage::InitType()
{
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00717CA0_FindAbilityChainsMessage_Read.cpp
// FUNCTION: 0x00717CA0
void FindAbilityChainsMessage::Read(void *stream)
{
    Messages::DataStream *ar = (Messages::DataStream *)stream;
    ar->ReadUInt32(&this->creatureId);
    ar->ReadInt32(&this->abilityKind);
    ar->ReadUInt32(&this->showInCharGenMask);
}

// From src/Messaging/0x00717CE0_FindAbilityChainsMessage_Create.cpp
// FUNCTION: 0x00717CE0
void *FindAbilityChainsMessage::Create()
{
    return new FindAbilityChainsMessage();
}

// From src/Messaging/0x00717D60_AreaTransitionMessage_AreaTransitionMessage.cpp
// FUNCTION: 0x00717D60
AreaTransitionMessage::AreaTransitionMessage()
{
    toPinIndex = 0;
}

// From src/Messaging/0x00717DC0_AreaTransitionMessage_GetType.cpp
// FUNCTION: 0x00717DC0
void *AreaTransitionMessage::GetType()
{
    if ((AreaTransitionMessage::GetType::s_guard & 1) == 0)
    {
        AreaTransitionMessage::GetType::s_guard = AreaTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00717E00_AreaTransitionMessage_InitType.cpp
// FUNCTION: 0x00717E00
void AreaTransitionMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00717E60_AreaTransitionMessage_GetName.cpp
// FUNCTION: 0x00717E60
void *AreaTransitionMessage::GetName()
{
    static ECBase::ECString s_name(L"AreaTransitionMessage");
    return &s_name;
}

// From
// src/Messaging/0x00717ED0_AreaTransitionMessage_AreaTransitionMessage_constAreaTransitionMessage.cpp
// FUNCTION: 0x00717ED0
AreaTransitionMessage::AreaTransitionMessage(const AreaTransitionMessage &other)
    : Messages::GameMessage(other), fromAreaTag(other.fromAreaTag)
{
    toPinIndex = other.toPinIndex;
}

// FUNCTION: 0x00717FA0
void GameModeGUI::Update(float dt)
{
    if (ShouldUpdateLod())
    {
        g_lodManager.Update(dt);
    }
    UpdateInputContext();
    UpdateCursorShape(dt);
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharacterRecord *characterRecord = static_cast<GUI::GUICharacterRecord *>(gui->Scene(8));
        if (characterRecord != 0 && characterRecord->shown)
        {
            characterRecord->UpdatePaperdoll(dt);
        }
        GUI::GUICharGen *characterGeneration = static_cast<GUI::GUICharGen *>(gui->Scene(1));
        if (characterGeneration != 0 && characterGeneration->shown)
        {
            characterGeneration->UpdatePaperdoll(dt);
        }
        GUI::GUICharacterRecord *partyRecord = static_cast<GUI::GUICharacterRecord *>(gui->Scene(0));
        if (partyRecord != 0 && partyRecord->shown)
        {
            partyRecord->UpdatePaperdoll(dt);
        }
    }
    if (g_clientExoApp->GetParty() != 0)
    {
        g_clientExoApp->GetParty()->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
}

// FUNCTION: 0x00718090
bool GameModeGUI::HandleMessage_FindAbilityChainsMessage(const FindAbilityChainsMessage &message)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(message.creatureId);
    if (creature != 0)
    {
        if (creature->GetStats() != 0)
        {
            creature->GetStats()->FindAbilityChains(message.abilityKind, message.showInCharGenMask);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007180E0
bool GameModeGUI::HandleMessage_AreaTransitionMessage(const ::AreaTransitionMessage &messageRef)
{
    WorldMap *wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
    {
        wm->BeginTravelFromAreaTransition(const_cast<ECBase::ECString *>(&messageRef.fromAreaTag),
                                          messageRef.toPinIndex);
    }
    return true;
}

// FUNCTION: 0x00718110
bool GameModeGUI::HandleMessage_PerformAbilityMessage(const PerformAbilityMessage &message)
{
    // GameModeRequest exposes its mode word through the request storage.
    int mode = g_clientExoApp->gameModeController->baseRequest.mode;
    GameMode *currentMode = g_clientExoApp->gameModeController->currentModeObject;
    if (currentMode != 0)
    {
        GameModeController *controller = g_clientExoApp->gameModeController;
        GameMode *target = controller->modes[mode];
        Messages::Send(const_cast<PerformAbilityMessage *>(&message), target);
        GameModeController *controllerAfterSend = g_clientExoApp->gameModeController;
        GameMode *modeObject = controllerAfterSend->modes[mode];
        if (modeObject->IsInTargetingMode() == 1)
        {
            CClientExoApp *app = g_clientExoApp;
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(app->guiSystem);
            if (gui != 0)
            {
                app->GetParty()->Select(gui->selectedChar.Get(), false);
            }
            HideFullScreenGUIMessage msg;
            GameModeController *currentController = g_clientExoApp->gameModeController;
            Messages::Send(&msg, currentController);
        }
    }
    return true;
}

// FUNCTION: 0x00718210
bool GameModeGUI::HandleMessage_GiftItemMessage(const ::GiftItemMessage &messageRef)
{
    unsigned int hero = g_clientExoApp->GetParty()->GetHero();
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = hero;
    ev->SetObject(0, messageRef.itemId);
    ev->type = 0x52;
    g_clientExoApp->aiMaster->DeliverNow(hero, messageRef.recipientId, 10, ev);
    g_clientExoApp->aiMaster->Update(0);
    return true;
}

// FUNCTION: 0x007182E0
bool GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage(const ShowAllGuiLabelsMessage &msg)
{
    ECBase::ECString text(static_cast<long>(msg.showLabels), 0);
    ECBase::ECString name(L"Map.ShowAllLabels");
    g_clientExoApp->guiSystem->InvokeOnScene(0xf, &name, &text);
    return true;
}

// From
// src/GameModes/0x007183A0_GameMode_HandleMessage_ShowPartyPickerMessage.cpp
// FUNCTION: 0x007183A0
bool GameMode::HandleMessage_ShowPartyPickerMessage(void *message)
{
    g_clientExoApp->gameModeController->SetGameMode(0xc, 0, 0);
    return true;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int GameMode::IsInTargetingMode()
{
    return 0;
}

// FUNCTION: 0x007183C0
void GameModeGUI::SetScreen(int screenId)
{
    screen = screenId;
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (g_clientExoApp->gameModeController->GetGameMode() == 3 && gui != 0)
    {
        gui->ShowOnlyFullScreen(screen);
    }
}

// From src/Messaging/0x00718400_FindAbilityChainsMessage_Clone.cpp
// FUNCTION: 0x00718400
void *FindAbilityChainsMessage::Clone()
{
    return new FindAbilityChainsMessage(*this);
}

// From src/Messaging/0x00718480_FindAbilityChainsMessage_GetName.cpp
// FUNCTION: 0x00718480
void *FindAbilityChainsMessage::GetName()
{
    static ECBase::ECString s_name(L"FindAbilityChainsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void FindAbilityChainsMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void FindAbilityChainsMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FindAbilityChainsMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FindAbilityChainsMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void FindAbilityChainsMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x007184F0_AreaTransitionMessage_Create.cpp
// FUNCTION: 0x007184F0
void *AreaTransitionMessage::Create()
{
    return new AreaTransitionMessage();
}

// From src/Messaging/0x00718560_AreaTransitionMessage_Clone.cpp
// FUNCTION: 0x00718560
void *AreaTransitionMessage::Clone()
{
    return new AreaTransitionMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AreaTransitionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AreaTransitionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AreaTransitionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AreaTransitionMessage::vf20(int, int, int, int)
{
}

// FUNCTION: 0x007185F0
GameModeGUI::~GameModeGUI()
{
    g_clientExoApp->guiSystem->PopAllFullScreens();
    ClearTokenObject(L"SaveLoad");
}

// FUNCTION: 0x00718700
Messages::ClassInfo *GameModeGUI::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00718730
bool GameModeGUI::IsFinished()
{
    return closeSceneCompletely.Get();
}

// FUNCTION: 0x00718740
bool GameModeGUI::IsInterruptible()
{
    return !closeSceneCompletely.Get();
}

// FUNCTION: 0x00718760
GameModeGUI::GameModeGUI(const GameModeGUI &other) : GameMode(other), closeSceneCompletely(other.closeSceneCompletely)
{
    wasPaused = other.wasPaused;
    popFullScreensOnLeave = other.popFullScreensOnLeave;
    screen = other.screen;
}

// FUNCTION: 0x007187D0
void GameModeGUI::Enter()
{
    closeSceneCompletely.Set(false);
    popFullScreensOnLeave = 1;
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeGUI");
    wasPaused = g_clientExoApp->pausedFlag.Get();
    g_clientExoApp->SetPaused(true, false);
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->SelectDefaultCharacter();
        gui->ShowOnlyFullScreen(screen);
    }
}

// FUNCTION: 0x007188C0
void GameModeGUI::Leave(int arg)
{
    DeactivateInputMode(0, L"GameModeGUI");
    if (popFullScreensOnLeave)
    {
        g_clientExoApp->guiSystem->PopAllFullScreens();
    }
    GameMode::Leave(arg);
    if (g_clientExoApp->GetModule() != 0)
    {
        if (g_clientExoApp->GetModule()->field_0x498 != 0)
        {
            CCModule *m = g_clientExoApp->GetModule();
            m->field_0x498->SetEnabled(0);
        }
    }
    CClientExoApp *app = g_clientExoApp;
    if (app->pausedFlag.Get() && !wasPaused)
    {
        app->SetPaused(false, false);
    }
}

// FUNCTION: 0x007189D0
void GameModeGUI::RegisterHandler_FindAbilityChainsMessage()
{
    GuiFindAbilityChainsHandler *h = new GuiFindAbilityChainsHandler();
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &FindAbilityChainsMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, AreaTransitionMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718A60;

template <> inline Handler_0x00718A60::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeGUI::HandleMessage_AreaTransitionMessage);
}

// FUNCTION: 0x00718A60
void GameModeGUI::RegisterHandler_AreaTransitionMessage()
{
    Handler_0x00718A60 *h = new Handler_0x00718A60();
    if ((AreaTransitionMessage::GetType::s_guard & 1) == 0)
    {
        AreaTransitionMessage::GetType::s_guard = AreaTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AreaTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &AreaTransitionMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ExitToStartMenuMessage,
                                                        &GameModeGUI::HandleMessage>
    Handler_0x00718AF0;

template <> inline Handler_0x00718AF0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_ExitToStartMenuMessage);
}

// FUNCTION: 0x00718AF0
void GameModeGUI::RegisterHandler_ExitToStartMenuMessage()
{
    Handler_0x00718AF0 *h = new Handler_0x00718AF0();
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ExitToStartMenuMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, PerformAbilityMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718B80;

template <> inline Handler_0x00718B80::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeGUI::HandleMessage_PerformAbilityMessage);
}

// FUNCTION: 0x00718B80
void GameModeGUI::RegisterHandler_PerformAbilityMessage()
{
    Handler_0x00718B80 *h = new Handler_0x00718B80();
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &PerformAbilityMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, GiftItemMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718C10;

template <> inline Handler_0x00718C10::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeGUI::HandleMessage_GiftItemMessage);
}

// FUNCTION: 0x00718C10
void GameModeGUI::RegisterHandler_GiftItemMessage()
{
    Handler_0x00718C10 *h = new Handler_0x00718C10();
    if ((GiftItemMessage::GetType::s_guard & 1) == 0)
    {
        GiftItemMessage::GetType::s_guard = GiftItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GiftItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GiftItemMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowAllGuiLabelsMessage,
                                                        &GameModeGUI::HandleMessage>
    Handler_0x00718CA0;

template <> inline Handler_0x00718CA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage);
}

// FUNCTION: 0x00718CA0
void GameModeGUI::RegisterHandler_ShowAllGuiLabelsMessage()
{
    Handler_0x00718CA0 *h = new Handler_0x00718CA0();
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllGuiLabelsMessage::GetType::s_guard = ShowAllGuiLabelsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllGuiLabelsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ShowAllGuiLabelsMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowPartyPickerMessage,
                                                        &GameModeGUI::HandleMessage>
    Handler_0x00718D30;

template <> inline Handler_0x00718D30::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameMode::HandleMessage_ShowPartyPickerMessage);
}

// FUNCTION: 0x00718D30
void GameModeGUI::RegisterHandler_ShowPartyPickerMessage()
{
    Handler_0x00718D30 *h = new Handler_0x00718D30();
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ShowPartyPickerMessage::s_classInfo, h);
}

// FUNCTION: 0x00718DC0
SmartData::SmartObject *GameModeGUI::Clone()
{
    return new GameModeGUI(*this);
}

// FUNCTION: 0x00718E50
void GameModeGUI::RegisterMessageHandlers()
{
    GameModeGUI *self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_AreaTransitionMessage();
    self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityMessage();
    self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_GiftItemMessage();
    self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_ShowAllGuiLabelsMessage();
    self = (GameModeGUI *)MessageRegistry::Get();
    self->RegisterHandler_ShowPartyPickerMessage();
}

// FUNCTION: 0x00718EB0
void GameModeGUI::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeGUI::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00718F00 MessageFactoryRegistry::RegisterText<FindAbilityChainsMessage>

// FUNCTION: 0x00718FC0 MessageFactoryRegistry::RegisterText<AreaTransitionMessage>

// FUNCTION: 0x00719080
GameModeGUI::GameModeGUI(GameModeController *controller, CameraRig *camera)
    : GameMode(reinterpret_cast<int>(controller), camera), closeSceneCompletely(false)
{
    wasPaused = false;
    popFullScreensOnLeave = 1;
    screen = -1;
    modeNumber = 3;

    RegisterMessageText<FindAbilityChainsMessage>(L"FindAbilityChainsMessage");
    RegisterMessageText<AreaTransitionMessage>(L"AreaTransitionMessage");
    AddNamedMember(L"CloseSceneCompletely", &closeSceneCompletely);
}

// FUNCTION: 0x00719200
GameModeCharGen::GameModeCharGen(int a, int b) : GameMode(a, (void *)b)
{
    levelUp = false;
    wasPaused = false;
    finished = false;
    modeNumber = 0xb;
}

// FUNCTION: 0x00719250
bool GameModeCharGen::IsFinished()
{
    return finished;
}

// FUNCTION: 0x00719260
bool GameModeCharGen::IsInterruptible()
{
    return finished == false;
}

// FUNCTION: 0x00719270
GameModeCharGen::~GameModeCharGen()
{
}

// FUNCTION: 0x00719290
void GameModeCharGen::SetFinished()
{
    finished = true;
}

extern GUI::ScaleformManager *g_scaleformManager;

// FUNCTION: 0x007192A0
bool GameModeCharGen::HandleMessage_CharGenGoBackMessage(void *message)
{
    GuiMovie *movie = g_scaleformManager->FindMovie(HandleMessage_CharGenGoBackMessage::s_charGenScreenName);
    if (movie != 0)
    {
        GFxValue result;
        movie->Invoke("CharGen.GoBack", &result, 0, 0);
    }
    return true;
}

// FUNCTION: 0x00719310
Messages::ClassInfo *GameModeCharGen::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00719340
GameModeCharGen::GameModeCharGen(const GameModeCharGen &other) : GameMode(other)
{
    levelUp = other.levelUp;
    wasPaused = other.wasPaused;
    finished = other.finished;
}

// FUNCTION: 0x007193C0
void GameModeCharGen::Update(float dt)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    ai->Update(0);
    UpdateInputContext();
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharGen *charGen = static_cast<GUI::GUICharGen *>(gui->Scene(1));
        if (charGen != 0 && charGen->shown)
        {
            charGen->UpdatePaperdoll(dt);
        }
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party = g_clientExoApp->GetParty();
        party->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
    GameMode::Update(dt);
}

// FUNCTION: 0x00719450
bool GameModeCharGen::HandleMessage_FindAbilityChainsMessage(void *message)
{
    const FindAbilityChainsMessage *request = static_cast<const FindAbilityChainsMessage *>(message);
    CCCreature *creature = g_clientExoApp->GetCreatureById(request->creatureId);
    if (creature != 0)
    {
        creature->GetStats()->FindAbilityChains(request->abilityKind, request->showInCharGenMask);
        return true;
    }
    return false;
}

// FUNCTION: 0x00719490
void GameModeCharGen::RefreshPaperdoll()
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharGen *charGen = static_cast<GUI::GUICharGen *>(gui->Scene(1));
        if (charGen != 0 && charGen->shown)
        {
            charGen->paperdoll110->UpdateCharacterPortrait();
        }
    }
}

// FUNCTION: 0x007194D0
SmartData::SmartObject *GameModeCharGen::Clone()
{
    return new GameModeCharGen(*this);
}

// FUNCTION: 0x00719540
void GameModeCharGen::Enter()
{
    finished = false;
    GameMode::Enter();
    if (levelUp)
    {
        ActivateInputMode(0, L"GameModeCharGen_LevelUp");
    }
    else
    {
        ActivateInputMode(0, L"GameModeCharGen");
    }
    wasPaused = g_clientExoApp->pausedFlag.Get();
    g_clientExoApp->SetPaused(true, false);
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0)
        {
            id = 0xffffffff;
        }
        else
        {
            id = g_clientExoApp->GetControlledCreatureId();
        }
        gui->SetSelectedChar(id);
        if (levelUp)
        {
            gui->ShowOnlyFullScreen(0x2e);
        }
        else
        {
            gui->ShowOnlyFullScreen(1);
            Animation::AnimationManager::Get()->SetPaused(false);
        }
    }
    cameraRig->SetCollisionMode(0, true);
}

// FUNCTION: 0x00719690
void GameModeCharGen::Leave(int arg)
{
    DeactivateInputMode(0, L"GameModeCharGen");
    g_clientExoApp->guiSystem->CloseScene(1);
    GameMode::Leave(arg);
    CClientExoApp *app = g_clientExoApp;
    if (app->pausedFlag.Get() && !wasPaused)
    {
        app->SetPaused(false, false);
    }
    GUI::GUIPaperdoll::Shutdown();
}

// FUNCTION: 0x00719760
void GameModeCharGen::RegisterHandler_FindAbilityChainsMessage()
{
    CharGenFindAbilityChainsHandler *h = new CharGenFindAbilityChainsHandler();
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &FindAbilityChainsMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, ExitToStartMenuMessage,
                                                        &GameModeCharGen::HandleMessage>
    ExitToStartMenuHandler;

template <> inline ExitToStartMenuHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_ExitToStartMenuMessage);
}

// FUNCTION: 0x007197F0
void GameModeCharGen::RegisterHandler_ExitToStartMenuMessage()
{
    ExitToStartMenuHandler *h = new ExitToStartMenuHandler();
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ExitToStartMenuMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, CharGenGoBackMessage,
                                                        &GameModeCharGen::HandleMessage>
    CharGenGoBackHandler;

template <> inline CharGenGoBackHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_CharGenGoBackMessage);
}

// FUNCTION: 0x00719880
void GameModeCharGen::RegisterHandler_CharGenGoBackMessage()
{
    CharGenGoBackHandler *h = new CharGenGoBackHandler();
    if ((CharGenGoBackMessage::GetType::s_guard & 1) == 0)
    {
        CharGenGoBackMessage::GetType::s_guard = CharGenGoBackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenGoBackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &CharGenGoBackMessage::s_classInfo, h);
}

// FUNCTION: 0x00719910
void GameModeCharGen::RegisterMessageHandlers()
{
    GameModeCharGen *self = (GameModeCharGen *)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeCharGen *)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeCharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenGoBackMessage();
}

// FUNCTION: 0x00719940
void GameModeCharGen::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeCharGen::RegisterMessageHandlers();
    }
}

ECBase::ECString GameModeCharGen::HandleMessage_CharGenGoBackMessage::s_charGenScreenName(L"CharGen");

// FUNCTION: 0x00719990
int GetAbilityType(unsigned int ability, int hint)
{
    int value = hint;
    if (value == 0)
    {
        if (!g_rules->GetInt(1, ability, 0xe1a8f4ea, &value))
        {
            value = 0;
        }
    }
    return value;
}

// FUNCTION: 0x00AD1E30 `dynamic initializer for 'DAT_00c362c8''
// FUNCTION: 0x00AD7630 `dynamic atexit destructor for 'DAT_00c362c8''
MapWithDescriptor DAT_00c362c8((LocString()));
// FUNCTION: 0x00AD1E60 `dynamic initializer for 'DAT_00c36300''
// FUNCTION: 0x00AD7640 `dynamic atexit destructor for 'DAT_00c36300''
MapWithDescriptor DAT_00c36300((LocString()));
// FUNCTION: 0x00AD1E90 `dynamic initializer for 'DAT_00c36338''
// FUNCTION: 0x00AD7650 `dynamic atexit destructor for 'DAT_00c36338''
MapWithDescriptor DAT_00c36338((LocString()));
// FUNCTION: 0x00AD1EC0 `dynamic initializer for 'DAT_00c36370''
// FUNCTION: 0x00AD7660 `dynamic atexit destructor for 'DAT_00c36370''
MapWithDescriptor DAT_00c36370((LocString()));
// FUNCTION: 0x00AD1EF0 `dynamic initializer for 'DAT_00c363b0''
// FUNCTION: 0x00AD7680 `dynamic atexit destructor for 'DAT_00c363b0''
MapWithDescriptor DAT_00c363b0((LocString()));
// FUNCTION: 0x00AD1F20 `dynamic initializer for 'DAT_00c363e8''
// FUNCTION: 0x00AD7690 `dynamic atexit destructor for 'DAT_00c363e8''
MapWithDescriptor DAT_00c363e8((LocString()));
// FUNCTION: 0x00AD1F50 `dynamic initializer for 'DAT_00c36420''
// FUNCTION: 0x00AD76A0 `dynamic atexit destructor for 'DAT_00c36420''
MapWithDescriptor DAT_00c36420((LocString()));
// FUNCTION: 0x00AD1F80 `dynamic initializer for 'DAT_00c36458''
// FUNCTION: 0x00AD76B0 `dynamic atexit destructor for 'DAT_00c36458''
MapWithDescriptor DAT_00c36458((LocString()));
