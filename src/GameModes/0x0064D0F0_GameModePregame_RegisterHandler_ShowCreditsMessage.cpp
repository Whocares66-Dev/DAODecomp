// Candidate for 0x0064D0F0 GameModePregame::RegisterHandler_ShowCreditsMessage.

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
struct ShowCreditsMessage {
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
    void Register(ClassInfo* a, ClassInfo* b, void* c);
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModePregame : public GameMode {
public:
    GameModePregame(const GameModePregame& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModePregame();
    bool HandleMessage(const Messages::ShowCreditsMessage& msg);
    bool HandleMessage_ShowCreditsMessage(const Messages::ShowCreditsMessage& msg);
    void RegisterHandler_ShowCreditsMessage();
    char pad0[0x84 - 4];
    int field84;
    int field88;
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x0064D0F0
void GameModePregame::RegisterHandler_ShowCreditsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, Messages::ShowCreditsMessage, &GameModePregame::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModePregame::*pm)(const Messages::ShowCreditsMessage&) = &GameModePregame::HandleMessage_ShowCreditsMessage;
        Handler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((Messages::ShowCreditsMessage::GetType::s_guard & 1) == 0) {
        Messages::ShowCreditsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::ShowCreditsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePregame::GetClassInfo::s_guard & 1) == 0) {
        GameModePregame::GetClassInfo::s_guard |= 1;
        GameModePregame::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModePregame::s_classInfo, &Messages::ShowCreditsMessage::s_classInfo, h);
}
