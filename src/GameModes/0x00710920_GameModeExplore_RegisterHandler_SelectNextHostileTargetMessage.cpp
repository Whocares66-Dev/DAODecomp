#include "MessageRegistry.h"
#include "SelectNextHostileTargetMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextHostileTargetMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectNextHostileTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextHostileTargetMessage);
}

// FUNCTION: 0x00710920
void GameModeExplore::RegisterHandler_SelectNextHostileTargetMessage()
{
    Handler* h = new Handler();
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectNextHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectNextHostileTargetMessage::s_classInfo, (unsigned int)h);
}
