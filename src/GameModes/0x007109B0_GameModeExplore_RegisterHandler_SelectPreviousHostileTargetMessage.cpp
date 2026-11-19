// Candidate for 0x007109B0 GameModeExplore::RegisterHandler_SelectPreviousHostileTargetMessage.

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

struct SelectPreviousHostileTargetMessage {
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
    bool HandleMessage_SelectPreviousHostileTargetMessage(SelectPreviousHostileTargetMessage* message);
    void RegisterHandler_SelectPreviousHostileTargetMessage();
};

class FocusCameraHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16524;

// FUNCTION: 0x007109B0
void GameModeExplore::RegisterHandler_SelectPreviousHostileTargetMessage() {
    FocusCameraHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(SelectPreviousHostileTargetMessage*) = &GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage;
        FocusCameraHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        FocusCameraHandler* p = (FocusCameraHandler*)mem;
        p->vptr = &DAT_00B16524;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &SelectPreviousHostileTargetMessage::s_classInfo, h);
}
