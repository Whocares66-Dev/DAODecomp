// Candidate for 0x006408B0 GameModeController::RegisterHandler_LoadGameMessage.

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

struct LoadGameMessage : Messages::GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class GameModeController {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    bool HandleMessage_LoadGameMessage(const LoadGameMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_LoadGameMessage();
    char pad0[0xd8 - 4];
};

// FUNCTION: 0x006408B0
void GameModeController::RegisterHandler_LoadGameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, LoadGameMessage, &GameModeController::HandleMessage_LoadGameMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (GameModeController::*pm)(const LoadGameMessage&) = &GameModeController::HandleMessage_LoadGameMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((LoadGameMessage::GetType::s_guard & 1) == 0) {
        LoadGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &LoadGameMessage::s_classInfo, h);
}
