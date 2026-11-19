// Candidate for 0x0061BA30 GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage.

struct ClassInfoNode {
    int unk0;
    void* parent;
};

class MessageRegistry {
public:
    void Register(ClassInfoNode* owner, ClassInfoNode* cls, void* handler);
};

class Message {
public:
    static ClassInfoNode s_classInfo;
};

class BeginAccountCreationFlowMessage {
public:
    static ClassInfoNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class MultiBase {
public:
    virtual void unkB();
};

class GUILogin : public GUIScene, public MultiBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassInfoNode s_classInfo;
    bool HandleMessage_BeginAccountCreationFlowMessage(void* message);
    void RegisterHandler_BeginAccountCreationFlowMessage();
};
}

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler() : fn(F) {}
    bool (C::*fn)(void*);
};
}
}

void* operator_new(unsigned int size);

// FUNCTION: 0x0061BA30
void GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, BeginAccountCreationFlowMessage, &GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(BeginAccountCreationFlowMessage::GetType::s_guard & 1)) {
        BeginAccountCreationFlowMessage::GetType::s_guard |= 1;
        BeginAccountCreationFlowMessage::s_classInfo.parent = &Message::s_classInfo;
    }
    if (!(GUILogin::GetClassInfo::s_guard & 1)) {
        GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &BeginAccountCreationFlowMessage::s_classInfo, h);
}
