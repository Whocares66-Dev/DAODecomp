// Candidate for 0x00479AD0 OnlineFeatures::RegisterHandler_ReConnectMessage.

class MessageRegistry {
public:
    void Register(void* info, void* classInfo, void* handler);
};

namespace Messages {
class Message {
public:
    static int s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual bool Handle(void* message) = 0;
};

class OnlineFeatures;
template <class T, class M, bool (T::*F)(void*)>
class MemberFunctionMessageHandlerBase;
}
}

class ReConnectMessage {
public:
    struct ClassInfo {
        void* unk0;
        void* parent;
    };
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class OFBase1 {
public:
    virtual void vf00();
};

class OFBase2 {
public:
    virtual void vf00();
};

class OnlineFeatures : public OFBase1, public OFBase2 {
public:
    static void* StaticClassInfo();
    bool HandleMessage_ReConnectMessage(void* message);
    void RegisterHandler_ReConnectMessage();
};

namespace Messages {
namespace Private {
template <class T, class M, bool (T::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual bool Handle(void* message);
    bool (T::*fn)(void*);
};
}
}

// FUNCTION: 0x00479AD0
void OnlineFeatures::RegisterHandler_ReConnectMessage()
{
    Messages::Private::MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage, &OnlineFeatures::HandleMessage_ReConnectMessage>* handler =
        new Messages::Private::MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage, &OnlineFeatures::HandleMessage_ReConnectMessage>();
    if ((ReConnectMessage::GetType::s_guard & 1) == 0) {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &ReConnectMessage::s_classInfo, handler);
}
