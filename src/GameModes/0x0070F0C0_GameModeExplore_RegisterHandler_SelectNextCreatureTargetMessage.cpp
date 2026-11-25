#include "MessageRegistry.h"
#include "SelectNextCreatureTargetMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCreatureTargetMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectNextCreatureTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage);
}

// FUNCTION: 0x0070F0C0
void GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage()
{
    Handler* h = new Handler();
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0) {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectNextCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectNextCreatureTargetMessage::s_classInfo, (unsigned int)h);
}
