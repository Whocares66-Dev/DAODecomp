#include <new>

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
    int unk8;
};

struct MemberPtr {
    void* fn;
    int adj;
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(const MemberPtr& p) : mp(p) {}
    virtual ~MemberFunctionMessageHandler();
    int unk4;
    MemberPtr mp;
};
}
}

class CloseStoreMessage : public Messages::Message {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(int* info, ClassInfo* type, Messages::Private::MemberFunctionMessageHandler* handler);
};

class Store {
public:
    static int* StaticClassInfo();
    static void HandleMessage_CloseStoreMessage();
    void RegisterHandler_CloseStoreMessage();
};

// FUNCTION: 0x007ED270
void Store::RegisterHandler_CloseStoreMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h) {
        MemberPtr mp = { (void*)&Store::HandleMessage_CloseStoreMessage, 0 };
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(mp);
    } else {
        h = 0;
    }
    if ((CloseStoreMessage::GetType::s_guard & 1) == 0) {
        CloseStoreMessage::GetType::s_guard |= 1;
        CloseStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((int*)Store::StaticClassInfo(), &CloseStoreMessage::s_classInfo, h);
}
