void* operator_new(unsigned int size);

namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};

class MessageReceiver {
public:
    virtual ~MessageReceiver() {}
    static ClassNode s_classInfo;
};

class Observer {
public:
    virtual ~Observer() {}
};

class MessageObserver : public MessageReceiver, public Observer {
public:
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

class MessageRegistry {
public:
    void Register(void* cls, void* parentCls, void* handler);
};

namespace Private {
template<class C, class M, void (C::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(void (C::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    void (C::*fn)(void*);
};
}
}

class RimUnloadedMessage {
public:
    static Messages::ClassNode s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class CTlkTable : public Messages::MessageObserver {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void HandleMessage_RimUnloadedMessage(void* msg);
    void RegisterHandler_RimUnloadedMessage();
};

Messages::ClassNode Messages::MessageReceiver::s_classInfo;
Messages::ClassNode Messages::MessageObserver::s_classInfo;
int Messages::MessageObserver::GetClassInfo::s_guard;
Messages::ClassNode Messages::Message::s_classInfo;
Messages::ClassNode Messages::GameMessage::s_classInfo;
int Messages::GameMessage::GetType::s_guard;
Messages::ClassNode RimUnloadedMessage::s_classInfo;
int RimUnloadedMessage::GetType::s_guard;
CTlkTable::ClassNode CTlkTable::s_classInfo;
int CTlkTable::GetClassInfo::s_guard;

// FUNCTION: 0x004E5160
void CTlkTable::RegisterHandler_RimUnloadedMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CTlkTable, void, &CTlkTable::HandleMessage_RimUnloadedMessage>* h;
    h = (Messages::Private::MemberFunctionMessageHandler<CTlkTable, void, &CTlkTable::HandleMessage_RimUnloadedMessage>*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler<CTlkTable, void, &CTlkTable::HandleMessage_RimUnloadedMessage>::MemberFunctionMessageHandler(&CTlkTable::HandleMessage_RimUnloadedMessage);
    } else {
        h = 0;
    }
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0) {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RimUnloadedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((CTlkTable::GetClassInfo::s_guard & 1) == 0) {
        CTlkTable::GetClassInfo::s_guard = CTlkTable::GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        CTlkTable::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&CTlkTable::s_classInfo, &RimUnloadedMessage::s_classInfo, h);
}
