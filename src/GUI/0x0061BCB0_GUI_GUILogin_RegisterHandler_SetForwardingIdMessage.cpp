// Candidate for 0x0061BCB0 GUI::GUILogin::RegisterHandler_SetForwardingIdMessage.

void* operator_new(unsigned int size);

struct ClassInfoNode {
    int unk0;
    ClassInfoNode* parent;
};

class MessageRegistry {
public:
    void Register(ClassInfoNode* cls, ClassInfoNode* msg, void* handler);
};

struct MemberFuncPtr {
    void* fn;
    int adj;
};

namespace Messages {
class Message {
public:
    static ClassInfoNode s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(MemberFuncPtr m) { mfp = m; }
    virtual ~MemberFunctionMessageHandler() {}
    int unk4;
    MemberFuncPtr mfp;
};
}
}

class SetForwardingIdMessage {
public:
    static ClassInfoNode s_classInfo;
    class GetType {
    public:
        static unsigned s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUILogin : public GUIScene {
public:
    int pad0[0x110 / 4];
    static bool HandleMessage_SetForwardingIdMessage(void* message);
    void RegisterHandler_SetForwardingIdMessage();
    static ClassInfoNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

// FUNCTION: 0x0061BCB0
void GUI::GUILogin::RegisterHandler_SetForwardingIdMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        MemberFuncPtr m;
        m.fn = (void*)HandleMessage_SetForwardingIdMessage;
        m.adj = 0;
        Messages::Private::MemberFunctionMessageHandler* p = (Messages::Private::MemberFunctionMessageHandler*)mem;
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(m);
        h = p;
    } else {
        h = 0;
    }
    if ((SetForwardingIdMessage::GetType::s_guard & 1) == 0) {
        SetForwardingIdMessage::GetType::s_guard = SetForwardingIdMessage::GetType::s_guard | 1;
        SetForwardingIdMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (ClassInfoNode*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(&s_classInfo, &SetForwardingIdMessage::s_classInfo, h);
}
