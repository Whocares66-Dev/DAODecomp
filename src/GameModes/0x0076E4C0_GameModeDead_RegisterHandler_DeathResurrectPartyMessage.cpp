struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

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
template<class C, class M, bool (__stdcall *F)(void*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler() {}
    int unk4;
    struct Target {
        bool (__stdcall *fn)(void*);
        int adj;
    } target;
};
}
}

class DeathResurrectPartyMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class MessageRegistry {
public:
    void Register(ClassInfo* a, ClassInfo* b, void* handler);
};

class GameModeDead : public GameMode {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    static bool __stdcall HandleMessage_DeathResurrectPartyMessage(void* message);
    void RegisterHandler_DeathResurrectPartyMessage();
};

GameModeDead::ClassNode GameModeDead::s_classInfo;

// FUNCTION: 0x0076E4C0
void GameModeDead::RegisterHandler_DeathResurrectPartyMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeDead, int, &GameModeDead::HandleMessage_DeathResurrectPartyMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        Handler::Target v;
        v.fn = &GameModeDead::HandleMessage_DeathResurrectPartyMessage;
        v.adj = 0;
        p->Handler::MemberFunctionMessageHandler();
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0) {
        DeathResurrectPartyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeathResurrectPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeDead::GetClassInfo::s_guard & 1) == 0) {
        GameModeDead::GetClassInfo::s_guard |= 1;
        GameModeDead::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((ClassInfo*)&GameModeDead::s_classInfo, &DeathResurrectPartyMessage::s_classInfo, h);
}
