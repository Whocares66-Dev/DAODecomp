// Candidate for 0x006AA1B0 CCCreature::RegisterHandler_UnequipItemMessage.

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class UnequipItemMessage;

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
}

class UnequipItemMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class CCObjectBase {
public:
    virtual void vf0();
};

class ItemPossessorBase {
public:
    virtual void vf0();
};

class CCCreature : public CCObjectBase, public ItemPossessorBase {
public:
    bool HandleMessage_UnequipItemMessage(const UnequipItemMessage& msg);
    void RegisterHandler_UnequipItemMessage();
    static void* StaticClassInfo();
};

typedef bool (CCCreature::*HandlerFn)(const UnequipItemMessage&);

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
}
}

class MemberFunctionMessageHandler : public Messages::Private::MessageHandler {
public:
    HandlerFn fn;
    MemberFunctionMessageHandler(HandlerFn f) : fn(f) {}
};

class MessageRegistry {
public:
    void Register(void* a, void* b, MemberFunctionMessageHandler* h);
};

void* operator_new(unsigned int size);

// FUNCTION: 0x006BD420
void CCCreature::RegisterHandler_UnequipItemMessage()
{
    MemberFunctionMessageHandler* h = (MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
    {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_UnequipItemMessage);
    }
    else
    {
        h = 0;
    }
    if ((UnequipItemMessage::GetType::s_guard & 1) == 0)
    {
        UnequipItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnequipItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(StaticClassInfo(), &UnequipItemMessage::s_classInfo, h);
}
