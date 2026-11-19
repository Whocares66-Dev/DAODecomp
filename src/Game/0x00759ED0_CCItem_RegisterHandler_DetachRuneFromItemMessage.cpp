// Candidate for 0x00759ED0 CCItem::RegisterHandler_DetachRuneFromItemMessage. Check: python tools/daocheck.py <this file>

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
        static unsigned int s_guard;
    };
};
}

class DetachRuneFromItemMessage {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};

class CCItemBaseA {
public:
    int pad0[0x4];
};

class CCItemBaseB {
public:
    int pad0[0x4];
};

class CCItem : public CCItemBaseA, public CCItemBaseB {
public:
    bool HandleMessage_DetachRuneFromItemMessage(const DetachRuneFromItemMessage& message);
    static void* StaticClassInfo();
    void RegisterHandler_DetachRuneFromItemMessage();
};

class MessageRegistry {
public:
    void Register(void* classInfo, void* typeInfo, void* handler);
};

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() : handler(F) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*handler)(const M&);
};
}
}

// FUNCTION: 0x00759ED0
void CCItem::RegisterHandler_DetachRuneFromItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage_DetachRuneFromItemMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage_DetachRuneFromItemMessage>();
    if (DetachRuneFromItemMessage::GetType::s_guard & 1) {
    } else {
        DetachRuneFromItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DetachRuneFromItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &DetachRuneFromItemMessage::s_classInfo, h);
}
