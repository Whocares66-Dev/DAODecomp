void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    struct ClassInfo {
        int unk0;
        void* parent;
    };
    static ClassInfo s_classInfo;
};

namespace Private {
struct MemFnPtr {
    void* fn;
    unsigned adj;
    MemFnPtr(void* f, unsigned a) : fn(f), adj(a) {}
};

class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual bool Handle(void* message) = 0;
};

template<class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual bool Handle(void* message);
    int unk4;
    MemFnPtr target;
    MemberFunctionMessageHandler(MemFnPtr t) : target(t) {}
};
}
}

class InstallContentMessage {
public:
    struct ClassInfo {
        int unk0;
        void* parent;
    };
    static ClassInfo s_classInfo;
    class GetType {
    public:
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class PRCGUIShared {
public:
    static void* StaticClassInfo();
    static void HandleMessage_InstallContentMessage();
    bool HandleMessage(const InstallContentMessage& m);
    void RegisterHandler_InstallContentMessage();
};

// FUNCTION: 0x004B3D10
void PRCGUIShared::RegisterHandler_InstallContentMessage()
{
    Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, InstallContentMessage, &PRCGUIShared::HandleMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, InstallContentMessage, &PRCGUIShared::HandleMessage>(
            Messages::Private::MemFnPtr((void*)HandleMessage_InstallContentMessage, 0));
    if ((InstallContentMessage::GetType::s_guard & 1) == 0) {
        InstallContentMessage::GetType::s_guard = InstallContentMessage::GetType::s_guard | 1;
        InstallContentMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &InstallContentMessage::s_classInfo, h);
}
