#include "MessageRegistry.h"
#include "SelectPartyMemberIndexMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberIndexMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectPartyMemberIndexMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E060
void GameModeExplore::RegisterHandler_SelectPartyMemberIndexMessage()
{
    Handler* h = new Handler();
    if ((SelectPartyMemberIndexMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberIndexMessage::GetType::s_guard = SelectPartyMemberIndexMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectPartyMemberIndexMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectPartyMemberIndexMessage::s_classInfo, (unsigned int)h);
}
