// Candidate for 0x006AA2B0 CCCreature::RegisterHandler_SetQuickslotMessage.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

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

class MessageRegistry {
public:
    void Register(void* classInfoBase, ClassInfo* classInfo, void* handler);
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};
}
}

class SetQuickslotMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class CCObjectBase {
};

class ItemPossessorBase {
};

class CCCreature : public CCObjectBase, public ItemPossessorBase {
public:
    static void* StaticClassInfo();
    bool HandleMessage(const SetQuickslotMessage& msg);
    bool HandleMessage_SetQuickslotMessage(void* msg);
    void RegisterHandler_SetQuickslotMessage();
};

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual ~MemberFunctionMessageHandler();
    bool (C::*handler)(void*);
    MemberFunctionMessageHandler()
        : handler(&C::HandleMessage_SetQuickslotMessage)
    {
    }
};
}
}

// FUNCTION: 0x006AA2B0
void CCCreature::RegisterHandler_SetQuickslotMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCCreature, SetQuickslotMessage, &CCCreature::HandleMessage>* h =
        (Messages::Private::MemberFunctionMessageHandler<CCCreature, SetQuickslotMessage, &CCCreature::HandleMessage>*)operator_new(0x10);
    if (h != 0)
    {
        h->Messages::Private::MemberFunctionMessageHandler<CCCreature, SetQuickslotMessage, &CCCreature::HandleMessage>::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &SetQuickslotMessage::s_classInfo, h);
}
