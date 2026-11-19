// Candidate for 0x007189D0 GameModeGUI::RegisterHandler_FindAbilityChainsMessage.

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

class GameModeGUI : public GameMode {
public:
    bool HandleMessage(const Messages::FindAbilityChainsMessage& msg);
    bool HandleMessage_FindAbilityChainsMessage(void* message);
    void RegisterHandler_FindAbilityChainsMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x007189D0
void GameModeGUI::RegisterHandler_FindAbilityChainsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, Messages::FindAbilityChainsMessage, &GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeGUI::*pm)(void*) = &GameModeGUI::HandleMessage_FindAbilityChainsMessage;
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
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard |= 1;
        GameModeGUI::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeGUI::s_classInfo, &Messages::FindAbilityChainsMessage::s_classInfo, h);
}
