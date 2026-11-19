// Candidate for 0x006407B0 GameModeController::RegisterHandler_UserTogglePauseMessage.

namespace Messages {
class Message {
public:
    static int s_classInfo[8];
};
class GameMessage {
public:
    static int s_classInfo[8];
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

class UserTogglePauseMessage {
public:
    static int s_classInfo[8];
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* ci, void* handler);
};

void* operator_new(unsigned int size);

// Two bases: member function pointers of this class are 8 bytes (code + adjustor), as in the original.
class GameModeController : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    bool HandleMessage_UserTogglePauseMessage(void* msg);
    static void* __stdcall StaticClassInfo(void* ci);
    void RegisterHandler_UserTogglePauseMessage();
};

class UserTogglePauseHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(void*);
};

extern int DAT_00B06648[];

// FUNCTION: 0x006407B0
void GameModeController::RegisterHandler_UserTogglePauseMessage() {
    UserTogglePauseHandler* h = (UserTogglePauseHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = DAT_00B06648;
        h->fn = &GameModeController::HandleMessage_UserTogglePauseMessage;
    } else {
        h = 0;
    }
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0) {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo[1] = (int)&Messages::Message::s_classInfo;
        }
        UserTogglePauseMessage::s_classInfo[1] = (int)&Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(UserTogglePauseMessage::s_classInfo), h);
}
