#include "MessageRegistry.h"
#include "RefreshCreditEntriesMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModePregame.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage, &GameModePregame::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePregame::*Callback)(const RefreshCreditEntriesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePregame::HandleMessage_RefreshCreditEntriesMessage);
}

// FUNCTION: 0x0064DAA0
void GameModePregame::RegisterHandler_RefreshCreditEntriesMessage()
{
    Handler* h = new Handler();
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0) {
        RefreshCreditEntriesMessage::GetType::s_guard = RefreshCreditEntriesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        RefreshCreditEntriesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&RefreshCreditEntriesMessage::s_classInfo, (unsigned int)h);
}
