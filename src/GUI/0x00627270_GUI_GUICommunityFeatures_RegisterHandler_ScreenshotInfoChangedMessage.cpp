#include "ScreenshotInfoChangedMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#define GUICommunityFeatures GUICommunityFeaturesCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
class GUICommunityFeatures : public StubBaseA, public StubBaseB, public GUICommunityFeaturesCallbacks {
public:
    static struct { int id; void* parent; } s_classInfo;
    struct GetClassInfo { static int s_guard; };
    bool HandleMessage_ScreenshotInfoChangedMessage(const ScreenshotInfoChangedMessage& message);
    void RegisterHandler_ScreenshotInfoChangedMessage();
};
class GUIScene {
public:
    static void* GetClassInfo();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

template<class H, class R, class M>
__forceinline H* ConstructHandler(void* mem, bool (R::*callback)(const M&)) {
    H* h = new (mem) H;
    *reinterpret_cast<bool (R::**)(const M&)>(&h->handlerFn) = callback;
    return h;
}

// FUNCTION: 0x00627270
void GUI::GUICommunityFeatures::RegisterHandler_ScreenshotInfoChangedMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICommunityFeatures,
        ScreenshotInfoChangedMessage, &GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage> Handler;
    Handler* h = 0;
    void* mem = operator_new(0x10);
    if (mem) {
        h = ConstructHandler<Handler>(mem, &GUICommunityFeatures::HandleMessage_ScreenshotInfoChangedMessage);
    } else {
        h = 0;
    }
    if ((ScreenshotInfoChangedMessage::GetType::s_guard & 1) == 0) {
        ScreenshotInfoChangedMessage::GetType::s_guard |= 1;
        ScreenshotInfoChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUICommunityFeatures::GetClassInfo::s_guard & 1) == 0) {
        GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUICommunityFeatures::s_classInfo.parent = GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUICommunityFeatures::s_classInfo),
        reinterpret_cast<unsigned int*>(&ScreenshotInfoChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
