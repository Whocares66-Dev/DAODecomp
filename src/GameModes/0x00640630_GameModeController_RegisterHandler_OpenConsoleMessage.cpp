#include "MessageRegistry.h"
#include "OpenConsoleMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeController.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, OpenConsoleMessage, &GameModeController::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeController::*Callback)(const OpenConsoleMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeController::HandleMessage_OpenConsoleMessage);
}

// FUNCTION: 0x00640630
void GameModeController::RegisterHandler_OpenConsoleMessage()
{
    Handler* h = new Handler();
    if ((OpenConsoleMessage::GetType::s_guard & 1) == 0) {
        OpenConsoleMessage::GetType::s_guard = OpenConsoleMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        OpenConsoleMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&OpenConsoleMessage::s_classInfo, (unsigned int)h);
}
