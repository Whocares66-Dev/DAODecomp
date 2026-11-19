// Candidate for 0x00718B80 GameModeGUI::RegisterHandler_PerformAbilityMessage.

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

struct PerformAbilityMessage {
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

class GameModeGUI {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_PerformAbilityMessage(void* message);
    void RegisterHandler_PerformAbilityMessage();
};

class PerformAbilityHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B171F0;

// FUNCTION: 0x00718B80
void GameModeGUI::RegisterHandler_PerformAbilityMessage() {
    PerformAbilityHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeGUI::*pm)(void*) = &GameModeGUI::HandleMessage_PerformAbilityMessage;
        PerformAbilityHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PerformAbilityHandler* p = (PerformAbilityHandler*)mem;
        p->vptr = &DAT_00B171F0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard = GameModeGUI::GetClassInfo::s_guard | 1;
        GameModeGUI::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeGUI::s_classInfo, &PerformAbilityMessage::s_classInfo, h);
}
