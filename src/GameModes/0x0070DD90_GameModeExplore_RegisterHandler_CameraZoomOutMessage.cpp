void* operator_new(unsigned int size);

struct GameModeClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    static GameModeClassInfo s_classInfo;
};
class GameMessage {
public:
    static GameModeClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};
}

class CameraZoomOutMessage {
public:
    static GameModeClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeExplore {
public:
    static GameModeClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_CameraZoomOutMessage(void* message);
    void RegisterHandler_CameraZoomOutMessage();
};

class CameraZoomOutHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        bool (GameModeExplore::*fn)(void*);
        int adj;
    } target;
};

extern int DAT_00B16584;

// FUNCTION: 0x0070DD90
void GameModeExplore::RegisterHandler_CameraZoomOutMessage() {
    CameraZoomOutHandler* h = (CameraZoomOutHandler*)operator_new(0x10);
    CameraZoomOutHandler* result;
    if (h != 0) {
        h->vptr = &DAT_00B16584;
        CameraZoomOutHandler::Target v;
        v.fn = &GameModeExplore::HandleMessage_CameraZoomOutMessage;
        v.adj = 0;
        h->target = v;
        result = h;
    } else {
        result = 0;
    }
    h = result;
    if ((CameraZoomOutMessage::GetType::s_guard & 1) == 0) {
        CameraZoomOutMessage::GetType::s_guard = CameraZoomOutMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomOutMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    {
        if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
            GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
            GameModeExplore::s_classInfo.parent = GameMode::StaticClassInfo();
        }
    }
    ((MessageRegistry*)this)->Register(&GameModeExplore::s_classInfo, &CameraZoomOutMessage::s_classInfo, h);
}
