#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUICommunityFeatures.h"
#include "FilterScreenshotListMessage.h"
#include "MessageRegistry.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, FilterScreenshotListMessage,
    &GUI::GUICommunityFeatures::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::FilterScreenshotListMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage;
}

// FUNCTION: 0x006248F0
void GUI::GUICommunityFeatures::RegisterHandler_FilterScreenshotListMessage()
{
    Handler* h = new Handler;
    if ((FilterScreenshotListMessage::GetType::s_guard & 1) == 0) {
        FilterScreenshotListMessage::GetType::s_guard |= 1;
        FilterScreenshotListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&FilterScreenshotListMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
