// Candidate for 0x0070E3C0 GameModeExplore::RegisterHandler_CenterOnObjectUnderCursorMessage.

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

struct CenterOnObjectUnderCursorMessage {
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
    bool HandleMessage_CenterOnObjectUnderCursorMessage(void* message);
    void RegisterHandler_CenterOnObjectUnderCursorMessage();
};

class CenterOnHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16620;

// FUNCTION: 0x0070E3C0
void GameModeExplore::RegisterHandler_CenterOnObjectUnderCursorMessage() {
    CenterOnHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage;
        CenterOnHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        CenterOnHandler* p = (CenterOnHandler*)mem;
        p->vptr = &DAT_00B16620;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((CenterOnObjectUnderCursorMessage::GetType::s_guard & 1) == 0) {
        CenterOnObjectUnderCursorMessage::GetType::s_guard = CenterOnObjectUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnObjectUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &CenterOnObjectUnderCursorMessage::s_classInfo, h);
}
