struct ClassInfoRecord {
    int classId;
    ClassInfoRecord* parent;
};

namespace Messages {
class Message {
public:
    static ClassInfoRecord s_classInfo;
};
class GameMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
}

class HideAllFloatiesMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};

void* operator_new(unsigned int size);

extern int DAT_00B1656C;

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeExplore : public GameMode {
public:
    bool HandleMessage_HideAllFloatiesMessage(void* message);
    void RegisterHandler_HideAllFloatiesMessage();
    static ClassInfoRecord s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

class HideAllFloatiesHandler {
public:
    struct Target {
        bool (GameModeExplore::*fn)(void*);
        int adj;
    };
    int* vptr;
    int pad4;
    Target target;
};

// FUNCTION: 0x0070DC70
void GameModeExplore::RegisterHandler_HideAllFloatiesMessage() {
    HideAllFloatiesHandler* p = (HideAllFloatiesHandler*)operator_new(0x10);
    HideAllFloatiesHandler* h;
    if (p != 0) {
        HideAllFloatiesHandler::Target v;
        v.fn = &GameModeExplore::HandleMessage_HideAllFloatiesMessage;
        v.adj = 0;
        p->vptr = &DAT_00B1656C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfoRecord*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &HideAllFloatiesMessage::s_classInfo, h);
}
