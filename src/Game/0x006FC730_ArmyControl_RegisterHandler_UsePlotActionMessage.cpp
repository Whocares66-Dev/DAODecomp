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

class UsePlotActionMessage {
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

class ArmyControl : public SmartData::SmartObject {
public:
    void RegisterHandler_UsePlotActionMessage();
    bool HandleMessage_UsePlotActionMessage(void* message);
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
    MemberFunctionMessageHandler() { handler = &ArmyControl::HandleMessage_UsePlotActionMessage; }
    bool (ArmyControl::*handler)(void*);
};
}
}

// FUNCTION: 0x006FC730
void ArmyControl::RegisterHandler_UsePlotActionMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler();
    if ((UsePlotActionMessage::GetType::s_guard & 1) == 0) {
        UsePlotActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UsePlotActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(ArmyControl::StaticClassInfo(), &UsePlotActionMessage::s_classInfo, h);
}
