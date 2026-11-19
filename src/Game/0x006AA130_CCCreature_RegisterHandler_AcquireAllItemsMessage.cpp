// Candidate for 0x006AA1B0 CCCreature::RegisterHandler_AcquireAllItemsMessage.

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class AcquireAllItemsMessage;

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

class AcquireAllItemsMessage {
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
    bool HandleMessage_AcquireAllItemsMessage(const AcquireAllItemsMessage& msg);
    void RegisterHandler_AcquireAllItemsMessage();
    static void* StaticClassInfo();
};

typedef bool (CCCreature::*HandlerFn)(const AcquireAllItemsMessage&);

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

// FUNCTION: 0x006AA130
void CCCreature::RegisterHandler_AcquireAllItemsMessage()
{
    MemberFunctionMessageHandler* h = (MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
    {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_AcquireAllItemsMessage);
    }
    else
    {
        h = 0;
    }
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireAllItemsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(StaticClassInfo(), &AcquireAllItemsMessage::s_classInfo, h);
}
