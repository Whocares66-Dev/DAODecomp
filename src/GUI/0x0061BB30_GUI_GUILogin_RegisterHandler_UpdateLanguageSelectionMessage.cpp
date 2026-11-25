#include "MessageRegistry.h"
#include "UpdateLanguageSelectionMessage.h"
#include "Messages/Message.h"
#include "GUI/GUILogin.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage, &GUI::GUILogin::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const UpdateLanguageSelectionMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage);
}

// FUNCTION: 0x0061BB30
void GUI::GUILogin::RegisterHandler_UpdateLanguageSelectionMessage()
{
    Handler* h = new Handler();
    if ((UpdateLanguageSelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateLanguageSelectionMessage::GetType::s_guard = UpdateLanguageSelectionMessage::GetType::s_guard | 1;
        UpdateLanguageSelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&UpdateLanguageSelectionMessage::s_classInfo, (unsigned int)h);
}
