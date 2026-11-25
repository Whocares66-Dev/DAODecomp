#include "MessageRegistry.h"
#include "SelectResponseMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeDialog.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SelectResponseMessage, &GameModeDialog::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeDialog::*Callback)(const SelectResponseMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeDialog::HandleMessage_SelectResponseMessage);
}

// FUNCTION: 0x0068F0F0
void GameModeDialog::RegisterHandler_SelectResponseMessage()
{
    Handler* h = new Handler();
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0) {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectResponseMessage::s_classInfo, (unsigned int)h);
}
