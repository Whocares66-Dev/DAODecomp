class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

struct ClassNode {
    int unk0;
    void* parent;
};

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
}
}

namespace GUI {

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

class GUISystem : public StubBaseA, public StubBaseB {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_SetCursorMessage(int message);
    void RegisterHandler_SetCursorMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};

class SetCursorMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUISystem::*f)(int)) : fn_(f) {}
    bool (GUI::GUISystem::*fn_)(int);
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* guiClass, Messages::MessageClassNode* msgClass, void* handler);
};

namespace GUI {
    ClassNode GUISystem::s_classInfo;
    ClassNode SetCursorMessage::s_classInfo;
}

// FUNCTION: 0x00523D50
void GUI::GUISystem::RegisterHandler_SetCursorMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUISystem::HandleMessage_SetCursorMessage);
    SetCursorMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, (Messages::MessageClassNode*)&SetCursorMessage::s_classInfo, h);
}
