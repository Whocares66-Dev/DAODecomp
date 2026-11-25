// Candidate for 0x00721460 GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage.
#include "GUI/GUIScene.h"
#include "GUI/GUIScreenshots.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "SelectNoneAllScreenshotsMessage.h"
// This overload list does not include the receiver's registration or layout.
#define GUIScreenshots GUIScreenshotsHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIScreenshots

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots,
    SelectNoneAllScreenshotsMessage, &GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage> ScreenshotHandler;
template<> inline ScreenshotHandler::MemberFunctionMessageHandler()
{
    *(bool (GUI::GUIScreenshots::**)(const SelectNoneAllScreenshotsMessage&))&handlerFn = &GUI::GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage;
}
Messages::ClassInfo GUI::GUIScreenshots::s_classInfo;
Messages::ClassInfo SelectNoneAllScreenshotsMessage::s_classInfo;

// FUNCTION: 0x00721460
void GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage()
{
    void* mem = ::operator new(16);
    ScreenshotHandler* h;
    if (mem) {
        h = (ScreenshotHandler*)mem;
        h->ScreenshotHandler::MemberFunctionMessageHandler();
        h = (ScreenshotHandler*)mem;
    } else {
        h = 0;
    }
    if ((SelectNoneAllScreenshotsMessage::GetType::s_guard & 1) == 0) {
        SelectNoneAllScreenshotsMessage::GetType::s_guard |= 1;
        SelectNoneAllScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUIScreenshots::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUIScreenshots::s_classInfo,
        (unsigned int*)&SelectNoneAllScreenshotsMessage::s_classInfo, (unsigned int)h);
}


