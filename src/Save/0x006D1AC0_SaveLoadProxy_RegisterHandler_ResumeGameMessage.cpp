// Candidate for 0x006D1AC0 SaveLoadProxy::RegisterHandler_ResumeGameMessage.

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
struct GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* msg);
};

template <class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() {
    }
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};
}
}

struct ResumeGameMessage : Messages::GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class SaveLoadProxy {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();
    bool HandleMessage_ResumeGameMessage(const ResumeGameMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_ResumeGameMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006D1AC0
void SaveLoadProxy::RegisterHandler_ResumeGameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, ResumeGameMessage, &SaveLoadProxy::HandleMessage_ResumeGameMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (SaveLoadProxy::*pm)(const ResumeGameMessage&) = &SaveLoadProxy::HandleMessage_ResumeGameMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0) {
        ResumeGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ResumeGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(SaveLoadProxy::StaticClassInfo(), &ResumeGameMessage::s_classInfo, h);
}
