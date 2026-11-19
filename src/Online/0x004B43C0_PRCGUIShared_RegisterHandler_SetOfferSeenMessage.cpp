void* operator_new(unsigned int size);

class Base1 {
public:
    virtual void A();
    int unk4;
};
class Base2 {
public:
    virtual void B();
    int unk4;
};

class PRCGUIShared : public Base1, public Base2 {
public:
    void RegisterHandler_SetOfferSeenMessage();
    void HandleMessage_SetOfferSeenMessage();
    static void* StaticClassInfo();
};

namespace Messages {
class Message {
public:
    static int s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};

class MemberFunctionMessageHandler : public MessageHandler {
public:
    void (PRCGUIShared::*mfp)();
    MemberFunctionMessageHandler(void (PRCGUIShared::*m)()) : mfp(m) {}
};
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class SetOfferSeenMessage {
public:
    struct ClassInfo {
        int unk0;
        void* parent;
    };
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x004B43C0
void PRCGUIShared::RegisterHandler_SetOfferSeenMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&PRCGUIShared::HandleMessage_SetOfferSeenMessage);
    } else {
        h = 0;
    }
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0) {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        SetOfferSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &SetOfferSeenMessage::s_classInfo, h);
}
