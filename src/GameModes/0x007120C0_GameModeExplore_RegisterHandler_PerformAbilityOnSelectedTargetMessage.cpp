#include "MessageRegistry.h"
#include "PerformAbilityOnSelectedTargetMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnSelectedTargetMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnSelectedTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage);
}

// FUNCTION: 0x007120C0
void GameModeExplore::RegisterHandler_PerformAbilityOnSelectedTargetMessage()
{
    Handler* h = new Handler();
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard = PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        PerformAbilityOnSelectedTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PerformAbilityOnSelectedTargetMessage::s_classInfo, (unsigned int)h);
}
