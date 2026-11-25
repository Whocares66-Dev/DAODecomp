#include "MessageRegistry.h"
#include "AreaTransitionMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeGUI.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, AreaTransitionMessage, &GameModeGUI::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeGUI::*Callback)(const AreaTransitionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_AreaTransitionMessage);
}

// FUNCTION: 0x00718A60
void GameModeGUI::RegisterHandler_AreaTransitionMessage()
{
    Handler* h = new Handler();
    if ((AreaTransitionMessage::GetType::s_guard & 1) == 0) {
        AreaTransitionMessage::GetType::s_guard = AreaTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        AreaTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&AreaTransitionMessage::s_classInfo, (unsigned int)h);
}
