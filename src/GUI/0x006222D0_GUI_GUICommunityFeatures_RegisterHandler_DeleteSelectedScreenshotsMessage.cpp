#pragma pointers_to_members(best_case)
void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    int unk0;
    void* parent;
    char pad8[0x20 - 8];
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(ClassInfo* a, ClassInfo* b, void* handler);
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class ObserverBase {
public:
    void OnNotify(void* message);
};

class __multiple_inheritance GUICommunityFeatures : public GUIScene, public ObserverBase {
public:
    bool HandleMessage_DeleteSelectedScreenshotsMessage(void* message);
    void RegisterHandler_DeleteSelectedScreenshotsMessage();
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICommunityFeatures::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::GUICommunityFeatures::*fn)(void*);
};
}
}

class DeleteSelectedScreenshotsMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

// FUNCTION: 0x006222D0
void GUI::GUICommunityFeatures::RegisterHandler_DeleteSelectedScreenshotsMessage()
{
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage);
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
