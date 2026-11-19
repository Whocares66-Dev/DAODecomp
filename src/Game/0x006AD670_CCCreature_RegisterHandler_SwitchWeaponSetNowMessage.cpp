// Candidate for 0x006AD670 CCCreature::RegisterHandler_SwitchWeaponSetNowMessage.

void* __cdecl operator_new(unsigned int size);

// the handler's function/adjustor pair passed by value
struct HandlerThunk {
    void* fn;
    int adj;
};

__forceinline void* operator new(unsigned int, void* p) { return p; }

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class SwitchWeaponSetNowMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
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
        static int s_guard;
    };
};

namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(HandlerThunk t) : thunk(t) {}
    virtual ~MemberFunctionMessageHandler() {}
    int pad4;
    HandlerThunk thunk;
};
}
}

class MessageRegistry {
public:
    void Register(void* info, ClassInfo* cls, void* handler);
};

class CCCreature {
public:
    bool HandleMessage(const SwitchWeaponSetNowMessage& msg);
    static bool HandleMessage_SwitchWeaponSetNowMessage(void* self, const SwitchWeaponSetNowMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SwitchWeaponSetNowMessage();
};

// FUNCTION: 0x006AD670
void CCCreature::RegisterHandler_SwitchWeaponSetNowMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<CCCreature, SwitchWeaponSetNowMessage, &CCCreature::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        HandlerThunk t;
        t.fn = (void*)&CCCreature::HandleMessage_SwitchWeaponSetNowMessage;
        t.adj = 0;
        new (h) Handler(t);
    } else {
        h = 0;
    }
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0) {
        SwitchWeaponSetNowMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetNowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &SwitchWeaponSetNowMessage::s_classInfo, h);
}
