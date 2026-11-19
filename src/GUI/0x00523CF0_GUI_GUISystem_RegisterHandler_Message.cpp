class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

class GUISystem : public StubBaseA, public StubBaseB {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_Message(int message);
    void RegisterHandler_Message();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};

}

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUISystem::*f)(int)) : fn_(f) {}
    bool (GUI::GUISystem::*fn_)(int);
};
}
}

class MessageRegistry {
public:
    void Register(GUI::ClassNode* guiClass, Messages::MessageClassNode* msgClass, void* handler);
};

namespace GUI {
    ClassNode GUISystem::s_classInfo;
}

// FUNCTION: 0x00523CF0
void GUI::GUISystem::RegisterHandler_Message()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUISystem::HandleMessage_Message);
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, &Messages::Message::s_classInfo, h);
}
