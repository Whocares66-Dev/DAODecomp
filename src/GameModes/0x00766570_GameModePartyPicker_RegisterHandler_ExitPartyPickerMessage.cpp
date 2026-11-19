// Candidate for 0x00766570 GameModePartyPicker::RegisterHandler_ExitPartyPickerMessage.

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

struct ExitPartyPickerMessage {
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

class GameModePartyPicker {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_ExitPartyPickerMessage(void* msg);
    void RegisterHandler_ExitPartyPickerMessage();
};

class PanCameraHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1D1D0;

// FUNCTION: 0x00766570
void GameModePartyPicker::RegisterHandler_ExitPartyPickerMessage() {
    PanCameraHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_ExitPartyPickerMessage;
        PanCameraHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PanCameraHandler* p = (PanCameraHandler*)mem;
        p->vptr = &DAT_00B1D1D0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ExitPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ExitPartyPickerMessage::GetType::s_guard = ExitPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePartyPicker::GetClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::GetClassInfo::s_guard = GameModePartyPicker::GetClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModePartyPicker::s_classInfo, &ExitPartyPickerMessage::s_classInfo, h);
}
