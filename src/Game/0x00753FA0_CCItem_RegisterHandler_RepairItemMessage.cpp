// Candidate for 0x00753FA0 CCItem::RegisterHandler_RepairItemMessage. Check: python tools/daocheck.py <this file>

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class MessageRegistry {
public:
    void Register(void* classInfo, void* messageInfo, void* handler);
};

class Base1 {
public:
    virtual void Slot0();
};

class Base2 {
public:
    virtual void Slot0();
};

class CCItem : public Base1, public Base2 {
public:
    static void* StaticClassInfo();
    bool HandleMessage_RepairItemMessage(void* message);
    void RegisterHandler_RepairItemMessage();
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};

template<class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    bool (C::*fn)(void*);
    MemberFunctionMessageHandler() : fn(F) {}
};
}
}

class RepairItemMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

// FUNCTION: 0x00753FA0
void CCItem::RegisterHandler_RepairItemMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage_RepairItemMessage> Handler;
    Handler* h = new Handler();
    if ((RepairItemMessage::GetType::s_guard & 1) == 0) {
        RepairItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RepairItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &RepairItemMessage::s_classInfo, h);
}
