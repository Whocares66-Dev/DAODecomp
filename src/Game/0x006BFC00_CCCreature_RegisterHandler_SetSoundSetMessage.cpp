// Candidate for 0x006AA2B0 CCCreature::RegisterHandler_SetSoundSetMessage.

#include "SetSoundSetMessage.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Messages {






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



class CCObjectBase {
};

class ItemPossessorBase {
};

class CCCreature : public CCObjectBase, public ItemPossessorBase {
public:
    static void* StaticClassInfo();
    bool HandleMessage(const SetSoundSetMessage& msg);
    bool HandleMessage_SetSoundSetMessage(void* msg);
    void RegisterHandler_SetSoundSetMessage();
};

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual ~MemberFunctionMessageHandler();
    bool (C::*handler)(void*);
    MemberFunctionMessageHandler()
        : handler(&C::HandleMessage_SetSoundSetMessage)
    {
    }
};
}
}

// FUNCTION: 0x006BFC00
void CCCreature::RegisterHandler_SetSoundSetMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCCreature, SetSoundSetMessage, &CCCreature::HandleMessage>* h =
        (Messages::Private::MemberFunctionMessageHandler<CCCreature, SetSoundSetMessage, &CCCreature::HandleMessage>*)operator_new(0x10);
    if (h != 0)
    {
        h->Messages::Private::MemberFunctionMessageHandler<CCCreature, SetSoundSetMessage, &CCCreature::HandleMessage>::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        SetSoundSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &SetSoundSetMessage::s_classInfo, h);
}
