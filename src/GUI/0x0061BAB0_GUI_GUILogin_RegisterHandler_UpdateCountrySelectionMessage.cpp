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

class UpdateCountrySelectionMessage {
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
    bool HandleMessage_UpdateCountrySelectionMessage(void* message);
    void RegisterHandler_UpdateCountrySelectionMessage();
    static ClassInfoNode s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

// FUNCTION: 0x0061BAB0
void GUI::GUILogin::RegisterHandler_UpdateCountrySelectionMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        union {
            bool (GUI::GUILogin::*mp)(void*);
            void* p;
        } u;
        u.mp = &GUI::GUILogin::HandleMessage_UpdateCountrySelectionMessage;
        MemberFuncPtr m;
        m.fn = u.p;
        m.adj = 0;
        Messages::Private::MemberFunctionMessageHandler* p = (Messages::Private::MemberFunctionMessageHandler*)mem;
        p->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(m);
        h = p;
    } else {
        h = 0;
    }
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        UpdateCountrySelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (ClassInfoNode*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(&s_classInfo, &UpdateCountrySelectionMessage::s_classInfo, h);
}
