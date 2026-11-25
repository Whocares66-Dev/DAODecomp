#include "MessageRegistry.h"
#include "UnselectPartyMemberMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModePartyPicker.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, UnselectPartyMemberMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const UnselectPartyMemberMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage);
}

// FUNCTION: 0x00767B60
void GameModePartyPicker::RegisterHandler_UnselectPartyMemberMessage()
{
    Handler* h = new Handler();
    if ((UnselectPartyMemberMessage::GetType::s_guard & 1) == 0) {
        UnselectPartyMemberMessage::GetType::s_guard = UnselectPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        UnselectPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&UnselectPartyMemberMessage::s_classInfo, (unsigned int)h);
}
