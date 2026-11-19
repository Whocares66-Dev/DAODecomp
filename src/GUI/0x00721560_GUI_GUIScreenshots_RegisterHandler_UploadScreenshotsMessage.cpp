class UploadScreenshotsMessage;

namespace GUI {
class __multiple_inheritance GUIScreenshots;
}

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};

class Message {
public:
    static MessageClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    bool (GUI::GUIScreenshots::*fn)(const UploadScreenshotsMessage&);
    __forceinline MemberFunctionMessageHandler(bool (GUI::GUIScreenshots::*f)(const UploadScreenshotsMessage&)) : fn(f) {}
    virtual void Handle(void* message);
};
}
}

namespace Messages {
class Observer {
};
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};
class GUIScene;
}

class MessageRegistry {
public:
    void Register(void* cls, void* msgType, void* handler);
};

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

class UploadScreenshotsMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class __multiple_inheritance GUIScreenshots : public GUIScene, public Messages::Observer {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_UploadScreenshotsMessage(const UploadScreenshotsMessage& m);
    void RegisterHandler_UploadScreenshotsMessage();
};
}

// FUNCTION: 0x00721560
void GUI::GUIScreenshots::RegisterHandler_UploadScreenshotsMessage()
{
    void* mem = operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (mem != 0) {
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUIScreenshots::HandleMessage_UploadScreenshotsMessage);
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
    } else {
        h = 0;
    }
    if (!(UploadScreenshotsMessage::GetType::s_guard & 1)) {
        UploadScreenshotsMessage::GetType::s_guard |= 1;
        UploadScreenshotsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUIScreenshots::GetClassInfo::s_guard & 1)) {
        GUIScreenshots::GetClassInfo::s_guard |= 1;
        GUIScreenshots::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GUIScreenshots::s_classInfo, &UploadScreenshotsMessage::s_classInfo, h);
}
