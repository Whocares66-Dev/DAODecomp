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

struct RefreshHeroesForImportMessage : Messages::GameMessage {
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
    bool HandleMessage_RefreshHeroesForImportMessage(const RefreshHeroesForImportMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_RefreshHeroesForImportMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006D14B0
void SaveLoadProxy::RegisterHandler_RefreshHeroesForImportMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage, &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (SaveLoadProxy::*pm)(const RefreshHeroesForImportMessage&) = &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0) {
        RefreshHeroesForImportMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesForImportMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(SaveLoadProxy::StaticClassInfo(), &RefreshHeroesForImportMessage::s_classInfo, h);
}
