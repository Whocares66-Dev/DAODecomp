#include "MessageRegistry.h"
#include "SetForwardingIdMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const SetForwardingIdMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_SetForwardingIdMessage);
}

// FUNCTION: 0x0061BCB0
void GUI::GUILogin::RegisterHandler_SetForwardingIdMessage()
{
    Handler* h = new Handler();
    if ((SetForwardingIdMessage::GetType::s_guard & 1) == 0) {
        SetForwardingIdMessage::GetType::s_guard = SetForwardingIdMessage::GetType::s_guard | 1;
        SetForwardingIdMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SetForwardingIdMessage::s_classInfo, (unsigned int)h);
}
