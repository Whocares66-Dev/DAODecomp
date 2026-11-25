#include "MessageRegistry.h"
#include "CancelAccountCreationMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, CancelAccountCreationMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const CancelAccountCreationMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_CancelAccountCreationMessage);
}

// FUNCTION: 0x0061E3F0
void GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage()
{
    Handler* h = new Handler();
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0) {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        CancelAccountCreationMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CancelAccountCreationMessage::s_classInfo, (unsigned int)h);
}
