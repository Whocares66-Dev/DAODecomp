#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};

}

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
    bool HandleMessage_RetrieveScreenshotListMessage(void* message);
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

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*f)(void*)) : fn_(f) {}
    bool (GUI::GUICommunityFeatures::*fn_)(void*);
};
}
}

class RetrieveScreenshotListMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode RetrieveScreenshotListMessage::s_classInfo;

// FUNCTION: 0x00622250
void GUI::GUICommunityFeatures::RegisterHandler_RetrieveScreenshotListMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICommunityFeatures::HandleMessage_RetrieveScreenshotListMessage);
    RetrieveScreenshotListMessage::GetType();
    GUICommunityFeatures::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUICommunityFeatures::s_classInfo, &RetrieveScreenshotListMessage::s_classInfo, h);
}
