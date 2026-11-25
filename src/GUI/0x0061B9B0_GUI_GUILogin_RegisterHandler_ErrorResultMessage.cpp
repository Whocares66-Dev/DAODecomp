#include "MessageRegistry.h"
#include "ErrorResultMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ErrorResultMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const ErrorResultMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ErrorResultMessage);
}

// FUNCTION: 0x0061B9B0
void GUI::GUILogin::RegisterHandler_ErrorResultMessage()
{
    Handler* h = new Handler();
    if ((ErrorResultMessage::GetType::s_guard & 1) == 0) {
        ErrorResultMessage::GetType::s_guard = ErrorResultMessage::GetType::s_guard | 1;
        ErrorResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ErrorResultMessage::s_classInfo, (unsigned int)h);
}
