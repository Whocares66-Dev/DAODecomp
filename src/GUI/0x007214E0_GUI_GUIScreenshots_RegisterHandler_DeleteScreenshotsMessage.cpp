// Candidate for 0x007214E0 GUI::GUIScreenshots::RegisterHandler_DeleteScreenshotsMessage.

struct ClassNode {
    int unk0;
    void* parent;
};

class DeleteScreenshotsMessage;

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};
}

class MessageRegistry {
public:
    void Register(ClassNode* guiClass, ClassNode* msgClass, void* handler);
};

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIScreenshots : public StubBaseA, public StubBaseB {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_DeleteScreenshotsMessage(const DeleteScreenshotsMessage& m);
    void RegisterHandler_DeleteScreenshotsMessage();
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
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    int unk4;
    bool (GUI::GUIScreenshots::*fn_)(const DeleteScreenshotsMessage&);
    MemberFunctionMessageHandler(bool (GUI::GUIScreenshots::*f)(const DeleteScreenshotsMessage&)) : fn_(f) {}
};
}
}

class DeleteScreenshotsMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

ClassNode GUI::GUIScreenshots::s_classInfo;
ClassNode DeleteScreenshotsMessage::s_classInfo;

// FUNCTION: 0x007214E0
void GUI::GUIScreenshots::RegisterHandler_DeleteScreenshotsMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUIScreenshots::HandleMessage_DeleteScreenshotsMessage);
    DeleteScreenshotsMessage::GetType();
    GUIScreenshots::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUIScreenshots::s_classInfo, &DeleteScreenshotsMessage::s_classInfo, h);
}
