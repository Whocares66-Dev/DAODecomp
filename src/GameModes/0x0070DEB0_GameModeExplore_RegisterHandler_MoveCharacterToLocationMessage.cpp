#include "MessageRegistry.h"
#include "MoveCharacterToLocationMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, MoveCharacterToLocationMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const MoveCharacterToLocationMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_MoveCharacterToLocationMessage);
}

// FUNCTION: 0x0070DEB0
void GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage()
{
    Handler* h = new Handler();
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        MoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&MoveCharacterToLocationMessage::s_classInfo, (unsigned int)h);
}
