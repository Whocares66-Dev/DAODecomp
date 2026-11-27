#include "GameModeGUI.h"
#include "WorldMap.h"
#include "CClientExoApp.h"
#include "GameMode.h"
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

class AIMaster
{
public:
    void DeliverNow(unsigned int hero, unsigned int a, int b, void* ev);
    void Update(unsigned char param_1);
};

class CDataArrays
{
public:
    void SetObject(int index, unsigned int value);
};

class CScriptEvent : public CDataArrays
{
public:
    CScriptEvent();
    int pad0[8];
    int type; // +0x20
    unsigned int target; // +0x24
    int pad1[0x28 / 4];
};

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage,
    &GameModeGUI::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const FindAbilityChainsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_FindAbilityChainsMessage);
}

extern CClientExoApp* g_clientExoApp;

// From src/GameModes/0x007180E0_GameModeGUI_HandleMessage_AreaTransitionMessage.cpp
// FUNCTION: 0x007180E0
bool GameModeGUI::HandleMessage_AreaTransitionMessage(const ::AreaTransitionMessage& messageRef)
{
    char* msg = (char*)&messageRef;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->BeginTravelFromAreaTransition(msg + 4, *(int*)(msg + 0x20));
    }
    return true;
}

// From src/GameModes/0x00718210_GameModeGUI_HandleMessage_GiftItemMessage.cpp
// FUNCTION: 0x00718210
bool GameModeGUI::HandleMessage_GiftItemMessage(const ::GiftItemMessage& messageRef)
{
    void* message = (void*)&messageRef;
    GiftItemMessage* msg = (GiftItemMessage*)message;
    unsigned int hero = g_clientExoApp->GetParty()->GetHero();
    CScriptEvent* ev = new CScriptEvent();
    ev->target = hero;
    ev->SetObject(0, msg->field8);
    ev->type = 0x52;
    g_clientExoApp->aiMaster->DeliverNow(hero, msg->field4, 10, ev);
    g_clientExoApp->aiMaster->Update(0);
    return true;
}

// FUNCTION: 0x007183C0
void GameModeGUI::SetScreen(int screenId)
{
    screen = screenId;
    GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (g_clientExoApp->gameModeController->GetGameMode() == 3 && gui != 0) {
        gui->ShowOnlyFullScreen(screen);
    }
}

// From src/GameModes/0x00718700_GameModeGUI_GetClassInfo.cpp
// FUNCTION: 0x00718700
Messages::ClassInfo* GameModeGUI::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x007189D0_GameModeGUI_RegisterHandler_FindAbilityChainsMessage.cpp
// FUNCTION: 0x007189D0
void GameModeGUI::RegisterHandler_FindAbilityChainsMessage()
{
    Handler* h = new Handler();
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0) {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&FindAbilityChainsMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718A60_GameModeGUI_RegisterHandler_AreaTransitionMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, AreaTransitionMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718A60;
template <> inline Handler_0x00718A60::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const AreaTransitionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_AreaTransitionMessage);
}

// FUNCTION: 0x00718A60
void GameModeGUI::RegisterHandler_AreaTransitionMessage()
{
    Handler_0x00718A60* h = new Handler_0x00718A60();
    if ((AreaTransitionMessage::GetType::s_guard & 1) == 0) {
        AreaTransitionMessage::GetType::s_guard = AreaTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AreaTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&AreaTransitionMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718AF0_GameModeGUI_RegisterHandler_ExitToStartMenuMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ExitToStartMenuMessage,
    &GameModeGUI::HandleMessage>
    Handler_0x00718AF0;
template <> inline Handler_0x00718AF0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const ExitToStartMenuMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeCharGen::HandleMessage_ExitToStartMenuMessage);
}

// FUNCTION: 0x00718AF0
void GameModeGUI::RegisterHandler_ExitToStartMenuMessage()
{
    Handler_0x00718AF0* h = new Handler_0x00718AF0();
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0) {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ExitToStartMenuMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718B80_GameModeGUI_RegisterHandler_PerformAbilityMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, PerformAbilityMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718B80;
template <> inline Handler_0x00718B80::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const PerformAbilityMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_PerformAbilityMessage);
}

// FUNCTION: 0x00718B80
void GameModeGUI::RegisterHandler_PerformAbilityMessage()
{
    Handler_0x00718B80* h = new Handler_0x00718B80();
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PerformAbilityMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718C10_GameModeGUI_RegisterHandler_GiftItemMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, GiftItemMessage, &GameModeGUI::HandleMessage>
    Handler_0x00718C10;
template <> inline Handler_0x00718C10::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const GiftItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_GiftItemMessage);
}

// FUNCTION: 0x00718C10
void GameModeGUI::RegisterHandler_GiftItemMessage()
{
    Handler_0x00718C10* h = new Handler_0x00718C10();
    if ((GiftItemMessage::GetType::s_guard & 1) == 0) {
        GiftItemMessage::GetType::s_guard = GiftItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GiftItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GiftItemMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718CA0_GameModeGUI_RegisterHandler_ShowAllGuiLabelsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowAllGuiLabelsMessage,
    &GameModeGUI::HandleMessage>
    Handler_0x00718CA0;
template <> inline Handler_0x00718CA0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const ShowAllGuiLabelsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage);
}

// FUNCTION: 0x00718CA0
void GameModeGUI::RegisterHandler_ShowAllGuiLabelsMessage()
{
    Handler_0x00718CA0* h = new Handler_0x00718CA0();
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0) {
        ShowAllGuiLabelsMessage::GetType::s_guard = ShowAllGuiLabelsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllGuiLabelsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ShowAllGuiLabelsMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718D30_GameModeGUI_RegisterHandler_ShowPartyPickerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowPartyPickerMessage,
    &GameModeGUI::HandleMessage>
    Handler_0x00718D30;
template <> inline Handler_0x00718D30::MemberFunctionMessageHandler()
{
    typedef bool (GameModeGUI::*Callback)(const ShowPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameMode::HandleMessage_ShowPartyPickerMessage);
}

// FUNCTION: 0x00718D30
void GameModeGUI::RegisterHandler_ShowPartyPickerMessage()
{
    Handler_0x00718D30* h = new Handler_0x00718D30();
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ShowPartyPickerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00718DC0_GameModeGUI_Clone.cpp
// FUNCTION: 0x00718DC0
SmartData::SmartObject* GameModeGUI::Clone()
{
    return new GameModeGUI(*this);
}

// FUNCTION: 0x00718E50
void GameModeGUI::RegisterMessageHandlers()
{
    GameModeGUI* self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_AreaTransitionMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_GiftItemMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_ShowAllGuiLabelsMessage();
    self = (GameModeGUI*)MessageRegistry::Get();
    self->RegisterHandler_ShowPartyPickerMessage();
}
