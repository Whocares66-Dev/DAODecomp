#include "MessageRegistry.h"
#include "ShowAllFloatiesMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowAllFloatiesMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const ShowAllFloatiesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ShowAllFloatiesMessage);
}

// FUNCTION: 0x0070DBE0
void GameModeExplore::RegisterHandler_ShowAllFloatiesMessage()
{
    Handler* h = new Handler();
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ShowAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ShowAllFloatiesMessage::s_classInfo, (unsigned int)h);
}
