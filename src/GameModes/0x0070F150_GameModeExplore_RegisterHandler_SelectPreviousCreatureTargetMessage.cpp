// Candidate for 0x0070F150 GameModeExplore::RegisterHandler_SelectPreviousCreatureTargetMessage.

#include "SelectPreviousCreatureTargetMessage.h"  // verified class header (tools/adopt.py)
// The registry's legacy Send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class SelectPreviousHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16554;

// FUNCTION: 0x0070F150
void GameModeExplore::RegisterHandler_SelectPreviousCreatureTargetMessage() {
    SelectPreviousHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage;
        SelectPreviousHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SelectPreviousHandler* p = (SelectPreviousHandler*)mem;
        p->vptr = &DAT_00B16554;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectPreviousCreatureTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCreatureTargetMessage::GetType::s_guard = SelectPreviousCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectPreviousCreatureTargetMessage::s_classInfo, (unsigned int)h);
}
