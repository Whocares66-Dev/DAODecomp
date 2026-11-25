#include "MessageRegistry.h"
#include "UpdateCountrySelectionMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateCountrySelectionMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const UpdateCountrySelectionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage);
}

// FUNCTION: 0x0061BAB0
void GUI::GUILogin::RegisterHandler_UpdateCountrySelectionMessage()
{
    Handler* h = new Handler();
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        UpdateCountrySelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&UpdateCountrySelectionMessage::s_classInfo, (unsigned int)h);
}
