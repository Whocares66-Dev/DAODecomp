#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};


class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
};
}

class LoadScreenshotInfoMessage {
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
Messages::MessageClassNode LoadScreenshotInfoMessage::s_classInfo;

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* GetClassInfo();
};

class GUICommunityFeatures : public GUIScene {
public:
    char pad0[0x174];
    static ClassNode s_classInfo;
    bool HandleMessage_LoadScreenshotInfoMessage(void* message);
    void RegisterHandler_LoadScreenshotInfoMessage();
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

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*f)(void*)) : fn_(f) {}
    virtual ~MemberFunctionMessageHandler();
    virtual void Handle(void* message);
    bool (GUI::GUICommunityFeatures::*fn_)(void*);
};
}
}

// FUNCTION: 0x006272F0
void GUI::GUICommunityFeatures::RegisterHandler_LoadScreenshotInfoMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICommunityFeatures::HandleMessage_LoadScreenshotInfoMessage);
    LoadScreenshotInfoMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUICommunityFeatures::s_classInfo, &LoadScreenshotInfoMessage::s_classInfo, h);
}
