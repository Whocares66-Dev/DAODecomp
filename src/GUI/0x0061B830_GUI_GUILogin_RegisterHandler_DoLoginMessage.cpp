// Candidate for 0x0061B830 GUI::GUILogin::RegisterHandler_DoLoginMessage.

struct ClassInfoNode {
    int unk0;
    void* parent;
};

class MessageRegistry {
public:
    void Register(ClassInfoNode* owner, ClassInfoNode* cls, void* handler);
};

namespace Messages {
namespace Private {
template<class C, bool (C::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler() : fn(F) {}
    bool (C::*fn)(void*);
};
}
}

class Message {
public:
    static ClassInfoNode s_classInfo;
};

class DoLoginMessage {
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
    bool HandleMessage_DoLoginMessage(void* message);
    void RegisterHandler_DoLoginMessage();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x0061B830
void GUI::GUILogin::RegisterHandler_DoLoginMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, &GUI::GUILogin::HandleMessage_DoLoginMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(DoLoginMessage::GetType::s_guard & 1)) {
        DoLoginMessage::GetType::s_guard |= 1;
        DoLoginMessage::s_classInfo.parent = &Message::s_classInfo;
    }
    if (!(GUI::GUILogin::GetClassInfo::s_guard & 1)) {
        GUI::GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &DoLoginMessage::s_classInfo, h);
}
