#include "MessageRegistry.h"
#include "UnpauseMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeController.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, UnpauseMessage, &GameModeController::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeController::*Callback)(const UnpauseMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeController::HandleMessage_UnpauseMessage);
}

// FUNCTION: 0x00640730
void GameModeController::RegisterHandler_UnpauseMessage()
{
    Handler* h = new Handler();
    if ((UnpauseMessage::GetType::s_guard & 1) == 0) {
        UnpauseMessage::GetType::s_guard = UnpauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        UnpauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&UnpauseMessage::s_classInfo, (unsigned int)h);
}
