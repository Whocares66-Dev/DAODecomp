#include "MessageRegistry.h"
#include "ActivateLinearTargetModeMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateLinearTargetModeMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const ActivateLinearTargetModeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage);
}

// FUNCTION: 0x0070E570
void GameModeExplore::RegisterHandler_ActivateLinearTargetModeMessage()
{
    Handler* h = new Handler();
    if ((ActivateLinearTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateLinearTargetModeMessage::GetType::s_guard = ActivateLinearTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ActivateLinearTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ActivateLinearTargetModeMessage::s_classInfo, (unsigned int)h);
}
