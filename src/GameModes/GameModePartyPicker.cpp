#include "GameModePartyPicker.h"
#include "MessageRegistry.h"
#include "ExitPartyPickerMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PanCameraLeftMessage.h"
#include "PanCameraRightMessage.h"
#include "SubmitPartyChangesMessage.h"
#include "UnselectPartyMemberMessage.h"
#include "ClearPartyPickerMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"

class GuiSystem
{
public:
    virtual void unkSlot0();
    virtual void unkSlot1();
    virtual void unkSlot2();
    virtual void unkSlot3();
    virtual void unkSlot4();
    virtual void unkSlot5();
    virtual void unkSlot6();
    virtual void unkSlot7();
    virtual void unkSlot8();
    virtual void unkSlot9();
    virtual void unkSlotA();
    virtual void unkSlotB();
    virtual void unkSlotC();
    virtual void unkSlotD(int code);
};

struct CClientExoApp_data {
    char pad0[0x158];
    GuiSystem* guiSystem;
};

class CClientExoApp
{
public:
    CClientExoApp_data CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ExitPartyPickerMessage,
    &GameModePartyPicker::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const ExitPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_ExitPartyPickerMessage);
}

// From src/GameModes/0x00765960_GameModePartyPicker_HandleMessage_ExitPartyPickerMessage.cpp
// FUNCTION: 0x00765960
bool GameModePartyPicker::HandleMessage_ExitPartyPickerMessage(const ::ExitPartyPickerMessage& messageRef)
{
    void* msg = (void*)&messageRef;
    g_clientExoApp->CClientExoApp_data.guiSystem->unkSlotD(0x22);
    phaseTimer = 0.0f;
    return leaving = true;
}

// From src/GameModes/0x00766570_GameModePartyPicker_RegisterHandler_ExitPartyPickerMessage.cpp
// FUNCTION: 0x00766570
void GameModePartyPicker::RegisterHandler_ExitPartyPickerMessage()
{
    Handler* h = new Handler();
    if ((ExitPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ExitPartyPickerMessage::GetType::s_guard = ExitPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ExitPartyPickerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00766600_GameModePartyPicker_RegisterHandler_PanCameraLeftMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraLeftMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00766600;
template <> inline Handler_0x00766600::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const PanCameraLeftMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_PanCameraLeftMessage);
}

// FUNCTION: 0x00766600
void GameModePartyPicker::RegisterHandler_PanCameraLeftMessage()
{
    Handler_0x00766600* h = new Handler_0x00766600();
    if ((PanCameraLeftMessage::GetType::s_guard & 1) == 0) {
        PanCameraLeftMessage::GetType::s_guard = PanCameraLeftMessage::GetType::s_guard | 1;
        PanCameraLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PanCameraLeftMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00766680_GameModePartyPicker_RegisterHandler_PanCameraRightMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraRightMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00766680;
template <> inline Handler_0x00766680::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const PanCameraRightMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_PanCameraRightMessage);
}

// FUNCTION: 0x00766680
void GameModePartyPicker::RegisterHandler_PanCameraRightMessage()
{
    Handler_0x00766680* h = new Handler_0x00766680();
    if ((PanCameraRightMessage::GetType::s_guard & 1) == 0) {
        PanCameraRightMessage::GetType::s_guard = PanCameraRightMessage::GetType::s_guard | 1;
        PanCameraRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PanCameraRightMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00767AD0_GameModePartyPicker_RegisterHandler_SubmitPartyChangesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SubmitPartyChangesMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00767AD0;
template <> inline Handler_0x00767AD0::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const SubmitPartyChangesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage);
}

// FUNCTION: 0x00767AD0
void GameModePartyPicker::RegisterHandler_SubmitPartyChangesMessage()
{
    Handler_0x00767AD0* h = new Handler_0x00767AD0();
    if ((SubmitPartyChangesMessage::GetType::s_guard & 1) == 0) {
        SubmitPartyChangesMessage::GetType::s_guard = SubmitPartyChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SubmitPartyChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&SubmitPartyChangesMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00767B60_GameModePartyPicker_RegisterHandler_UnselectPartyMemberMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, UnselectPartyMemberMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00767B60;
template <> inline Handler_0x00767B60::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const UnselectPartyMemberMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage);
}

// FUNCTION: 0x00767B60
void GameModePartyPicker::RegisterHandler_UnselectPartyMemberMessage()
{
    Handler_0x00767B60* h = new Handler_0x00767B60();
    if ((UnselectPartyMemberMessage::GetType::s_guard & 1) == 0) {
        UnselectPartyMemberMessage::GetType::s_guard = UnselectPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnselectPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&UnselectPartyMemberMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00767BF0_GameModePartyPicker_RegisterHandler_ClearPartyPickerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ClearPartyPickerMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00767BF0;
template <> inline Handler_0x00767BF0::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const ClearPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_ClearPartyPickerMessage);
}

// FUNCTION: 0x00767BF0
void GameModePartyPicker::RegisterHandler_ClearPartyPickerMessage()
{
    Handler_0x00767BF0* h = new Handler_0x00767BF0();
    if ((ClearPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ClearPartyPickerMessage::GetType::s_guard = ClearPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ClearPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ClearPartyPickerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00768C10_GameModePartyPicker_RegisterHandler_SelectPartyMemberUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SelectPartyMemberUnderCursorMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00768C10;
template <> inline Handler_0x00768C10::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const SelectPartyMemberUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage);
}

// FUNCTION: 0x00768C10
void GameModePartyPicker::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    Handler_0x00768C10* h = new Handler_0x00768C10();
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard
            = SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPartyMemberUnderCursorMessage::s_classInfo,
            (unsigned int)h);
}

// FUNCTION: 0x00769750
void GameModePartyPicker::RegisterMessageHandlers()
{
    GameModePartyPicker* self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_SubmitPartyChangesMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_ExitPartyPickerMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_PanCameraLeftMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_PanCameraRightMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_UnselectPartyMemberMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_ClearPartyPickerMessage();
}

// FUNCTION: 0x0076AAB0
bool GameModePartyPicker::IsFinished()
{
    return finished;
}

// From src/GameModes/0x0076AAF0_GameModePartyPicker_GetClassInfo.cpp
// FUNCTION: 0x0076AAF0
Messages::ClassInfo* GameModePartyPicker::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076C6B0
SmartData::SmartObject* GameModePartyPicker::Clone()
{
    return (SmartData::SmartObject*)(new GameModePartyPicker(*this));
}
