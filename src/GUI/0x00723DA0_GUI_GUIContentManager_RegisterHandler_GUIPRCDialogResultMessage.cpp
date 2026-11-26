#include "GUI/GUIContentManager.h"
#include "GUIPRCDialogResultMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GUIPRCDialogResultMessage,
    &GUI::GUIContentManager::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*Callback)(const ::GUIPRCDialogResultMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage;
}

// FUNCTION: 0x00723DA0
void GUI::GUIContentManager::RegisterHandler_GUIPRCDialogResultMessage()
{
    Handler* h = new Handler;
    if ((GUIPRCDialogResultMessage::GetType::s_guard & 1) == 0) {
        GUIPRCDialogResultMessage::GetType::s_guard |= 1;
        GUIPRCDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&GUIPRCDialogResultMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
