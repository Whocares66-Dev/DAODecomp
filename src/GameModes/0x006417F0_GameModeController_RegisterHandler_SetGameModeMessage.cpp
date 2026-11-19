// Candidate for 0x006417F0 GameModeController::RegisterHandler_SetGameModeMessage.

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
class MessageReceiverStub {
public:
    virtual ~MessageReceiverStub();
};
class ObserverStub {
public:
    virtual ~ObserverStub();
};
}

class SetGameModeMessage {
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

class GameModeController : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    bool HandleMessage_SetGameModeMessage(int* msg);
    static void* StaticClassInfo();
    void RegisterHandler_SetGameModeMessage();
};

class GUIMessageHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(int*);
};

extern int DAT_00B0660C;

// FUNCTION: 0x006417F0
void GameModeController::RegisterHandler_SetGameModeMessage() {
    GUIMessageHandler* h = (GUIMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = &DAT_00B0660C;
        h->fn = &GameModeController::HandleMessage_SetGameModeMessage;
    } else {
        h = 0;
    }
    if ((SetGameModeMessage::GetType::s_guard & 1) == 0) {
        SetGameModeMessage::GetType::s_guard = SetGameModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetGameModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &SetGameModeMessage::s_classInfo, h);
}
