#include "MessageRegistry.h"
#include "ToggleRunWalkMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleRunWalkMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const ToggleRunWalkMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DF40
void GameModeExplore::RegisterHandler_ToggleRunWalkMessage()
{
    Handler* h = new Handler();
    if ((ToggleRunWalkMessage::GetType::s_guard & 1) == 0) {
        ToggleRunWalkMessage::GetType::s_guard = ToggleRunWalkMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ToggleRunWalkMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ToggleRunWalkMessage::s_classInfo, (unsigned int)h);
}
