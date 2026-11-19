#include <new>
void* operator_new(unsigned int size);

struct ClassNode {
    int unk0;
    void* parent;
};

class MessageRegistry {
public:
    void Register(ClassNode* guiClass, ClassNode* msgClass, void* handler);
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

class __multiple_inheritance GUICommunityFeatures : public StubBaseA, public StubBaseB {
public:
    bool HandleMessage_SelectScreenshotMessage(void* message);
    void RegisterHandler_SelectScreenshotMessage();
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
}

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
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

class SelectScreenshotMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

// FUNCTION: 0x006239C0
void GUI::GUICommunityFeatures::RegisterHandler_SelectScreenshotMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GUICommunityFeatures::*mp)(void*) = &GUICommunityFeatures::HandleMessage_SelectScreenshotMessage;
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(mp);
    } else {
        h = 0;
    }
    SelectScreenshotMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUICommunityFeatures::s_classInfo, &SelectScreenshotMessage::s_classInfo, h);
}
