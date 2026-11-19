// Candidate for 0x00721460 GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage.

struct ClassNode {
    int unk0;
    void* parent;
};

class SelectNoneAllScreenshotsMessage;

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
    bool HandleMessage_SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage& m);
    void RegisterHandler_SelectNoneAllScreenshotsMessage();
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
    bool (GUI::GUIScreenshots::*fn_)(const SelectNoneAllScreenshotsMessage&);
    MemberFunctionMessageHandler(bool (GUI::GUIScreenshots::*f)(const SelectNoneAllScreenshotsMessage&)) : fn_(f) {}
};
}
}

class SelectNoneAllScreenshotsMessage {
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
ClassNode SelectNoneAllScreenshotsMessage::s_classInfo;

// FUNCTION: 0x00721460
void GUI::GUIScreenshots::RegisterHandler_SelectNoneAllScreenshotsMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUIScreenshots::HandleMessage_SelectNoneAllScreenshotsMessage);
    SelectNoneAllScreenshotsMessage::GetType();
    GUIScreenshots::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUIScreenshots::s_classInfo, &SelectNoneAllScreenshotsMessage::s_classInfo, h);
}
