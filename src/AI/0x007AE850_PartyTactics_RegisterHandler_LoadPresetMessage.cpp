struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class PartyTactics;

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

class MessageRegistry {
public:
    void Register(void* classInfo, void* loadClassInfo, void* handler);
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* Clone() = 0;
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual ~Observer();
    int unk4;
};
}

class PartyTactics : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_LoadPresetMessage(void* message);
    void RegisterHandler_LoadPresetMessage();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (PartyTactics::*f)(void*)) : fn(f) {}
    virtual void Dispatch(void* message);
    bool (PartyTactics::*fn)(void*);
};
}
}

struct LoadPresetMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

void* operator_new(unsigned int size);

// FUNCTION: 0x007AE850
void PartyTactics::RegisterHandler_LoadPresetMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&PartyTactics::HandleMessage_LoadPresetMessage);
    } else {
        h = 0;
    }
    if ((LoadPresetMessage::GetType::s_guard & 1) == 0) {
        LoadPresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &LoadPresetMessage::s_classInfo, h);
}
