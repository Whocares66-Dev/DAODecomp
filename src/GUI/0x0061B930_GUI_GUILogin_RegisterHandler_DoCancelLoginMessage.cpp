void* operator_new(unsigned int size);

struct ClassInfoNode {
    void* unk0;
    void* parent;
};

class MessageRegistry {
public:
    void Register(ClassInfoNode* owner, ClassInfoNode* msg, void* handler);
};

namespace Messages {
class Message {
public:
    static ClassInfoNode s_classInfo;
};
}

class DoCancelLoginMessage {
public:
    static ClassInfoNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

namespace GUI {
class StubBaseA {
public:
    int unkA;
};
class StubBaseB {
public:
    int unkB;
};

class __multiple_inheritance GUIScene : public StubBaseA, public StubBaseB {
public:
    static void* GetClassInfo();
};

class GUILogin : public GUIScene {
public:
    int pad0[0x110 / 4];
    static ClassInfoNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
    bool HandleMessage_DoCancelLoginMessage(void* message);
    void RegisterHandler_DoCancelLoginMessage();
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler(bool (GUI::GUILogin::*f)(void*)) : fn(f) {}
    bool (GUI::GUILogin::*fn)(void*);
};
}
}

ClassInfoNode GUI::GUILogin::s_classInfo;
ClassInfoNode DoCancelLoginMessage::s_classInfo;
ClassInfoNode Messages::Message::s_classInfo;

// FUNCTION: 0x0061B930
void GUI::GUILogin::RegisterHandler_DoCancelLoginMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUILogin::HandleMessage_DoCancelLoginMessage);
    DoCancelLoginMessage::GetType();
    GUILogin::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUILogin::s_classInfo, &DoCancelLoginMessage::s_classInfo, h);
}
