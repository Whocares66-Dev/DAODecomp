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

class GameMessage {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class SelectPreviousCharacterMessage {
public:
    struct ClassInfoT {
        int unk0;
        void* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class CCParty : public CCPartyBaseA, public CCPartyBaseB {
public:
    static int* StaticClassInfo();
    void RegisterHandler_SelectPreviousCharacterMessage();
    bool HandleMessage_SelectPreviousCharacterMessage(void* message);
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

// FUNCTION: 0x00639730
void CCParty::RegisterHandler_SelectPreviousCharacterMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&CCParty::HandleMessage_SelectPreviousCharacterMessage);
    } else {
        h = 0;
    }
    if (!(SelectPreviousCharacterMessage::GetType::s_guard & 1)) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &SelectPreviousCharacterMessage::s_classInfo, h);
}
