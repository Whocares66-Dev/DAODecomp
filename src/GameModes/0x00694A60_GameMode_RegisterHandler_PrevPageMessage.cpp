int Stub_ReturnTrue_4();
void* operator_new(unsigned int size);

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

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* msg);
};

template <class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() {
    }
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};
}
}

class PrevPageMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class GameMode {
public:
    bool HandleMessage(const PrevPageMessage& msg);
    void RegisterHandler_PrevPageMessage();
    static void* StaticClassInfo();
};

// FUNCTION: 0x00694A60
void GameMode::RegisterHandler_PrevPageMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, PrevPageMessage, &GameMode::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        v.fn = (void*)Stub_ReturnTrue_4;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((PrevPageMessage::GetType::s_guard & 1) == 0) {
        PrevPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PrevPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameMode::StaticClassInfo(), &PrevPageMessage::s_classInfo, h);
}
