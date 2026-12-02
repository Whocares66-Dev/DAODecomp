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
#include "FindAbilityChainsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AreaTransitionMessage.h"
#include "ExitToStartMenuMessage.h"
#include "GameModeCharGen.h"
#include "PerformAbilityMessage.h"
#include "ShowAllGuiLabelsMessage.h"
#include "ShowPartyPickerMessage.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"

Messages::ClassInfo GameModeGUI::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage,
                                                        &GameModeGUI::HandleMessage>
    FindAbilityChainsHandler;

template <> inline FindAbilityChainsHandler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const FindAbilityChainsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GameModeGUI::HandleMessage_FindAbilityChainsMessage;
}

extern LodManager g_lodManager;

template <> void MessageFactoryRegistry::RegisterText<FindAbilityChainsMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<AreaTransitionMessage>(const ECBase::ECString &);

static __forceinline void ActivateInputMode(int slot, const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int slot, const ECBase::ECString &name)
{
    static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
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

// FUNCTION: 0x00717BA0
void GameModeGUI::SetFinished()
{
    closeSceneCompletely.Set(true);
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
    int mode = *reinterpret_cast<const int *>(g_clientExoApp->gameModeController->baseRequest.unk0);
    GameMode *currentMode = g_clientExoApp->gameModeController->currentModeObject;
    if (currentMode != 0)
    {
        GameModeController *controller = g_clientExoApp->gameModeController;
        GameMode *target = controller->modes[mode];
        Messages::Send(const_cast<PerformAbilityMessage *>(&message), target);
        GameModeController *controllerAfterSend = g_clientExoApp->gameModeController;
        GameMode *modeObject = controllerAfterSend->modes[mode];
        if (modeObject->IsInTargetingMode() == reinterpret_cast<void *>(1))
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
    ev->SetObject(0, messageRef.field8);
    ev->type = 0x52;
    g_clientExoApp->aiMaster->DeliverNow(hero, messageRef.field4, 10, ev);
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
    unk95 = other.unk95;
    screen = other.screen;
}

// FUNCTION: 0x007187D0
void GameModeGUI::Enter()
{
    closeSceneCompletely.Set(false);
    unk95 = 1;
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
    if (unk95)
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
    FindAbilityChainsHandler *h = new FindAbilityChainsHandler();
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&FindAbilityChainsMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, AreaTransitionMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718A60;
template <> inline Handler_0x00718A60::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const AreaTransitionMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_AreaTransitionMessage);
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&AreaTransitionMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ExitToStartMenuMessage,
                                                        &GameModeGUI::HandleMessage>
    Handler_0x00718AF0;
template <> inline Handler_0x00718AF0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const ExitToStartMenuMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeCharGen::HandleMessage_ExitToStartMenuMessage);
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ExitToStartMenuMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, PerformAbilityMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718B80;
template <> inline Handler_0x00718B80::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const PerformAbilityMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GameModeGUI::HandleMessage_PerformAbilityMessage;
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PerformAbilityMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, GiftItemMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718C10;
template <> inline Handler_0x00718C10::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const GiftItemMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_GiftItemMessage);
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GiftItemMessage::s_classInfo, (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowAllGuiLabelsMessage,
                                                        &GameModeGUI::HandleMessage>
    Handler_0x00718CA0;
template <> inline Handler_0x00718CA0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const ShowAllGuiLabelsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage);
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShowAllGuiLabelsMessage::s_classInfo,
                   (unsigned int)h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowPartyPickerMessage,
                                                        &GameModeGUI::HandleMessage>
    Handler_0x00718D30;
template <> inline Handler_0x00718D30::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const ShowPartyPickerMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameMode::HandleMessage_ShowPartyPickerMessage);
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShowPartyPickerMessage::s_classInfo,
                   (unsigned int)h);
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

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00718EB0
int GameModeGUI::RegisterClass()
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
#pragma warning(pop)

// FUNCTION: 0x00719080
GameModeGUI::GameModeGUI(GameModeController *controller, CameraRig *camera)
    : GameMode(reinterpret_cast<int>(controller), camera), closeSceneCompletely(false)
{
    wasPaused = false;
    unk95 = 1;
    screen = -1;
    modeNumber = 3;

    RegisterMessageText<FindAbilityChainsMessage>(L"FindAbilityChainsMessage");
    RegisterMessageText<AreaTransitionMessage>(L"AreaTransitionMessage");
    AddNamedMember(L"CloseSceneCompletely", &closeSceneCompletely);
}
