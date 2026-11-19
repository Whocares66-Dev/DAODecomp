struct ClassInfo {
    int id;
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

class SetBehaviourMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, ClassInfo* b, void* c);
};

namespace Messages {
class ExtraBase {
public:
    virtual void Extra();
};
}

namespace Messages {
class ExtraBase2 {
public:
    int pad;
};
}

namespace SmartData {
class SmartObject : public Messages::ExtraBase, public Messages::ExtraBase2 {
public:
};
}

class PartyTactics : public SmartData::SmartObject {
public:
    void RegisterHandler_SetBehaviourMessage();
    bool HandleMessage_SetBehaviourMessage(void* message);
    static void* StaticClassInfo();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle(void* message);
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() { handler = &PartyTactics::HandleMessage_SetBehaviourMessage; }
    bool (PartyTactics::*handler)(void*);
};
}
}

// FUNCTION: 0x007AD210
void PartyTactics::RegisterHandler_SetBehaviourMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler();
    if ((SetBehaviourMessage::GetType::s_guard & 1) == 0) {
        SetBehaviourMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetBehaviourMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(PartyTactics::StaticClassInfo(), &SetBehaviourMessage::s_classInfo, h);
}
