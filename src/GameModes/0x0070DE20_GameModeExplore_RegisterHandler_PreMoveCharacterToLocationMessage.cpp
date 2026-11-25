#include "MessageRegistry.h"
#include "PreMoveCharacterToLocationMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PreMoveCharacterToLocationMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const PreMoveCharacterToLocationMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage);
}

// FUNCTION: 0x0070DE20
void GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage()
{
    Handler* h = new Handler();
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        PreMoveCharacterToLocationMessage::GetType::s_guard = PreMoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        PreMoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PreMoveCharacterToLocationMessage::s_classInfo, (unsigned int)h);
}
