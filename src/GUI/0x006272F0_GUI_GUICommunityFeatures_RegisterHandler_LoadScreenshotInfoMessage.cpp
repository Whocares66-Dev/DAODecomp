#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUICommunityFeatures.h"
#include "LoadScreenshotInfoMessage.h"
#include "MessageRegistry.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, LoadScreenshotInfoMessage,
    &GUI::GUICommunityFeatures::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::LoadScreenshotInfoMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage;
}

// FUNCTION: 0x006272F0
void GUI::GUICommunityFeatures::RegisterHandler_LoadScreenshotInfoMessage()
{
    Handler* h = new Handler;
    if ((LoadScreenshotInfoMessage::GetType::s_guard & 1) == 0) {
        LoadScreenshotInfoMessage::GetType::s_guard |= 1;
        LoadScreenshotInfoMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&LoadScreenshotInfoMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
