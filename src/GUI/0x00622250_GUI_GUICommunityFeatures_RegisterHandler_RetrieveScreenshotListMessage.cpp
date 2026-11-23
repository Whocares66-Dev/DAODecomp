#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#define GUICommunityFeatures GUICommunityFeaturesCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUICommunityFeatures
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#include "RetrieveScreenshotListMessage.h"  // verified class header (tools/adopt.py)
// Isolate the registry header's legacy sender and vector declarations.
#define Messages RegistryMessageSender
#define vector RegistryVector
#define std RegistryContainers
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef std
#undef vector
#undef Messages
void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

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
    void RegisterHandler_RetrieveScreenshotListMessage();
    bool HandleMessage(const RetrieveScreenshotListMessage& message);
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

Messages::ClassInfo RetrieveScreenshotListMessage::s_classInfo;
unsigned int RetrieveScreenshotListMessage::GetType::s_guard;

// FUNCTION: 0x00622250
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveScreenshotListMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICommunityFeatures,
        RetrieveScreenshotListMessage, &GUICommunityFeatures::HandleMessage> Handler;
    void* p = operator_new(16);
    Handler* h;
    if (p) {
        static_cast<Handler*>(p)->Handler::MemberFunctionMessageHandler();
        bool (GUICommunityFeatures::*callback)(const RetrieveScreenshotListMessage&) = &GUICommunityFeatures::HandleMessage;
        *reinterpret_cast<bool (GUICommunityFeatures::**)(const RetrieveScreenshotListMessage&)>(&static_cast<Handler*>(p)->handlerFn) = callback;
        h = static_cast<Handler*>(p);
    } else {
        h = 0;
    }
    if ((RetrieveScreenshotListMessage::GetType::s_guard & 1) == 0) {
        RetrieveScreenshotListMessage::GetType::s_guard |= 1;
        RetrieveScreenshotListMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUICommunityFeatures::GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&GUICommunityFeatures::s_classInfo),
        reinterpret_cast<unsigned int*>(&RetrieveScreenshotListMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

