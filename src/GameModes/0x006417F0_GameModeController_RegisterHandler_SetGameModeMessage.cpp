// Candidate for 0x006417F0 GameModeController::RegisterHandler_SetGameModeMessage.

#include "MessageRegistry.h"
// Isolate the message namespace from the registry's legacy Messages class.
namespace MessageDeclarations {
#include "SetGameModeMessage.h"
}
using MessageDeclarations::SetGameModeMessage;

// The GameMessage initialization guard is absent from the public header.
namespace GuardDeclarations {
namespace Messages {
namespace GameMessage {
struct GetType { static unsigned int s_guard; };
}
}
}
namespace MessageDeclarations {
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
}

void* operator_new(unsigned int size);

class GameModeController : public MessageDeclarations::Messages::MessageReceiverStub, public MessageDeclarations::Messages::ObserverStub {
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
        if ((GuardDeclarations::Messages::GameMessage::GetType::s_guard & 1) == 0) {
            GuardDeclarations::Messages::GameMessage::GetType::s_guard = GuardDeclarations::Messages::GameMessage::GetType::s_guard | 1;
            MessageDeclarations::Messages::GameMessage::s_classInfo.parent = &MessageDeclarations::Messages::Message::s_classInfo;
        }
        SetGameModeMessage::s_classInfo.parent = &MessageDeclarations::Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&SetGameModeMessage::s_classInfo, (unsigned int)h);
}
