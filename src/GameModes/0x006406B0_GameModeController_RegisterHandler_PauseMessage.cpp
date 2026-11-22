// Candidate for 0x006406B0 GameModeController::RegisterHandler_PauseMessage.

// The registry header's unrelated Send facade collides with the message namespace.
#define Messages MessageSendFacade
#include "MessageRegistry.h"
#undef Messages
#include "PauseMessage.h"

namespace Messages {
class MessageReceiverStub {
public:
    virtual ~MessageReceiverStub();
};
class ObserverStub {
public:
    virtual ~ObserverStub();
};
}

void* operator_new(unsigned int size);

class GameModeController : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    bool HandleMessage_PauseMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_PauseMessage();
};

class PauseMessageHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(void*);
};

extern unsigned int DAT_00C34670;
extern unsigned int DAT_00C1D264;
extern int DAT_00B06630;

// FUNCTION: 0x006406B0
void GameModeController::RegisterHandler_PauseMessage() {
    PauseMessageHandler* h = (PauseMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = &DAT_00B06630;
        h->fn = &GameModeController::HandleMessage_PauseMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C34670 & 1) == 0) {
        DAT_00C34670 = DAT_00C34670 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&PauseMessage::s_classInfo, (unsigned int)h);
}
