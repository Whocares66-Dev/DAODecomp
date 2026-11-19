// Candidate for 0x0070F0C0 GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage.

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

struct SelectNextCreatureTargetMessage {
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
    bool HandleMessage_SelectNextCreatureTargetMessage(void* msg);
    void RegisterHandler_SelectNextCreatureTargetMessage();
};

class SelectNextCreatureHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16548;

// FUNCTION: 0x0070F0C0
void GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage() {
    SelectNextCreatureHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage;
        SelectNextCreatureHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SelectNextCreatureHandler* p = (SelectNextCreatureHandler*)mem;
        p->vptr = &DAT_00B16548;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0) {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &SelectNextCreatureTargetMessage::s_classInfo, h);
}
