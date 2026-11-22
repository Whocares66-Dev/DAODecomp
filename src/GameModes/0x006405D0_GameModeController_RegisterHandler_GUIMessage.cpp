// Candidate for 0x006405D0 GameModeController::RegisterHandler_GUIMessage.

#include "MessageRegistry.h"

namespace MessageStubs {
class MessageReceiverStub {
public:
    virtual ~MessageReceiverStub();
};
class ObserverStub {
public:
    virtual ~ObserverStub();
};
}

namespace GUI {
class GUIMessage {
public:
    static int s_classInfo[8];
};
}

void* operator_new(unsigned int size);

// Two bases: member function pointers of this class are 8 bytes (code + adjustor), as in the original.
class GameModeController : public MessageStubs::MessageReceiverStub, public MessageStubs::ObserverStub {
public:
    bool HandleMessage_GUIMessage(void* msg);
    static unsigned int* StaticClassInfo();
    void RegisterHandler_GUIMessage();
};

class GUIMessageHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeController::*fn)(void*);
};

extern unsigned int DAT_00C313B8;
extern int DAT_00B06600;

// FUNCTION: 0x006405D0
void GameModeController::RegisterHandler_GUIMessage() {
    GUIMessageHandler* h = (GUIMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->vptr = &DAT_00B06600;
        h->fn = &GameModeController::HandleMessage_GUIMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C313B8 & 1) == 0) {
        DAT_00C313B8 = DAT_00C313B8 | 1;
        // Address of Messages::Message::s_classInfo (metadata, not the Message interface).
        GUI::GUIMessage::s_classInfo[1] = (int)0x00BF0C2C;
    }
    ((MessageRegistry*)this)->Register(GameModeController::StaticClassInfo(), (unsigned int*)GUI::GUIMessage::s_classInfo, (unsigned int)h);
}
