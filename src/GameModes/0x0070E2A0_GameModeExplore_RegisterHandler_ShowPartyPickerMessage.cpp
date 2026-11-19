// Candidate for 0x0070E2A0 GameModeExplore::RegisterHandler_ShowPartyPickerMessage.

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
struct ShowPartyPickerMessage {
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
    bool HandleMessage_ShowPartyPickerMessage(void* message);
};

// keeps its own GameModeExplore: C2440 'specialization' : cannot convert from 'overloaded-function' to 'bool (__thiscall GameModeExplore::* )(const Messages::ShowPartyPickerMessage &)'
class GameModeExplore : public GameMode {
public:
    bool HandleMessage(const Messages::ShowPartyPickerMessage& msg);
    void RegisterHandler_ShowPartyPickerMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x0070E2A0
void GameModeExplore::RegisterHandler_ShowPartyPickerMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, Messages::ShowPartyPickerMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameMode::*pm)(void*) = &GameMode::HandleMessage_ShowPartyPickerMessage;
        Handler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((Messages::ShowPartyPickerMessage::GetType::s_guard & 1) == 0) {
        Messages::ShowPartyPickerMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &Messages::ShowPartyPickerMessage::s_classInfo, h);
}
