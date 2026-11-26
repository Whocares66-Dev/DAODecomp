#include "GameModePartyPicker.h"
#include "MessageRegistry.h"
#include "ExitPartyPickerMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class GuiSystem {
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

class CClientExoApp {
public:
    CClientExoApp_data CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ExitPartyPickerMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const ExitPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_ExitPartyPickerMessage);
}

// From src/GameModes/0x0076AAF0_GameModePartyPicker_GetClassInfo.cpp
// FUNCTION: 0x0076AAF0
Messages::ClassInfo* GameModePartyPicker::GetClassInfo()
{
    return StaticClassInfo();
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
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ExitPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ExitPartyPickerMessage::s_classInfo, (unsigned int)h);
}
