#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUICommunityFeatures.h"
#include "SelectScreenshotMessage.h"
#include "MessageRegistry.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, SelectScreenshotMessage,
    &GUI::GUICommunityFeatures::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::SelectScreenshotMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage;
}

// FUNCTION: 0x006239C0
void GUI::GUICommunityFeatures::RegisterHandler_SelectScreenshotMessage()
{
    Handler* h = new Handler;
    if ((SelectScreenshotMessage::GetType::s_guard & 1) == 0) {
        SelectScreenshotMessage::GetType::s_guard |= 1;
        SelectScreenshotMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SelectScreenshotMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
