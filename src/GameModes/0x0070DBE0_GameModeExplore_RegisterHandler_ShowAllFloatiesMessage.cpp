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

class ShowAllFloatiesMessage {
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

// keeps its own GameModeExplore: C2440 'specialization' : cannot convert from 'overloaded-function' to 'bool (__thiscall GameModeExplore::* )(const ShowAllFloatiesMessage &)'
class GameModeExplore {
public:
    bool HandleMessage(const ShowAllFloatiesMessage& msg);
    bool HandleMessage_ShowAllFloatiesMessage(void* message);
    void RegisterHandler_ShowAllFloatiesMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

class GameMode {
public:
    static void* StaticClassInfo();
};

// FUNCTION: 0x0070DBE0
void GameModeExplore::RegisterHandler_ShowAllFloatiesMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowAllFloatiesMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    Handler* p;
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        Handler::Target v;
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_ShowAllFloatiesMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->target = v;
        p = h;
    } else {
        p = 0;
    }
    h = p;
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        ShowAllFloatiesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &ShowAllFloatiesMessage::s_classInfo, h);
}
