#include "MessageRegistry.h"
#include "SelectPreviousCreatureTargetMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCreatureTargetMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousCreatureTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage);
}

// FUNCTION: 0x0070F150
void GameModeExplore::RegisterHandler_SelectPreviousCreatureTargetMessage()
{
    Handler* h = new Handler();
    if ((SelectPreviousCreatureTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCreatureTargetMessage::GetType::s_guard = SelectPreviousCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectPreviousCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectPreviousCreatureTargetMessage::s_classInfo, (unsigned int)h);
}
