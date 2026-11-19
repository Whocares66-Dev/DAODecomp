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
}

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
    void HandleMessage_RawInputMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_RawInputMessage();
    char pad0[0xd8 - 4];
};

class RawInputMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Messages {
namespace Private {
template <class C, class M, void (C::*F)(void*)> class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {
    }
    virtual ~MemberFunctionMessageHandler() {}
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};
}
}

// FUNCTION: 0x00640A30
void GameModeController::RegisterHandler_RawInputMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, RawInputMessage, &GameModeController::HandleMessage_RawInputMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        void (GameModeController::*pm)(void*) = &GameModeController::HandleMessage_RawInputMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
    } else {
        h = 0;
    }
    if ((RawInputMessage::GetType::s_guard & 1) == 0) {
        RawInputMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &RawInputMessage::s_classInfo, h);
}
