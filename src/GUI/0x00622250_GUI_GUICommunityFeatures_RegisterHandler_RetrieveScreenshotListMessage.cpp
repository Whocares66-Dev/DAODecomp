#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/GUICommunityFeatures.h"
#include "RetrieveScreenshotListMessage.h"
#include "MessageRegistry.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures, RetrieveScreenshotListMessage,
    &GUI::GUICommunityFeatures::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICommunityFeatures::*Callback)(const ::RetrieveScreenshotListMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICommunityFeatures::HandleMessage_RetrieveScreenshotListMessage;
}

// FUNCTION: 0x00622250
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveScreenshotListMessage()
{
    Handler* h = new Handler;
    if ((RetrieveScreenshotListMessage::GetType::s_guard & 1) == 0) {
        RetrieveScreenshotListMessage::GetType::s_guard |= 1;
        RetrieveScreenshotListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&RetrieveScreenshotListMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
