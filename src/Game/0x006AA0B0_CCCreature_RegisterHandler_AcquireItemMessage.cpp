// Candidate for 0x006AA1B0 CCCreature::RegisterHandler_AcquireItemMessage.

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class AcquireItemMessage;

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

class AcquireItemMessage {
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
    bool HandleMessage_AcquireItemMessage(const AcquireItemMessage& msg);
    void RegisterHandler_AcquireItemMessage();
    static void* StaticClassInfo();
};

typedef bool (CCCreature::*HandlerFn)(const AcquireItemMessage&);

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

// FUNCTION: 0x006AA0B0
void CCCreature::RegisterHandler_AcquireItemMessage()
{
    MemberFunctionMessageHandler* h = (MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
    {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_AcquireItemMessage);
    }
    else
    {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(StaticClassInfo(), &AcquireItemMessage::s_classInfo, h);
}
