struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class MessageRegistry {
public:
    void Register(void* recvType, ClassInfo* info, void* handler);
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    struct GetType {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class SelectResponseMessage {
public:
    struct GetType {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class BaseA { public: virtual void unkA(); int a; };
class BaseB { public: virtual void unkB(); int b; };

class GameModeDialog : public BaseA, public BaseB {
public:
    struct GetClassInfo {
        static int s_guard;
    };
    static ClassInfo s_classInfo;
    bool HandleMessage_SelectResponseMessage(const void* msg);
    void RegisterHandler_SelectResponseMessage();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GameModeDialog::*f)(const void*)) : fn(f) {}
    bool (GameModeDialog::*fn)(const void*);
};
}
}

// FUNCTION: 0x0068F0F0
void GameModeDialog::RegisterHandler_SelectResponseMessage()
{
    Messages::Private::MemberFunctionMessageHandler* handler =
        new Messages::Private::MemberFunctionMessageHandler(&GameModeDialog::HandleMessage_SelectResponseMessage);
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0) {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(&s_classInfo, &SelectResponseMessage::s_classInfo, handler);
}
