#include "MessageRegistry.h"
#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnTargetUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00712030
void GameModeExplore::RegisterHandler_PerformAbilityOnTargetUnderCursorMessage()
{
    Handler* h = new Handler();
    if ((PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard = PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        PerformAbilityOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PerformAbilityOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}
