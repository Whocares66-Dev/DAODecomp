#include "MessageRegistry.h"
#include "SelectPreviousUsableObjectMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousUsableObjectMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousUsableObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage);
}

// FUNCTION: 0x00710AD0
void GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage()
{
    Handler* h = new Handler();
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectPreviousUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectPreviousUsableObjectMessage::s_classInfo, (unsigned int)h);
}
