#include "MessageRegistry.h"
#include "UserTogglePauseMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeController.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, UserTogglePauseMessage, &GameModeController::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeController::*Callback)(const UserTogglePauseMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeController::HandleMessage_UserTogglePauseMessage);
}

// FUNCTION: 0x006407B0
void GameModeController::RegisterHandler_UserTogglePauseMessage()
{
    Handler* h = new Handler();
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0) {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        UserTogglePauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&UserTogglePauseMessage::s_classInfo, (unsigned int)h);
}
