// Candidate for 0x007214E0 GUI::GUIScreenshots::RegisterHandler_DeleteScreenshotsMessage.

#include "Messages/Private/MessageHandler.h"
#include "DeleteScreenshotsMessage.h"

// Keep the registry's global facade distinct from the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};
}

// Supply the registration declarations at the receiver's first overload.
#pragma push_macro("HandleMessage")
#define HandleMessage(args) HandleMessage(args); \
    bool HandleMessage_DeleteScreenshotsMessage(args); \
    static Messages::ClassInfo s_classInfo; \
    struct GetClassInfo { static unsigned int s_guard; }; \
    void RegisterHandler_DeleteScreenshotsMessage(); \
    __pragma(pop_macro("HandleMessage"))
#pragma push_macro("HandleMessage")
#undef HandleMessage
#define GUIScreenshots GUIScreenshots; __pragma(pop_macro("HandleMessage")) class GUIScreenshots
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIScreenshots

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIScreenshots,
    DeleteScreenshotsMessage, &GUI::GUIScreenshots::HandleMessage> Handler;
typedef bool (GUI::GUIScreenshots::*ScreenshotMethod)(const DeleteScreenshotsMessage&);

template<>
inline Handler::MemberFunctionMessageHandler()
{
    ScreenshotMethod method = &GUI::GUIScreenshots::HandleMessage_DeleteScreenshotsMessage;
    *reinterpret_cast<ScreenshotMethod*>(&handlerFn) = method;
}

Messages::ClassInfo GUI::GUIScreenshots::s_classInfo;
Messages::ClassInfo DeleteScreenshotsMessage::s_classInfo;

// FUNCTION: 0x007214E0
void GUI::GUIScreenshots::RegisterHandler_DeleteScreenshotsMessage()
{
    Handler* h = new Handler;
    if ((DeleteScreenshotsMessage::GetType::s_guard & 1) == 0) {
        DeleteScreenshotsMessage::GetType::s_guard |= 1;
        DeleteScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo,
        (unsigned int*)&DeleteScreenshotsMessage::s_classInfo, (unsigned int)h);
}
