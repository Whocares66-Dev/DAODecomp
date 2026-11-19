// Candidate for 0x007ED210 Store::RegisterHandler_SellItemMessage. Check: python tools/daocheck.py <this file>

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

struct ClassInfoRec {
    int unk0;
    void* parent;
};

class StoreBaseA {
public:
    virtual ~StoreBaseA() {}
    int padA[3];
};

class StoreBaseB {
public:
    virtual ~StoreBaseB() {}
    int padB[3];
};

class Store : public StoreBaseA, public StoreBaseB {
public:
    static int* StaticClassInfo();
    void RegisterHandler_SellItemMessage();
    void HandleMessage_SellItemMessage();
};

namespace Messages {
class Message {
public:
    static ClassInfoRec s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(void (Store::*f)()) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    void (Store::*fn)();
};
}
}

class SellItemMessage {
public:
    static ClassInfoRec s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* info, void* cls, void* handler);
};

// FUNCTION: 0x007ED210
void Store::RegisterHandler_SellItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&Store::HandleMessage_SellItemMessage);
    } else {
        h = 0;
    }
    if ((SellItemMessage::GetType::s_guard & 1) == 0) {
        SellItemMessage::GetType::s_guard |= 1;
        SellItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &SellItemMessage::s_classInfo, h);
}
