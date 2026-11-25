#include "MessageRegistry.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModePartyPicker.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SelectPartyMemberUnderCursorMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const SelectPartyMemberUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage);
}

// FUNCTION: 0x00768C10
void GameModePartyPicker::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    Handler* h = new Handler();
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard = SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectPartyMemberUnderCursorMessage::s_classInfo, (unsigned int)h);
}
