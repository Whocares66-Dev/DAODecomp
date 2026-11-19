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

struct CancelAbilityTargetingMessage {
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
    void Register(void* a, void* b, void* c);
};

class GameModeExplore {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_CancelAbilityTargetingMessage(void* msg);
    void RegisterHandler_CancelAbilityTargetingMessage();
};

class CancelHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164F4;

// FUNCTION: 0x00712150
void GameModeExplore::RegisterHandler_CancelAbilityTargetingMessage() {
    CancelHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_CancelAbilityTargetingMessage;
        CancelHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        CancelHandler* p = (CancelHandler*)mem;
        p->vptr = &DAT_00B164F4;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((CancelAbilityTargetingMessage::GetType::s_guard & 1) == 0) {
        CancelAbilityTargetingMessage::GetType::s_guard = CancelAbilityTargetingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CancelAbilityTargetingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &CancelAbilityTargetingMessage::s_classInfo, h);
}
