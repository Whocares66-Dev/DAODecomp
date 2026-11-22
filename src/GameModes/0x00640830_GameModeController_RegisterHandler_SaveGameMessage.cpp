// Candidate for 0x00640830 GameModeController::RegisterHandler_SaveGameMessage.

#include "SaveGameMessage.h"  // verified class header (tools/adopt.py)
// The registry header's legacy Send facade shares a name with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

class GameModeController {
public:
    bool HandleMessage_LoadGameMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_SaveGameMessage();
    char pad0[0xd8 - 4];
};

class SaveGameHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B06654;

// FUNCTION: 0x00640830
void GameModeController::RegisterHandler_SaveGameMessage() {
    SaveGameHandler* h = (SaveGameHandler*)operator_new(0x10);
    if (h != 0) {
        bool (GameModeController::*pm)(void*) = &GameModeController::HandleMessage_LoadGameMessage;
        SaveGameHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        h->vptr = &DAT_00B06654;
        h->target = v;
    } else {
        h = 0;
    }
    if ((SaveGameMessage::GetType::s_guard & 1) == 0) {
        SaveGameMessage::GetType::s_guard = SaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&SaveGameMessage::s_classInfo, (unsigned int)h);
}
