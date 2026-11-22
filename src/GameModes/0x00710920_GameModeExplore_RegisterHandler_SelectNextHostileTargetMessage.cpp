// Candidate for 0x00710920 GameModeExplore::RegisterHandler_SelectNextHostileTargetMessage.

// The registry's legacy send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "SelectNextHostileTargetMessage.h"
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

// Function-local guard not exposed by the GameMessage declaration.
extern unsigned int DAT_00C1D264;
#define gameMessageGetTypeGuard DAT_00C1D264

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class HostileTargetHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16518;

// FUNCTION: 0x00710920
void GameModeExplore::RegisterHandler_SelectNextHostileTargetMessage() {
    HostileTargetHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectNextHostileTargetMessage;
        HostileTargetHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        HostileTargetHandler* p = (HostileTargetHandler*)mem;
        p->vptr = &DAT_00B16518;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
        if ((gameMessageGetTypeGuard & 1) == 0) {
            gameMessageGetTypeGuard = gameMessageGetTypeGuard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectNextHostileTargetMessage::s_classInfo, (unsigned int)h);
}
