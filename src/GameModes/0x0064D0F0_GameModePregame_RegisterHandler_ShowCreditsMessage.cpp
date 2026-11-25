#include "MessageRegistry.h"
#include "ShowCreditsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModePregame.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, ShowCreditsMessage, &GameModePregame::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePregame::*Callback)(const ShowCreditsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePregame::HandleMessage_ShowCreditsMessage);
}

// FUNCTION: 0x0064D0F0
void GameModePregame::RegisterHandler_ShowCreditsMessage()
{
    Handler* h = new Handler();
    if ((ShowCreditsMessage::GetType::s_guard & 1) == 0) {
        ShowCreditsMessage::GetType::s_guard = ShowCreditsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ShowCreditsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ShowCreditsMessage::s_classInfo, (unsigned int)h);
}
