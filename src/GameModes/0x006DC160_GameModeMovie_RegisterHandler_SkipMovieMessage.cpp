// Candidate for 0x006DC160 GameModeMovie::RegisterHandler_SkipMovieMessage.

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

struct SkipMovieMessage {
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
    static void* StaticClassInfo();
};

class GameModeMovie {
public:
    GameModeMovie(const GameModeMovie& other);
    bool HandleMessage_SkipMovieMessage(const SkipMovieMessage& msg);
    void RegisterHandler_SkipMovieMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    char pad0[0x84];
};

// FUNCTION: 0x006DC160
void GameModeMovie::RegisterHandler_SkipMovieMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeMovie, SkipMovieMessage, &GameModeMovie::HandleMessage_SkipMovieMessage> Handler;
    Handler* h;
    Handler* p = (Handler*)operator_new(0x10);
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (GameModeMovie::*pm)(const SkipMovieMessage&) = &GameModeMovie::HandleMessage_SkipMovieMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0) {
        SkipMovieMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipMovieMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeMovie::GetClassInfo::s_guard & 1) == 0) {
        GameModeMovie::GetClassInfo::s_guard |= 1;
        GameModeMovie::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeMovie::s_classInfo, &SkipMovieMessage::s_classInfo, h);
}
