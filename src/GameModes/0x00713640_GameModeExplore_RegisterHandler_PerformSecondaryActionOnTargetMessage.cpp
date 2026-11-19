// Candidate for 0x00713640 GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage.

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

struct PerformSecondaryActionOnTargetMessage {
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
    bool HandleMessage_PerformSecondaryActionOnTargetMessage(void* message);
    void RegisterHandler_PerformSecondaryActionOnTargetMessage();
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

extern int DAT_00B1650C;

// FUNCTION: 0x00713640
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage() {
    SecondaryActionHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage;
        SecondaryActionHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SecondaryActionHandler* p = (SecondaryActionHandler*)mem;
        p->vptr = &DAT_00B1650C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard = PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &PerformSecondaryActionOnTargetMessage::s_classInfo, h);
}
