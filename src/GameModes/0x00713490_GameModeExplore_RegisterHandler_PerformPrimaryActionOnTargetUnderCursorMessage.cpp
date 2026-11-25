#include "MessageRegistry.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformPrimaryActionOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const PerformPrimaryActionOnTargetUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00713490
void GameModeExplore::RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage()
{
    Handler* h = new Handler();
    if ((PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard = PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}
