#include "MessageRegistry.h"
#include "DoCancelLoginMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCancelLoginMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoCancelLoginMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_DoCancelLoginMessage);
}

// FUNCTION: 0x0061B930
void GUI::GUILogin::RegisterHandler_DoCancelLoginMessage()
{
    Handler* h = new Handler();
    if ((DoCancelLoginMessage::GetType::s_guard & 1) == 0) {
        DoCancelLoginMessage::GetType::s_guard = DoCancelLoginMessage::GetType::s_guard | 1;
        DoCancelLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DoCancelLoginMessage::s_classInfo, (unsigned int)h);
}
