// Candidate for 0x00713520 GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage.

// The registry's legacy Send facade is unrelated to the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"
void* operator_new(unsigned int size);

typedef Messages::ClassInfo ClassInfo;

// GameMessage's GetType local-static guard is not exposed by its header.
// Messages::GameMessage::GetType::s_guard
extern int DAT_00C1D264;
#define GameMessageTypeGuard DAT_00C1D264

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class SecondaryActionHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164AC;

// FUNCTION: 0x00713520
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage() {
    SecondaryActionHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage;
        SecondaryActionHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        SecondaryActionHandler* p = (SecondaryActionHandler*)mem;
        p->vptr = &DAT_00B164AC;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard = PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((GameMessageTypeGuard & 1) == 0) {
            GameMessageTypeGuard = GameMessageTypeGuard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}
