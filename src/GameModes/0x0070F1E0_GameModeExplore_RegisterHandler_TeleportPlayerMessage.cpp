#include "MessageRegistry.h"
#include "TeleportPlayerMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, TeleportPlayerMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const TeleportPlayerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_TeleportPlayerMessage);
}

// FUNCTION: 0x0070F1E0
void GameModeExplore::RegisterHandler_TeleportPlayerMessage()
{
    Handler* h = new Handler();
    if ((TeleportPlayerMessage::GetType::s_guard & 1) == 0) {
        TeleportPlayerMessage::GetType::s_guard = TeleportPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        TeleportPlayerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&TeleportPlayerMessage::s_classInfo, (unsigned int)h);
}
