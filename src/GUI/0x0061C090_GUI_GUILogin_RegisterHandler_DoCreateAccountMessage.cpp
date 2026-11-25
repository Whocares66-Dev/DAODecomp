#include "MessageRegistry.h"
#include "DoCreateAccountMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoCreateAccountMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCreateAccountMessage);
}

// FUNCTION: 0x0061C090
void GUI::GUILogin::RegisterHandler_DoCreateAccountMessage()
{
    Handler* h = new Handler();
    if ((DoCreateAccountMessage::GetType::s_guard & 1) == 0) {
        DoCreateAccountMessage::GetType::s_guard = DoCreateAccountMessage::GetType::s_guard | 1;
        DoCreateAccountMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DoCreateAccountMessage::s_classInfo, (unsigned int)h);
}
