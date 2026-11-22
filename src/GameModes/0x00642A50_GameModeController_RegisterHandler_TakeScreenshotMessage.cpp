#include "TakeScreenshotMessage.h"  // verified class header (tools/adopt.py)
// The registry header's unrelated Send facade conflicts with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

extern int DAT_00B06618;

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

// Two bases: member function pointers of this class are 8 bytes (code + adjustor), as in the original.
class GameModeController : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    bool HandleMessage_TakeScreenshotMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_TakeScreenshotMessage();
};

class TSHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(void*);
};

// FUNCTION: 0x00642A50
void GameModeController::RegisterHandler_TakeScreenshotMessage() {
    TSHandler* h = (TSHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = &DAT_00B06618;
        h->fn = &GameModeController::HandleMessage_TakeScreenshotMessage;
    } else {
        h = 0;
    }
    if ((TakeScreenshotMessage::GetType::s_guard & 1) == 0) {
        TakeScreenshotMessage::GetType::s_guard = TakeScreenshotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        TakeScreenshotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&TakeScreenshotMessage::s_classInfo, (unsigned int)h);
}
