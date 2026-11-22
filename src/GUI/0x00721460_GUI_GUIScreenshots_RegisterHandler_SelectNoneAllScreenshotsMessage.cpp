// Candidate for 0x00721460 GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "SelectNoneAllScreenshotsMessage.h"
// This overload list does not include the receiver's registration or layout.
#define GUIScreenshots GUIScreenshotsHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIScreenshots

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUIScreenshots : public StubBaseA, public StubBaseB {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage& m);
    void RegisterHandler_SelectNoneAllScreenshotsMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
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
void* operator_new(unsigned int size);

// FUNCTION: 0x00721460
void GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage()
{
    void* mem = operator_new(16);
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


