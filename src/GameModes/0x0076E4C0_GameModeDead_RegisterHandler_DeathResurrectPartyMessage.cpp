#include "MessageRegistry.h"
#include "DeathResurrectPartyMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeDead.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeDead, DeathResurrectPartyMessage, &GameModeDead::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeDead::*Callback)(const DeathResurrectPartyMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeDead::HandleMessage_DeathResurrectPartyMessage);
}

// FUNCTION: 0x0076E4C0
void GameModeDead::RegisterHandler_DeathResurrectPartyMessage()
{
    Handler* h = new Handler();
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0) {
        DeathResurrectPartyMessage::GetType::s_guard = DeathResurrectPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        DeathResurrectPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DeathResurrectPartyMessage::s_classInfo, (unsigned int)h);
}
