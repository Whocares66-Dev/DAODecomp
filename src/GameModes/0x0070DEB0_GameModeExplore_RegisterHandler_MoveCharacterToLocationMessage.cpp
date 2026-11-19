// Candidate for 0x0070DEB0 GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage.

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

struct MoveCharacterToLocationMessage {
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
    bool HandleMessage_MoveCharacterToLocationMessage(void* msg);
    void RegisterHandler_MoveCharacterToLocationMessage();
};

class MoveCharacterHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1659C;

// FUNCTION: 0x0070DEB0
void GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage() {
    MoveCharacterHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_MoveCharacterToLocationMessage;
        MoveCharacterHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MoveCharacterHandler* p = (MoveCharacterHandler*)mem;
        p->vptr = &DAT_00B1659C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &MoveCharacterToLocationMessage::s_classInfo, h);
}
