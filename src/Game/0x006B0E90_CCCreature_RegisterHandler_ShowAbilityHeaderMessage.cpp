#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class ShowAbilityHeaderMessage {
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
}

// Two direct bases: pointers to members of CCCreature are 8 bytes (function + this delta).
class CCObject {
public:
    int pad0;
};


class CCCreature : public CCObject, public ItemPossessor {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_ShowAbilityHeaderMessage(const ShowAbilityHeaderMessage& msg);
    void RegisterHandler_ShowAbilityHeaderMessage();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (CCCreature::*f)(const ShowAbilityHeaderMessage&)) : handler(f) {}
    virtual ~MemberFunctionMessageHandler();
    bool (CCCreature::*handler)(const ShowAbilityHeaderMessage&);
};
}
}

class MessageRegistry {
public:
    void Register(void* result, ClassInfo* info, void* handler);
};

// FUNCTION: 0x006B0E90
void CCCreature::RegisterHandler_ShowAbilityHeaderMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler(&CCCreature::HandleMessage_ShowAbilityHeaderMessage);
    } else {
        h = 0;
    }
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0) {
        ShowAbilityHeaderMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAbilityHeaderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &ShowAbilityHeaderMessage::s_classInfo, h);
}
