// Candidate for 0x00640630 GameModeController::RegisterHandler_OpenConsoleMessage.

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

class OpenConsoleMessage {
public:
    static ClassInfoRecord s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

void* operator_new(unsigned int size);

class GameModeController : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    bool HandleMessage_OpenConsoleMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_OpenConsoleMessage();
};

class OpenConsoleHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(void*);
};

extern int DAT_00B06624;

// FUNCTION: 0x00640630
void GameModeController::RegisterHandler_OpenConsoleMessage() {
    OpenConsoleHandler* h = (OpenConsoleHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = &DAT_00B06624;
        h->fn = &GameModeController::HandleMessage_OpenConsoleMessage;
    } else {
        h = 0;
    }
    if ((OpenConsoleMessage::GetType::s_guard & 1) == 0) {
        OpenConsoleMessage::GetType::s_guard = OpenConsoleMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        OpenConsoleMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &OpenConsoleMessage::s_classInfo, h);
}
