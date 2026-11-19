class MessageRegistry {
public:
    void Register(int* classInfo, int* messageClassInfo, void* handler);
};

void* operator_new(unsigned int size);

class StoreBaseA {
public:
    virtual ~StoreBaseA();
    int padA[3];
};

class StoreBaseB {
public:
    virtual ~StoreBaseB();
    int padB[3];
};

class Store : public StoreBaseA, public StoreBaseB {
public:
    void RegisterHandler_BuyItemMessage();
    static int* StaticClassInfo();
    bool HandleMessage_BuyItemMessage(void* message);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler();
    bool (Store::*fn)(void*);
    int unk0C;
};
}
class Message {
public:
    static int s_classInfo[];
};
}

class BuyItemMessage {
public:
    static int s_classInfo[2];
};

namespace GetType {
extern unsigned int s_guard;
}

// FUNCTION: 0x007ED770
void Store::RegisterHandler_BuyItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        h->fn = &Store::HandleMessage_BuyItemMessage;
    } else {
        h = 0;
    }
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard |= 1;
        BuyItemMessage::s_classInfo[1] = (int)Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(Store::StaticClassInfo(), BuyItemMessage::s_classInfo, h);
}
