// Candidate for 0x006AD5F0 CCCreature::RegisterHandler_SwitchWeaponSetMessage.

void* __cdecl operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class CCObjectStub {
public:
    int pad0[0x10];
};
class ItemPossessorStub {
public:
    int pad0[0x10];
};

class CCCreature : public CCObjectStub, public ItemPossessorStub {
public:
    bool HandleMessage_SwitchWeaponSetMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_SwitchWeaponSetMessage();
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
        static unsigned int s_guard;
    };
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* msg);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    bool (CCCreature::*fn)(void*);
    MemberFunctionMessageHandler(bool (CCCreature::*f)(void*)) : fn(f) {}
};
}
}

class SwitchWeaponSetMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x006AD5F0
void CCCreature::RegisterHandler_SwitchWeaponSetMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&CCCreature::HandleMessage_SwitchWeaponSetMessage);
    } else {
        h = 0;
    }
    if ((SwitchWeaponSetMessage::GetType::s_guard & 1) == 0) {
        SwitchWeaponSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &SwitchWeaponSetMessage::s_classInfo, h);
}
