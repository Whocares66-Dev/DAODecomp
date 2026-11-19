// Candidate for 0x006CBD70 SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage.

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

struct LoadExternalSaveMessage : Messages::GameMessage {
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
    bool HandleMessage_LoadExternalSaveMessage(const LoadExternalSaveMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_LoadExternalSaveMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006CBD70
void SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage, &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (SaveLoadProxy::*pm)(const LoadExternalSaveMessage&) = &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0) {
        LoadExternalSaveMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadExternalSaveMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(SaveLoadProxy::StaticClassInfo(), &LoadExternalSaveMessage::s_classInfo, h);
}
