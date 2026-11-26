#include "GUI/GUIScreenshots.h"
#include "DeleteScreenshotsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, DeleteScreenshotsMessage,
    &GUI::GUIScreenshots::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIScreenshots::*Callback)(const ::DeleteScreenshotsMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIScreenshots::HandleMessage_DeleteScreenshotsMessage;
}

// FUNCTION: 0x007214E0
void GUI::GUIScreenshots::RegisterHandler_DeleteScreenshotsMessage()
{
    Handler* h = new Handler;
    if ((DeleteScreenshotsMessage::GetType::s_guard & 1) == 0) {
        DeleteScreenshotsMessage::GetType::s_guard |= 1;
        DeleteScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&DeleteScreenshotsMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
