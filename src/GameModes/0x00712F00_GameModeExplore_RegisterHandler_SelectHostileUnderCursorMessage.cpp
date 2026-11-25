#include "MessageRegistry.h"
#include "SelectHostileUnderCursorMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectHostileUnderCursorMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectHostileUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage);
}

// FUNCTION: 0x00712F00
void GameModeExplore::RegisterHandler_SelectHostileUnderCursorMessage()
{
    Handler* h = new Handler();
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectHostileUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectHostileUnderCursorMessage::s_classInfo, (unsigned int)h);
}
