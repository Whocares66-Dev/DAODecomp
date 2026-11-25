#include "MessageRegistry.h"
#include "SelectPreviousHostileTargetMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousHostileTargetMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousHostileTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage);
}

// FUNCTION: 0x007109B0
void GameModeExplore::RegisterHandler_SelectPreviousHostileTargetMessage()
{
    Handler* h = new Handler();
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectPreviousHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectPreviousHostileTargetMessage::s_classInfo, (unsigned int)h);
}
