#include "MessageRegistry.h"
#include "DoLogoutMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLogoutMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoLogoutMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLogoutMessage);
}

// FUNCTION: 0x0061B8B0
void GUI::GUILogin::RegisterHandler_DoLogoutMessage()
{
    Handler* h = new Handler();
    if ((DoLogoutMessage::GetType::s_guard & 1) == 0) {
        DoLogoutMessage::GetType::s_guard = DoLogoutMessage::GetType::s_guard | 1;
        DoLogoutMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DoLogoutMessage::s_classInfo, (unsigned int)h);
}
