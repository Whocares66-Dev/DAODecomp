#include "MessageRegistry.h"
#include "BeginAccountCreationFlowMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const BeginAccountCreationFlowMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage);
}

// FUNCTION: 0x0061BA30
void GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage()
{
    Handler* h = new Handler();
    if ((BeginAccountCreationFlowMessage::GetType::s_guard & 1) == 0) {
        BeginAccountCreationFlowMessage::GetType::s_guard = BeginAccountCreationFlowMessage::GetType::s_guard | 1;
        BeginAccountCreationFlowMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&BeginAccountCreationFlowMessage::s_classInfo, (unsigned int)h);
}
