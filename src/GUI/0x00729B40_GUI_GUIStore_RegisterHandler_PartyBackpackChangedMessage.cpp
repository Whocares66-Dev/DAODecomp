// Candidate for 0x00729B40 GUI::GUIStore::RegisterHandler_PartyBackpackChangedMessage.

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

class GUIScene {
public:
    static void* GetClassInfo();
};

class StubObserver { public: virtual void OnNotify(void* m); };

class __multiple_inheritance GUIStore : public GUIScene, public StubObserver {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_PartyBackpackChangedMessage(void* message);
    void RegisterHandler_PartyBackpackChangedMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};

class PartyBackpackChangedMessage {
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
    MemberFunctionMessageHandler(bool (GUI::GUIStore::*f)(void*)) : fn_(f) {}
    int unk4;
    bool (GUI::GUIStore::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* guiClass, Messages::MessageClassNode* msgClass, void* handler);
};

namespace GUI {
    ClassNode GUIStore::s_classInfo;
    ClassNode PartyBackpackChangedMessage::s_classInfo;
}

// FUNCTION: 0x00729B40
void GUI::GUIStore::RegisterHandler_PartyBackpackChangedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUIStore::HandleMessage_PartyBackpackChangedMessage);
    PartyBackpackChangedMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, (Messages::MessageClassNode*)&PartyBackpackChangedMessage::s_classInfo, h);
}
