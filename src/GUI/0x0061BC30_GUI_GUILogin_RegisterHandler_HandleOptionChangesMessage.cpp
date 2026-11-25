#include "MessageRegistry.h"
#include "HandleOptionChangesMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const HandleOptionChangesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_HandleOptionChangesMessage);
}

// FUNCTION: 0x0061BC30
void GUI::GUILogin::RegisterHandler_HandleOptionChangesMessage()
{
    Handler* h = new Handler();
    if ((HandleOptionChangesMessage::GetType::s_guard & 1) == 0) {
        HandleOptionChangesMessage::GetType::s_guard = HandleOptionChangesMessage::GetType::s_guard | 1;
        HandleOptionChangesMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HandleOptionChangesMessage::s_classInfo, (unsigned int)h);
}
