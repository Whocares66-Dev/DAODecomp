// Candidate for 0x006BFB80 CCCreature::RegisterHandler_EquipItemMessage. Check: python tools/daocheck.py <this file>

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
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

class EquipItemMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

void* operator_new(unsigned int size);
class MessageRegistry {
public:
    void Register(void* classInfo, void* msgClass, void* handler);
};

// Two bases so that a pointer to member function is the 8-byte
// (function, this-adjustment) form.
class CCObject {
public:
    virtual ~CCObject() {}
};

class ItemPossessor {
public:
    virtual void OnItemAdded(void* item) {}
};

class CCCreature : public CCObject, public ItemPossessor {
public:
    bool HandleMessage_EquipItemMessage(const EquipItemMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_EquipItemMessage();
};

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    MemberFunctionMessageHandler(bool (C::*f)(const M&)) : fn(f) {}
    bool (C::*fn)(const M&);
};
}
}

// FUNCTION: 0x006BFB80
void CCCreature::RegisterHandler_EquipItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCCreature, EquipItemMessage, &CCCreature::HandleMessage_EquipItemMessage>* handler =
        new Messages::Private::MemberFunctionMessageHandler<CCCreature, EquipItemMessage, &CCCreature::HandleMessage_EquipItemMessage>(&CCCreature::HandleMessage_EquipItemMessage);
    if ((EquipItemMessage::GetType::s_guard & 1) == 0)
    {
        EquipItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EquipItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &EquipItemMessage::s_classInfo, handler);
}
