// Candidate for 0x0068F1F0 GameModeDialog::RegisterHandler_SkipDialogMessage.

// The registry header's legacy Messages class conflicts with the message namespace.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
using RegistryDeclarations::MessageRegistry;
#include "SkipDialogMessage.h"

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

class GameMode {
public:
    static void* StaticClassInfo();
};

void* operator_new(unsigned int size);

class GameModeDialog : public Messages::MessageReceiverStub, public Messages::ObserverStub {
public:
    static int s_classInfo[8];
    bool HandleMessage_SkipDialogMessage(void* msg);
    void RegisterHandler_SkipDialogMessage();
};

class SkipDialogMessageHandler {
public:
    int* vptr;
    int pad4;
    bool (GameModeDialog::*fn)(void*);
};

extern unsigned int DAT_00C34DDC;
extern unsigned int DAT_00C1D264;
extern unsigned int DAT_00C34DE4;
extern int DAT_00B0E468;

// FUNCTION: 0x0068F1F0
void GameModeDialog::RegisterHandler_SkipDialogMessage() {
    SkipDialogMessageHandler* h;
    SkipDialogMessageHandler* p = (SkipDialogMessageHandler*)operator_new(0x10);
    if (p != 0) {
        p->vptr = &DAT_00B0E468;
        p->fn = &GameModeDialog::HandleMessage_SkipDialogMessage;
        h = p;
    } else {
        h = 0;
    }
    if ((DAT_00C34DDC & 1) == 0) {
        DAT_00C34DDC = DAT_00C34DDC | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipDialogMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00C34DE4 & 1) == 0) {
        DAT_00C34DE4 = DAT_00C34DE4 | 1;
        GameModeDialog::s_classInfo[1] = (int)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeDialog::s_classInfo, (unsigned int*)&SkipDialogMessage::s_classInfo, (unsigned int)h);
}
