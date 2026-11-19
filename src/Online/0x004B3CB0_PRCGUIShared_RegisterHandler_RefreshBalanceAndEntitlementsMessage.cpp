// Candidate for 0x004B3CB0 PRCGUIShared::RegisterHandler_RefreshBalanceAndEntitlementsMessage.

void* operator_new(unsigned int size);

class PRCGUIShared;

namespace Messages {
class Message {
public:
    struct ClassInfo {
        int unk0;
        ClassInfo* parent;
    };
    static ClassInfo s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    virtual void HandleMessage(void* message);
    MemberFunctionMessageHandler() {}
    int unk4;
    void* handler;
    int unkC;
};
}
}

class RefreshBalanceAndEntitlementsMessage {
public:
    struct ClassInfo {
        int unk0;
        Messages::Message::ClassInfo* parent;
    };
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* classInfo, void* cls, void* handler);
};

class PRCGUIShared {
public:
    static void* StaticClassInfo();
    void RegisterHandler_RefreshBalanceAndEntitlementsMessage();
    static void HandleMessage_RefreshBalanceAndEntitlementsMessage(void* message);
};


struct HandlerTail {
    void* fn;
    int z;
};

__forceinline Messages::Private::MemberFunctionMessageHandler* ConstructHandler(void* mem)
{
    Messages::Private::MemberFunctionMessageHandler* p = (Messages::Private::MemberFunctionMessageHandler*)mem;
    p->MemberFunctionMessageHandler::MemberFunctionMessageHandler();
    return p;
}

// FUNCTION: 0x004B3CB0
void PRCGUIShared::RegisterHandler_RefreshBalanceAndEntitlementsMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    void* mem = operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (mem != 0) {
        HandlerTail t;
        t.fn = (void*)&PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage;
        t.z = 0;
        h = ConstructHandler(mem);
        *(HandlerTail*)&h->handler = t;
    } else {
        h = 0;
    }
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0) {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard = RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reg->Register(PRCGUIShared::StaticClassInfo(), &RefreshBalanceAndEntitlementsMessage::s_classInfo, h);
}
