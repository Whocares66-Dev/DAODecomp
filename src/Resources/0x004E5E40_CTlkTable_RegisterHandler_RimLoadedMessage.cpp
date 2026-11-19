// Candidate for 0x004E5E40 CTlkTable::RegisterHandler_RimLoadedMessage.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};

class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
    static ClassNode s_classInfo;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int unk4[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage {
public:
    static ClassNode s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    void (C::*fn)(void*);
    MemberFunctionMessageHandler(void (C::*f)(void*)) : fn(f) {}
};
}
}

class MessageRegistry {
public:
    void Register(void* cls, void* info, void* handler);
};

class RimLoadedMessage {
public:
    static Messages::ClassNode s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class CTlkTable : public Messages::MessageObserver {
public:
    struct TlkEntry;
    CTlkTable();
    CTlkTable(const CTlkTable& other);
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CTlkTable();

    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage(const RimLoadedMessage& msg);
    void HandleMessage_RimLoadedMessage(void* msg);
    void RegisterHandler_RimLoadedMessage();
};

typedef Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimLoadedMessage, &CTlkTable::HandleMessage> RimLoadedHandler;

Messages::ClassNode RimLoadedMessage::s_classInfo;
int RimLoadedMessage::GetType::s_guard;
int Messages::GameMessage::GetType::s_guard;
Messages::ClassNode Messages::GameMessage::s_classInfo;
CTlkTable::ClassNode CTlkTable::s_classInfo;
int CTlkTable::GetClassInfo::s_guard;

// FUNCTION: 0x004E5E40
void CTlkTable::RegisterHandler_RimLoadedMessage()
{
    RimLoadedHandler* h = (RimLoadedHandler*)operator_new(0x10);
    if (h) {
        void (CTlkTable::*f)(void*) = &CTlkTable::HandleMessage_RimLoadedMessage;
        h->RimLoadedHandler::MemberFunctionMessageHandler(f);
    } else {
        h = 0;
    }
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0) {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RimLoadedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((CTlkTable::GetClassInfo::s_guard & 1) == 0) {
        CTlkTable::GetClassInfo::s_guard = CTlkTable::GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &RimLoadedMessage::s_classInfo, h);
}
