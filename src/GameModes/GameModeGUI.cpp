// The original translation unit of the object 0x00717BA0..0x00719200 (tools/tu_map.py), functions in exe order.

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
#include "CameraRig.h"
#include "IGUISystem.h"
#include "LocString.h"

extern CClientExoApp *g_clientExoApp;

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
bool GameModeGUI::HandleMessage(const FindAbilityChainsMessage &message)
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
bool GameModeGUI::HandleMessage(const ::AreaTransitionMessage &messageRef)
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
bool GameModeGUI::HandleMessage(const PerformAbilityMessage &message)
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
bool GameModeGUI::HandleMessage(const ::GiftItemMessage &messageRef)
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
bool GameModeGUI::HandleMessage(const ShowAllGuiLabelsMessage &msg)
{
    ECBase::ECString text(static_cast<long>(msg.showLabels), 0);
    ECBase::ECString name(L"Map.ShowAllLabels");
    g_clientExoApp->guiSystem->InvokeOnScene(0xf, &name, &text);
    return true;
}

// From
// src/GameModes/0x007183A0_GameMode_HandleMessage_ShowPartyPickerMessage.cpp
// FUNCTION: 0x007183A0
bool GameMode::HandleMessage(const ShowPartyPickerMessage &)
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
inline Messages::ClassInfo *GameModeGUI::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00718730
inline bool GameModeGUI::IsFinished()
{
    return closeSceneCompletely.Get();
}

// FUNCTION: 0x00718740
inline bool GameModeGUI::IsInterruptible()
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
inline void GameModeGUI::Enter()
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
inline void GameModeGUI::Leave(int arg)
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

// FUNCTION: 0x00718DC0
SmartData::SmartObject *GameModeGUI::Clone()
{
    return new GameModeGUI(*this);
}

// identical body: the linker folds it with GameModeCharGen's and GameModeController's handlers (0x006400C0)
bool GameModeGUI::HandleMessage(const ::ExitToStartMenuMessage &)
{
    g_clientExoApp->ReturnToStartMenu(0);
    return true;
}

// FUNCTION: 0x00718E50
// FUNCTION: 0x007189D0 MessageRegistry::RegisterHandler<GameModeGUI,FindAbilityChainsMessage,{GameModeGUI::HandleMessage,0}>

// FUNCTION: 0x00718A60 MessageRegistry::RegisterHandler<GameModeGUI,AreaTransitionMessage,{GameModeGUI::HandleMessage,0}>

// FUNCTION: 0x00718AF0 MessageRegistry::RegisterHandler<GameModeGUI,ExitToStartMenuMessage,{GameModeGUI::HandleMessage,0}>

// FUNCTION: 0x00718B80 MessageRegistry::RegisterHandler<GameModeGUI,PerformAbilityMessage,{GameModeGUI::HandleMessage,0}>

// FUNCTION: 0x00718C10 MessageRegistry::RegisterHandler<GameModeGUI,GiftItemMessage,{GameModeGUI::HandleMessage,0}>

// FUNCTION: 0x00718CA0 MessageRegistry::RegisterHandler<GameModeGUI,ShowAllGuiLabelsMessage,{GameModeGUI::HandleMessage,0}>

// FUNCTION: 0x00718D30 MessageRegistry::RegisterHandler<GameModeGUI,ShowPartyPickerMessage,{GameModeGUI::HandleMessage,0}>

void GameModeGUI::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, FindAbilityChainsMessage, &GameModeGUI::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, AreaTransitionMessage, &GameModeGUI::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, ExitToStartMenuMessage, &GameModeGUI::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, PerformAbilityMessage, &GameModeGUI::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, GiftItemMessage, &GameModeGUI::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, ShowAllGuiLabelsMessage, &GameModeGUI::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeGUI, ShowPartyPickerMessage, &GameModeGUI::HandleMessage>();
}

// FUNCTION: 0x00718EB0
inline void GameModeGUI::RegisterClass()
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
