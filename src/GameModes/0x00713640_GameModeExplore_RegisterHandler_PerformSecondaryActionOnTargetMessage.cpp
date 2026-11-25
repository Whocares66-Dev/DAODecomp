#include "MessageRegistry.h"
#include "PerformSecondaryActionOnTargetMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformSecondaryActionOnTargetMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const PerformSecondaryActionOnTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage);
}

// FUNCTION: 0x00713640
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage()
{
    Handler* h = new Handler();
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard = PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        PerformSecondaryActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PerformSecondaryActionOnTargetMessage::s_classInfo, (unsigned int)h);
}
