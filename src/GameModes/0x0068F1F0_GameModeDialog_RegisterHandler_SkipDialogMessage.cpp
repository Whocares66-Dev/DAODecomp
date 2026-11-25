#include "MessageRegistry.h"
#include "SkipDialogMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeDialog.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeDialog, SkipDialogMessage, &GameModeDialog::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeDialog::*Callback)(const SkipDialogMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeDialog::HandleMessage_SkipDialogMessage);
}

// FUNCTION: 0x0068F1F0
void GameModeDialog::RegisterHandler_SkipDialogMessage()
{
    Handler* h = new Handler();
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0) {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SkipDialogMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SkipDialogMessage::s_classInfo, (unsigned int)h);
}
