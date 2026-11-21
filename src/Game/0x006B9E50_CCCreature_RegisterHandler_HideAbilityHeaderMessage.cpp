// Candidate for 0x006B9E50 CCCreature::RegisterHandler_HideAbilityHeaderMessage.

#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

// CCCreature has two bases, so its member function pointers are 8 bytes (fn + this adjustment).
class CCObject {
public:
    virtual void vf0();
};



class CCCreature : public CCObject, public ItemPossessor {
public:
    static void* StaticClassInfo();
    bool HandleMessage_HideAbilityHeaderMessage(void* msg);
    void RegisterHandler_HideAbilityHeaderMessage();
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    class GetType {
    public:
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {
        handler = &CCCreature::HandleMessage_HideAbilityHeaderMessage;
    }
    virtual ~MemberFunctionMessageHandler() {}
    virtual void Handle();
    bool (CCCreature::*handler)(void*);
};
}
}

class HideAbilityHeaderMessage {
public:
    class GetType {
    public:
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

void* operator_new(unsigned int size);

// FUNCTION: 0x006B9E50
void CCCreature::RegisterHandler_HideAbilityHeaderMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0)
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
    else
        h = 0;
    if ((HideAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        HideAbilityHeaderMessage::GetType::s_guard = HideAbilityHeaderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAbilityHeaderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &HideAbilityHeaderMessage::s_classInfo, h);
}
