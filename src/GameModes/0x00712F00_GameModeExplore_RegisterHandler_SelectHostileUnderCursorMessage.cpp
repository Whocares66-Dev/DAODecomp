class GameModeBaseA {
public:
    int unk0;
};

class GameModeBaseB {
public:
    int unk0;
};

class GameModeExplore;

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Messages {
class Message {
public:
    static int s_classInfo;
};
namespace GameMessage {
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    extern ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class GameMode {
public:
    static int* StaticClassInfo();
};

class SelectHostileUnderCursorMessage {
public:
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// keeps its own GameModeExplore: C2146 syntax error : missing ';' before identifier 's_classInfo'
class GameModeExplore : public GameModeBaseA, public GameModeBaseB {
public:
    struct ClassInfoT {
        int unk0;
        int* parent;
    };
    static ClassInfoT s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    void RegisterHandler_SelectHostileUnderCursorMessage();
    bool HandleMessage_SelectHostileUnderCursorMessage(void* message);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GameModeExplore::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GameModeExplore::*fn)(void*);
};
}
}

// FUNCTION: 0x00712F00
void GameModeExplore::RegisterHandler_SelectHostileUnderCursorMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage);
    } else {
        h = 0;
    }
    if (!(SelectHostileUnderCursorMessage::GetType::s_guard & 1)) {
        SelectHostileUnderCursorMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = (int*)&Messages::Message::s_classInfo;
        }
        SelectHostileUnderCursorMessage::s_classInfo.parent = (int*)&Messages::GameMessage::s_classInfo;
    }
    if (!(GameModeExplore::GetClassInfo::s_guard & 1)) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &SelectHostileUnderCursorMessage::s_classInfo, h);
}
