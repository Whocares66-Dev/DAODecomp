#include "MessageRegistry.h"
#include "ActivateAnalogTargetModeMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateAnalogTargetModeMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const ActivateAnalogTargetModeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage);
}

// FUNCTION: 0x0070E600
void GameModeExplore::RegisterHandler_ActivateAnalogTargetModeMessage()
{
    Handler* h = new Handler();
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ActivateAnalogTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ActivateAnalogTargetModeMessage::s_classInfo, (unsigned int)h);
}
