#include "MessageRegistry.h"
#include "GiftItemMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeGUI.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, GiftItemMessage, &GameModeGUI::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeGUI::*Callback)(const GiftItemMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_GiftItemMessage);
}

// FUNCTION: 0x00718C10
void GameModeGUI::RegisterHandler_GiftItemMessage()
{
    Handler* h = new Handler();
    if ((GiftItemMessage::GetType::s_guard & 1) == 0) {
        GiftItemMessage::GetType::s_guard = GiftItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        GiftItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GiftItemMessage::s_classInfo, (unsigned int)h);
}
