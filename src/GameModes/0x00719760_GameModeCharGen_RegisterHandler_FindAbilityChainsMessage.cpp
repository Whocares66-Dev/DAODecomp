// Candidate for 0x00719760 GameModeCharGen::RegisterHandler_FindAbilityChainsMessage.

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
struct FindAbilityChainsMessage {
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

class GameModeCharGen : public GameMode {
public:
    bool HandleMessage(const Messages::FindAbilityChainsMessage& msg);
    bool HandleMessage_FindAbilityChainsMessage(const Messages::FindAbilityChainsMessage& msg);
    void RegisterHandler_FindAbilityChainsMessage();
    char pad0[0x84 - 4];
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x00719760
void GameModeCharGen::RegisterHandler_FindAbilityChainsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, Messages::FindAbilityChainsMessage, &GameModeCharGen::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeCharGen::*pm)(const Messages::FindAbilityChainsMessage&) = &GameModeCharGen::HandleMessage_FindAbilityChainsMessage;
        Handler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((Messages::FindAbilityChainsMessage::GetType::s_guard & 1) == 0) {
        Messages::FindAbilityChainsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeCharGen::GetClassInfo::s_guard & 1) == 0) {
        GameModeCharGen::GetClassInfo::s_guard |= 1;
        GameModeCharGen::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeCharGen::s_classInfo, &Messages::FindAbilityChainsMessage::s_classInfo, h);
}
