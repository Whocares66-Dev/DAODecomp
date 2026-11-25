#include "MessageRegistry.h"
#include "CancelTOSMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelTOSMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const CancelTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelTOSMessage);
}

// FUNCTION: 0x0061E4F0
void GUI::GUILogin::RegisterHandler_CancelTOSMessage()
{
    Handler* h = new Handler();
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0) {
        CancelTOSMessage::GetType::s_guard = CancelTOSMessage::GetType::s_guard | 1;
        CancelTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CancelTOSMessage::s_classInfo, (unsigned int)h);
}
