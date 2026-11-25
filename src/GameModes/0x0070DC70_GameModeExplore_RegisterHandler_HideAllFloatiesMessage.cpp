#include "MessageRegistry.h"
#include "HideAllFloatiesMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, HideAllFloatiesMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const HideAllFloatiesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_HideAllFloatiesMessage);
}

// FUNCTION: 0x0070DC70
void GameModeExplore::RegisterHandler_HideAllFloatiesMessage()
{
    Handler* h = new Handler();
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        HideAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HideAllFloatiesMessage::s_classInfo, (unsigned int)h);
}
