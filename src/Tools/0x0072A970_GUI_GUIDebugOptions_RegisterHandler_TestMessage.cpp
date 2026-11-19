// Candidate for 0x0061B830 GUI::GUIDebugOptions::RegisterHandler_TestMessage.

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

class TestMessage {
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

class GUIDebugOptions : public GUIScene, public MultiBase {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassInfoNode s_classInfo;
    bool HandleMessage_TestMessage(void* message);
    void RegisterHandler_TestMessage();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x0072A970
void GUI::GUIDebugOptions::RegisterHandler_TestMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIDebugOptions, &GUI::GUIDebugOptions::HandleMessage_TestMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(TestMessage::GetType::s_guard & 1)) {
        TestMessage::GetType::s_guard |= 1;
        TestMessage::s_classInfo.parent = &Message::s_classInfo;
    }
    if (!(GUI::GUIDebugOptions::GetClassInfo::s_guard & 1)) {
        GUI::GUIDebugOptions::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &TestMessage::s_classInfo, h);
}
