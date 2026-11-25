#include "MessageRegistry.h"
#include "DisableObjectGlowMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, DisableObjectGlowMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const DisableObjectGlowMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_DisableObjectGlowMessage);
}

// FUNCTION: 0x0070E720
void GameModeExplore::RegisterHandler_DisableObjectGlowMessage()
{
    Handler* h = new Handler();
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0) {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        DisableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DisableObjectGlowMessage::s_classInfo, (unsigned int)h);
}
