// Candidate for 0x0070E330 GameModeExplore::RegisterHandler_CenterOnMainPartyMemberMessage.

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

struct CenterOnMainPartyMemberMessage {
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
    bool HandleMessage_CenterOnMainPartyMemberMessage(void* message);
    void RegisterHandler_CenterOnMainPartyMemberMessage();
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

extern int DAT_00B16614;

// FUNCTION: 0x0070E330
void GameModeExplore::RegisterHandler_CenterOnMainPartyMemberMessage() {
    CenterOnHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage;
        CenterOnHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        CenterOnHandler* p = (CenterOnHandler*)mem;
        p->vptr = &DAT_00B16614;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((CenterOnMainPartyMemberMessage::GetType::s_guard & 1) == 0) {
        CenterOnMainPartyMemberMessage::GetType::s_guard = CenterOnMainPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnMainPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &CenterOnMainPartyMemberMessage::s_classInfo, h);
}
