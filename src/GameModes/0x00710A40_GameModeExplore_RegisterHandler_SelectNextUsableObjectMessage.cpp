#include "MessageRegistry.h"
#include "SelectNextUsableObjectMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextUsableObjectMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectNextUsableObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextUsableObjectMessage);
}

// FUNCTION: 0x00710A40
void GameModeExplore::RegisterHandler_SelectNextUsableObjectMessage()
{
    Handler* h = new Handler();
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0) {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectNextUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectNextUsableObjectMessage::s_classInfo, (unsigned int)h);
}
