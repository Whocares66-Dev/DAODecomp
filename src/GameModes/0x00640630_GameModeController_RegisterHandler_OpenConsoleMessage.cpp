// Candidate for 0x00640630 GameModeController::RegisterHandler_OpenConsoleMessage.

// The registry's legacy Send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Supply the omitted GameMessage lazy-type guard at its declaration. The
// other two class-info declarations remain unchanged.
#define CLASSINFO_0 s_classInfo
#define CLASSINFO_1 s_classInfo; struct GetType { static unsigned int s_guard; }
#define CLASSINFO_2 s_classInfo
#define CLASSINFO_SELECT_INNER(n) CLASSINFO_##n
#define CLASSINFO_SELECT(n) CLASSINFO_SELECT_INNER(n)
#define s_classInfo CLASSINFO_SELECT(__COUNTER__)
#include "OpenConsoleMessage.h"
#undef s_classInfo
#undef CLASSINFO_SELECT
#undef CLASSINFO_SELECT_INNER
#undef CLASSINFO_2
#undef CLASSINFO_1
#undef CLASSINFO_0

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
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&OpenConsoleMessage::s_classInfo, (unsigned int)h);
}
