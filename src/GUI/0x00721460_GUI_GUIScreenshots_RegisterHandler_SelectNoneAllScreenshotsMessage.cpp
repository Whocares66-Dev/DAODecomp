#include "GUI/GUIScreenshots.h"
#include "SelectNoneAllScreenshotsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots, SelectNoneAllScreenshotsMessage,
    &GUI::GUIScreenshots::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIScreenshots::*Callback)(const ::SelectNoneAllScreenshotsMessage& message);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage;
}

// FUNCTION: 0x00721460
void GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage()
{
    Handler* h = new Handler;
    if ((SelectNoneAllScreenshotsMessage::GetType::s_guard & 1) == 0) {
        SelectNoneAllScreenshotsMessage::GetType::s_guard |= 1;
        SelectNoneAllScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SelectNoneAllScreenshotsMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
