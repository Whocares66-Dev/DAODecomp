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

class BaseA { public: virtual void unkA(); int a; };
class BaseB { public: virtual void unkB(); int b; };

class ConversationData : public BaseA, public BaseB {
public:
    static void* StaticMessageReceiverType();
    unsigned char HandleMessage_SelectResponseMessage(const void* msg);
    void RegisterHandler_SelectResponseMessage();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(unsigned char (ConversationData::*f)(const void*)) : fn(f) {}
    unsigned char (ConversationData::*fn)(const void*);
};
}
}

// FUNCTION: 0x00690310
void ConversationData::RegisterHandler_SelectResponseMessage()
{
    Messages::Private::MemberFunctionMessageHandler* handler =
        new Messages::Private::MemberFunctionMessageHandler(&ConversationData::HandleMessage_SelectResponseMessage);
    if ((SelectResponseMessage::GetType::s_guard & 1) == 0) {
        SelectResponseMessage::GetType::s_guard = SelectResponseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectResponseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(StaticMessageReceiverType(), &SelectResponseMessage::s_classInfo, handler);
}
