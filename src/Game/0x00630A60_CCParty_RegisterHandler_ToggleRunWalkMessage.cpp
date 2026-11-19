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
namespace GameMessage {
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    extern ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class ToggleRunWalkMessage {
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
    void RegisterHandler_ToggleRunWalkMessage();
    bool HandleMessage_ToggleRunWalkMessage(void* message);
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

// FUNCTION: 0x00630A60
void CCParty::RegisterHandler_ToggleRunWalkMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&CCParty::HandleMessage_ToggleRunWalkMessage);
    } else {
        h = 0;
    }
    if (!(ToggleRunWalkMessage::GetType::s_guard & 1)) {
        ToggleRunWalkMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = (int*)&Messages::Message::s_classInfo;
        }
        ToggleRunWalkMessage::s_classInfo.parent = (int*)&Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &ToggleRunWalkMessage::s_classInfo, h);
}
