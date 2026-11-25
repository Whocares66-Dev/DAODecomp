#include "MessageRegistry.h"
#include "EnableObjectGlowMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, EnableObjectGlowMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const EnableObjectGlowMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_EnableObjectGlowMessage);
}

// FUNCTION: 0x0070E690
void GameModeExplore::RegisterHandler_EnableObjectGlowMessage()
{
    Handler* h = new Handler();
    if ((EnableObjectGlowMessage::GetType::s_guard & 1) == 0) {
        EnableObjectGlowMessage::GetType::s_guard = EnableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        EnableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&EnableObjectGlowMessage::s_classInfo, (unsigned int)h);
}
