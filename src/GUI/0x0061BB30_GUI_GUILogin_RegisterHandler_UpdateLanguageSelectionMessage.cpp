struct ClassInfoNode {
    int unk0;
    ClassInfoNode* parent;
    int unk8;
    int unkC;
};

void* operator_new(unsigned int size);

class MessageRegistry {
public:
    void Register(ClassInfoNode* owner, ClassInfoNode* cls, void* handler);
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

class UpdateLanguageSelectionMessage {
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
    bool HandleMessage_UpdateLanguageSelectionMessage(void* message);
    void RegisterHandler_UpdateLanguageSelectionMessage();
    static ClassInfoNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

// FUNCTION: 0x0061BB30
void GUI::GUILogin::RegisterHandler_UpdateLanguageSelectionMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        union {
            bool (GUI::GUILogin::*mp)(void*);
            void* p;
        } u;
        u.mp = &GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage;
        MemberFuncPtr m;
        m.fn = u.p;
        m.adj = 0;
        Messages::Private::MemberFunctionMessageHandler* p = (Messages::Private::MemberFunctionMessageHandler*)mem;
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(m);
        h = p;
    } else {
        h = 0;
    }
    if ((UpdateLanguageSelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateLanguageSelectionMessage::GetType::s_guard = UpdateLanguageSelectionMessage::GetType::s_guard | 1;
        UpdateLanguageSelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (ClassInfoNode*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(&s_classInfo, &UpdateLanguageSelectionMessage::s_classInfo, h);
}
