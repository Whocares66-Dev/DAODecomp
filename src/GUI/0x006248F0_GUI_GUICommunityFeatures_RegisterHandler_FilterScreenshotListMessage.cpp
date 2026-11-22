#include <string.h>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "FilterScreenshotListMessage.h"
// The shared callback list does not describe this receiver's layout.
#define GUICommunityFeatures GUICommunityFeaturesCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures
#include "Messages/Private/MessageHandler.h"
// Keep the registry's legacy container and send facade separate.
#define std RegistryStd
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
struct ClassNode {
    int unk0;
    void* parent;
};
class GUICommunityFeatures : public GUIScene, public Messages::Observer {
public:
    virtual void OnNotify(void* message);
    void RegisterHandler_FilterScreenshotListMessage();
    bool HandleMessage_FilterScreenshotListMessage(const FilterScreenshotListMessage& message);
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
ClassNode GUICommunityFeatures::s_classInfo;
}
Messages::ClassInfo FilterScreenshotListMessage::s_classInfo;
unsigned int FilterScreenshotListMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x006248F0
void GUI::GUICommunityFeatures::RegisterHandler_FilterScreenshotListMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures,
        FilterScreenshotListMessage, &GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage> Handler;
    typedef bool (GUI::GUICommunityFeatures::*HandlerFn)(const FilterScreenshotListMessage&);
    void* p = operator_new(16);
    Handler* h;
    if (p) {
        HandlerFn fn = &GUI::GUICommunityFeatures::HandleMessage_FilterScreenshotListMessage;
        ((Handler*)p)->Handler::MemberFunctionMessageHandler();
        memcpy(&((Handler*)p)->handlerFn, &fn, sizeof(fn));
        h = (Handler*)p;
    } else {
        h = 0;
    }
    if ((FilterScreenshotListMessage::GetType::s_guard & 1) == 0) {
        FilterScreenshotListMessage::GetType::s_guard |= 1;
        FilterScreenshotListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUICommunityFeatures::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUICommunityFeatures::s_classInfo,
        (unsigned int*)&FilterScreenshotListMessage::s_classInfo, (unsigned int)h);
}


