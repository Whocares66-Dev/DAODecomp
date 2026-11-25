#include "MessageRegistry.h"
#include "FindAbilityChainsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeGUI.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage, &GameModeGUI::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeGUI::*Callback)(const FindAbilityChainsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_FindAbilityChainsMessage);
}

// FUNCTION: 0x007189D0
void GameModeGUI::RegisterHandler_FindAbilityChainsMessage()
{
    Handler* h = new Handler();
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0) {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&FindAbilityChainsMessage::s_classInfo, (unsigned int)h);
}
