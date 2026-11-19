// Candidate for 0x0061B8B0 GUI::GUILogin::RegisterHandler_DoLogoutMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
}

class DoLogoutMessage {
public:
    static ClassInfo s_classInfo;
    __forceinline static ClassInfo* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

// multiple inheritance (as in the game): pointers to members are 8 bytes
class GUILogin : public StubBaseA, public StubBaseB {
public:
    int pad0[0x110 / 4];
    static ClassInfo s_classInfo;
    bool HandleMessage_DoLogoutMessage(void* message);
    void RegisterHandler_DoLogoutMessage();
    __forceinline static ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = (ClassInfo*)GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    int pad4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    bool (GUI::GUILogin::*fn)(void*);
    MemberFunctionMessageHandler(bool (GUI::GUILogin::*f)(void*)) : fn(f) {}
};
}
}

void* operator_new(unsigned int size);

class MessageRegistry {
public:
    void Register(ClassInfo* guiClass, ClassInfo* msgClass, Messages::Private::MemberFunctionMessageHandler* handler);
};

// FUNCTION: 0x0061B8B0
void GUI::GUILogin::RegisterHandler_DoLogoutMessage() {
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        ((Messages::Private::MemberFunctionMessageHandler*)mem)->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&GUI::GUILogin::HandleMessage_DoLogoutMessage);
        h = (Messages::Private::MemberFunctionMessageHandler*)mem;
    } else {
        h = 0;
    }
    DoLogoutMessage::GetType();
    GUI::GUILogin::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::GUILogin::s_classInfo, &DoLogoutMessage::s_classInfo, h);
}
