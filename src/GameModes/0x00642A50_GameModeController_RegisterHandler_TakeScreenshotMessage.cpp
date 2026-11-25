#include "MessageRegistry.h"
#include "TakeScreenshotMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeController.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, TakeScreenshotMessage, &GameModeController::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeController::*Callback)(const TakeScreenshotMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeController::HandleMessage_TakeScreenshotMessage);
}

// FUNCTION: 0x00642A50
void GameModeController::RegisterHandler_TakeScreenshotMessage()
{
    Handler* h = new Handler();
    if ((TakeScreenshotMessage::GetType::s_guard & 1) == 0) {
        TakeScreenshotMessage::GetType::s_guard = TakeScreenshotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        TakeScreenshotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&TakeScreenshotMessage::s_classInfo, (unsigned int)h);
}
