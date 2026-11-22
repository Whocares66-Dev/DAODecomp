// Candidate for 0x006407B0 GameModeController::RegisterHandler_UserTogglePauseMessage.

#include "UserTogglePauseMessage.h"
// The registry header's unrelated send facade conflicts with namespace Messages.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages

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
extern int DAT_00C34678;
extern int DAT_00C1D264;

// FUNCTION: 0x006407B0
void GameModeController::RegisterHandler_UserTogglePauseMessage() {
    UserTogglePauseHandler* h = (UserTogglePauseHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = DAT_00B06648;
        h->fn = &GameModeController::HandleMessage_UserTogglePauseMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C34678 & 1) == 0) {
        DAT_00C34678 = DAT_00C34678 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UserTogglePauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    typedef void (MessageRegistry::*RegisterThunk)(void*, void*);
    (((MessageRegistry*)this)->*(RegisterThunk)&MessageRegistry::Register)(GameModeController::StaticClassInfo(&UserTogglePauseMessage::s_classInfo), h);
}
