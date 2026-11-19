class CCPartyBaseA {
public:
    int unk0;
};

class CCPartyBaseB {
public:
    int unk0;
};

class CCParty;

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class Message {
public:
    static int s_classInfo;
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class HideUberAlertMessage {
public:
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class CCParty : public CCPartyBaseA, public CCPartyBaseB {
public:
    static int* StaticClassInfo();
    void RegisterHandler_HideUberAlertMessage();
    bool HandleMessage_HideUberAlertMessage(void* msg);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (CCParty::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (CCParty::*fn)(void*);
};
}
}

// FUNCTION: 0x00630A00
void CCParty::RegisterHandler_HideUberAlertMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&CCParty::HandleMessage_HideUberAlertMessage);
    } else {
        h = 0;
    }
    if (!(HideUberAlertMessage::GetType::s_guard & 1)) {
        HideUberAlertMessage::GetType::s_guard |= 1;
        HideUberAlertMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &HideUberAlertMessage::s_classInfo, h);
}
