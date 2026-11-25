#include "MessageRegistry.h"
#include "GUI/GUIMessage.h"
#include "Messages/Message.h"
#include "GameModeController.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, GUI::GUIMessage, &GameModeController::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeController::*Callback)(const GUI::GUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeController::HandleMessage_GUIMessage);
}

// FUNCTION: 0x006405D0
void GameModeController::RegisterHandler_GUIMessage()
{
    Handler* h = new Handler();
    if ((GUI::GUIMessage::GetType::s_guard & 1) == 0) {
        GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
        GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&GUI::GUIMessage::s_classInfo, (unsigned int)h);
}
