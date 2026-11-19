// Candidate for 0x00640730 GameModeController::RegisterHandler_UnpauseMessage.

namespace Messages {
class Message {
public:
    static int s_classInfo[8];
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

namespace Messages {
class GameMessage {
public:
    static int s_classInfo[8];
};
}

class UnpauseMessage {
public:
    static int s_classInfo[8];
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

void* operator_new(unsigned int size);

class GameModeController : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    bool HandleMessage_UnpauseMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_UnpauseMessage();
};

class UnpauseMessageHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(void*);
};

extern unsigned int DAT_00C34674;
extern unsigned int DAT_00C1D264;
extern int DAT_00B0663C;

// FUNCTION: 0x00640730
void GameModeController::RegisterHandler_UnpauseMessage() {
    UnpauseMessageHandler* h = (UnpauseMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = &DAT_00B0663C;
        h->fn = &GameModeController::HandleMessage_UnpauseMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C34674 & 1) == 0) {
        DAT_00C34674 = DAT_00C34674 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo[1] = (int)&Messages::Message::s_classInfo;
        }
        UnpauseMessage::s_classInfo[1] = (int)&Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), &UnpauseMessage::s_classInfo, h);
}
