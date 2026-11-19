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

struct PerformAbilityOnSelectedTargetMessage {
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
    bool HandleMessage_PerformAbilityOnSelectedTargetMessage(void* msg);
    void RegisterHandler_PerformAbilityOnSelectedTargetMessage();
};

class MessageHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164DC;

// FUNCTION: 0x007120C0
void GameModeExplore::RegisterHandler_PerformAbilityOnSelectedTargetMessage() {
    MessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage;
        MessageHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MessageHandler* p = (MessageHandler*)mem;
        p->vptr = &DAT_00B164DC;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard = PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnSelectedTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &PerformAbilityOnSelectedTargetMessage::s_classInfo, h);
}
