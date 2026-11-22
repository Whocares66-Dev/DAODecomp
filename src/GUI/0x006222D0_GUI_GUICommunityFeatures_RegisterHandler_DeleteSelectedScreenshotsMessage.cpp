#include "Messages/Private/MessageHandler.h"
#define GUICommunityFeatures GUICommunityFeaturesCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICommunityFeatures
#include "DeleteSelectedScreenshotsMessage.h"
void* operator_new(unsigned int size);

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* a, ClassInfo* b, void* handler);
};
}

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};
}

namespace GUI {
class GUICommunityFeatures : public GUIScene, public GUICommunityFeaturesCallbacks {
public:
    bool HandleMessage_DeleteSelectedScreenshotsMessage(const DeleteSelectedScreenshotsMessage& message);
    void RegisterHandler_DeleteSelectedScreenshotsMessage();
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x006222D0
void GUI::GUICommunityFeatures::RegisterHandler_DeleteSelectedScreenshotsMessage()
{
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICommunityFeatures,
        DeleteSelectedScreenshotsMessage, &GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage> Handler;
    Handler* storage = static_cast<Handler*>(operator_new(sizeof(Handler)));
    Handler* h;
    if (storage) {
        storage->Handler::MemberFunctionMessageHandler();
        typedef bool (GUI::GUICommunityFeatures::*Callback)(const DeleteSelectedScreenshotsMessage&);
        Callback callback = &GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage;
        *reinterpret_cast<Callback*>(&storage->handlerFn) = callback;
        h = storage;
    } else {
        h = 0;
    }
    if (!(DeleteSelectedScreenshotsMessage::GetType::s_guard & 1)) {
        DeleteSelectedScreenshotsMessage::GetType::s_guard |= 1;
        DeleteSelectedScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUICommunityFeatures::GetClassInfo::s_guard & 1)) {
        GUI::GUICommunityFeatures::GetClassInfo::s_guard |= 1;
        GUI::GUICommunityFeatures::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    reg->Register(&GUI::GUICommunityFeatures::s_classInfo, &DeleteSelectedScreenshotsMessage::s_classInfo, h);
}
