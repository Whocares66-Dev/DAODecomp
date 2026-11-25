#include "MessageRegistry.h"
#include "ViewTOSMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const ViewTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_ViewTOSMessage);
}

// FUNCTION: 0x0061E470
void GUI::GUILogin::RegisterHandler_ViewTOSMessage()
{
    Handler* h = new Handler();
    if ((ViewTOSMessage::GetType::s_guard & 1) == 0) {
        ViewTOSMessage::GetType::s_guard = ViewTOSMessage::GetType::s_guard | 1;
        ViewTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ViewTOSMessage::s_classInfo, (unsigned int)h);
}
