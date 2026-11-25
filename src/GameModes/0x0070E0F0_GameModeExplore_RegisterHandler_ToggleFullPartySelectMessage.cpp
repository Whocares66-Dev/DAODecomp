#include "MessageRegistry.h"
#include "ToggleFullPartySelectMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleFullPartySelectMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const ToggleFullPartySelectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E0F0
void GameModeExplore::RegisterHandler_ToggleFullPartySelectMessage()
{
    Handler* h = new Handler();
    if ((ToggleFullPartySelectMessage::GetType::s_guard & 1) == 0) {
        ToggleFullPartySelectMessage::GetType::s_guard = ToggleFullPartySelectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ToggleFullPartySelectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ToggleFullPartySelectMessage::s_classInfo, (unsigned int)h);
}
