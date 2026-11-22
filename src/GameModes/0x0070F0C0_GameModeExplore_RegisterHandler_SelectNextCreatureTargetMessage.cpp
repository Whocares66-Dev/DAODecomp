// Candidate for 0x0070F0C0 GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage.

// The registry header's legacy sender class is not the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "SelectNextCreatureTargetMessage.h"

void* operator_new(unsigned int size);

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

// Function-local type initialization guards, separate from the message layout.
extern int DAT_00C360D8;
extern int DAT_00C1D264;
#define SelectNextCreatureTargetMessage_GetType_guard DAT_00C360D8
#define GameMessage_GetType_guard DAT_00C1D264

class SelectNextCreatureHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16548;

// FUNCTION: 0x0070F0C0
void GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage() {
    SelectNextCreatureHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage;
        SelectNextCreatureHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SelectNextCreatureHandler* p = (SelectNextCreatureHandler*)mem;
        p->vptr = &DAT_00B16548;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectNextCreatureTargetMessage_GetType_guard & 1) == 0) {
        SelectNextCreatureTargetMessage_GetType_guard = SelectNextCreatureTargetMessage_GetType_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectNextCreatureTargetMessage::s_classInfo, (unsigned int)h);
}
