// Candidate for 0x00710AD0 GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage.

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

struct SelectPreviousUsableObjectMessage {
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

struct GameModeExploreClassInfo {
    int id;
    ClassInfo* parent;
};

class GameModeExplore {
public:
    static GameModeExploreClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_SelectPreviousUsableObjectMessage(void* message);
    void RegisterHandler_SelectPreviousUsableObjectMessage();
};

class MemberHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1653C;

// FUNCTION: 0x00710AD0
void GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage()
{
    MemberHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage;
        MemberHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MemberHandler* p = (MemberHandler*)mem;
        p->vptr = &DAT_00B1653C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &SelectPreviousUsableObjectMessage::s_classInfo, h);
}
