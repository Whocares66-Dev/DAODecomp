#include "MessageRegistry.h"
#include "CenterOnMainPartyMemberMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnMainPartyMemberMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const CenterOnMainPartyMemberMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage);
}

// FUNCTION: 0x0070E330
void GameModeExplore::RegisterHandler_CenterOnMainPartyMemberMessage()
{
    Handler* h = new Handler();
    if ((CenterOnMainPartyMemberMessage::GetType::s_guard & 1) == 0) {
        CenterOnMainPartyMemberMessage::GetType::s_guard = CenterOnMainPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        CenterOnMainPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CenterOnMainPartyMemberMessage::s_classInfo, (unsigned int)h);
}
