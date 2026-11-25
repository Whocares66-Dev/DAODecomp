#include "MessageRegistry.h"
#include "AcceptTOSMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, AcceptTOSMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const AcceptTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_AcceptTOSMessage);
}

// FUNCTION: 0x0061BBB0
void GUI::GUILogin::RegisterHandler_AcceptTOSMessage()
{
    Handler* h = new Handler();
    if ((AcceptTOSMessage::GetType::s_guard & 1) == 0) {
        AcceptTOSMessage::GetType::s_guard = AcceptTOSMessage::GetType::s_guard | 1;
        AcceptTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&AcceptTOSMessage::s_classInfo, (unsigned int)h);
}
