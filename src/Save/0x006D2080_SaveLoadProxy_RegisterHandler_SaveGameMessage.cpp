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

class SaveGameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* info, void* classInfo, void* handler);
};

namespace Messages { class MessageReceiver { public: virtual ~MessageReceiver() {} }; class Observer { public: virtual ~Observer() {} }; }
class SaveLoadProxy : public Messages::MessageReceiver, public Messages::Observer {
public:
    static void* StaticClassInfo();
    bool HandleMessage_SaveGameMessage(int message);
    void RegisterHandler_SaveGameMessage();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (SaveLoadProxy::*f)(int)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (SaveLoadProxy::*fn)(int);
};
}
}

// FUNCTION: 0x006D2080
void SaveLoadProxy::RegisterHandler_SaveGameMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&SaveLoadProxy::HandleMessage_SaveGameMessage);
    if ((SaveGameMessage::GetType::s_guard & 1) == 0) {
        SaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &SaveGameMessage::s_classInfo, h);
}
