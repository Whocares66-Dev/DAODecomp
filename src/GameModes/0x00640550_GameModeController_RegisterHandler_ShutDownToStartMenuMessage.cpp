// Candidate for 0x00640550 GameModeController::RegisterHandler_ShutDownToStartMenuMessage.

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
struct GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
struct ShutDownToStartMenuMessage {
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

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class GameModeCharGen {
public:
    bool HandleMessage_ExitToStartMenuMessage(const Messages::ShutDownToStartMenuMessage& msg);
};

class GameModeController {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    bool HandleMessage(const Messages::ShutDownToStartMenuMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_ShutDownToStartMenuMessage();
    char pad0[0xd8 - 4];
};

// FUNCTION: 0x00640550
void GameModeController::RegisterHandler_ShutDownToStartMenuMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::ShutDownToStartMenuMessage, &GameModeController::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (GameModeCharGen::*pm)(const Messages::ShutDownToStartMenuMessage&) = &GameModeCharGen::HandleMessage_ExitToStartMenuMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((Messages::ShutDownToStartMenuMessage::GetType::s_guard & 1) == 0) {
        Messages::ShutDownToStartMenuMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::ShutDownToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &Messages::ShutDownToStartMenuMessage::s_classInfo, h);
}
