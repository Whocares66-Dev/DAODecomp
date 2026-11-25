#include "MessageRegistry.h"
#include "DoLoginMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoLoginMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoLoginMessage);
}

// FUNCTION: 0x0061B830
void GUI::GUILogin::RegisterHandler_DoLoginMessage()
{
    Handler* h = new Handler();
    if ((DoLoginMessage::GetType::s_guard & 1) == 0) {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        DoLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DoLoginMessage::s_classInfo, (unsigned int)h);
}
