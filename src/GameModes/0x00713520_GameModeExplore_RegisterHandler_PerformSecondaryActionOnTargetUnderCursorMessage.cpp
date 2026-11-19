// Candidate for 0x00713520 GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage.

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

struct PerformSecondaryActionOnTargetUnderCursorMessage {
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
    bool HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage(void* message);
    void RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage();
};

class SecondaryActionHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164AC;

// FUNCTION: 0x00713520
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage() {
    SecondaryActionHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage;
        SecondaryActionHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SecondaryActionHandler* p = (SecondaryActionHandler*)mem;
        p->vptr = &DAT_00B164AC;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard = PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo, h);
}
