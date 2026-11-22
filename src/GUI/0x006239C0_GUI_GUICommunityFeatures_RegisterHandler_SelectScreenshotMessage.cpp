#include <new>
#include "SelectScreenshotMessage.h"
#include "Messages/Private/MessageHandler.h"
#define GUICommunityFeatures GUICommunityFeaturesCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures

// The registry header also declares the legacy message sender.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

class GUICommunityFeatures : public GUICommunityFeaturesCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_SelectScreenshotMessage(const SelectScreenshotMessage& message);
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    void RegisterHandler_SelectScreenshotMessage();
};
}

typedef bool (GUI::GUICommunityFeatures::*ScreenshotCallback)(const SelectScreenshotMessage&);
namespace Messages {
namespace Private {
template<>
inline MemberFunctionMessageHandler<GUI::GUICommunityFeatures, SelectScreenshotMessage,
    &GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage>::MemberFunctionMessageHandler()
{
    ScreenshotCallback callback = &GUI::GUICommunityFeatures::HandleMessage_SelectScreenshotMessage;
    reinterpret_cast<ScreenshotCallback&>(handlerFn) = callback;
}
}
}

// FUNCTION: 0x006239C0
void GUI::GUICommunityFeatures::RegisterHandler_SelectScreenshotMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICommunityFeatures,
        SelectScreenshotMessage, &GUICommunityFeatures::HandleMessage_SelectScreenshotMessage> Handler;
    Handler* h;
    void* mem = operator_new(sizeof(Handler));
    if (mem) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if ((SelectScreenshotMessage::GetType::s_guard & 1) == 0) {
        SelectScreenshotMessage::GetType::s_guard |= 1;
        SelectScreenshotMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&SelectScreenshotMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
