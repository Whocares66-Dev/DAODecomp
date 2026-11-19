// Candidate for 0x0061E3F0 GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage.

void* operator_new(unsigned int size);

struct ClassInfoNode {
    int unk0;
    ClassInfoNode* parent;
    int unk8;
    int unkC;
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

class CancelAccountCreationMessage {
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
    static bool HandleMessage_CancelAccountCreationMessage(void* message);
    void RegisterHandler_CancelAccountCreationMessage();
    static ClassInfoNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

// FUNCTION: 0x0061E3F0
void GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        MemberFuncPtr m;
        m.fn = (void*)HandleMessage_CancelAccountCreationMessage;
        m.adj = 0;
        Messages::Private::MemberFunctionMessageHandler* p = (Messages::Private::MemberFunctionMessageHandler*)mem;
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(m);
        h = p;
    } else {
        h = 0;
    }
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0) {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        CancelAccountCreationMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (ClassInfoNode*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(&s_classInfo, &CancelAccountCreationMessage::s_classInfo, h);
}
