// Candidate for 0x0061E470 GUI::GUILogin::RegisterHandler_ViewTOSMessage.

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

class ViewTOSMessage {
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
    bool HandleMessage_ViewTOSMessage(void* message);
    void RegisterHandler_ViewTOSMessage();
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

// FUNCTION: 0x0061E470
void GUI::GUILogin::RegisterHandler_ViewTOSMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage, &GUI::GUILogin::HandleMessage_ViewTOSMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(ViewTOSMessage::GetType::s_guard & 1)) {
        ViewTOSMessage::GetType::s_guard |= 1;
        ViewTOSMessage::s_classInfo.parent = &Message::s_classInfo;
    }
    if (!(GUILogin::GetClassInfo::s_guard & 1)) {
        GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &ViewTOSMessage::s_classInfo, h);
}
