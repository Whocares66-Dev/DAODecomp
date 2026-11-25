#include "MessageRegistry.h"
#include "ClearPartyPickerMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModePartyPicker.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ClearPartyPickerMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const ClearPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_ClearPartyPickerMessage);
}

// FUNCTION: 0x00767BF0
void GameModePartyPicker::RegisterHandler_ClearPartyPickerMessage()
{
    Handler* h = new Handler();
    if ((ClearPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ClearPartyPickerMessage::GetType::s_guard = ClearPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ClearPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ClearPartyPickerMessage::s_classInfo, (unsigned int)h);
}
