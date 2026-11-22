// Candidate for 0x00713490 GameModeExplore::RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage.

// The registry's legacy Messages utility is distinct from the message namespace.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
using RegistryDeclarations::MessageRegistry;
// Supply the function-local type guard omitted from the base message header.
// Only the second class-info declaration belongs to GameMessage. Static
// declarations do not change the verified object layouts.
#define ADOPT_INFO_0 s_classInfo
#define ADOPT_INFO_1 s_classInfo; struct GetType { static int s_guard; }
#define ADOPT_INFO_2 s_classInfo
#define ADOPT_INFO_SELECT_(n) ADOPT_INFO_##n
#define ADOPT_INFO_SELECT(n) ADOPT_INFO_SELECT_(n)
#define s_classInfo ADOPT_INFO_SELECT(__COUNTER__)
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#undef s_classInfo
#undef ADOPT_INFO_SELECT
#undef ADOPT_INFO_SELECT_
#undef ADOPT_INFO_0
#undef ADOPT_INFO_1
#undef ADOPT_INFO_2
void* operator_new(unsigned int size);

typedef Messages::ClassInfo ClassInfo;

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class PrimaryActionHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164A0;

// FUNCTION: 0x00713490
void GameModeExplore::RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage()
{
    PrimaryActionHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage;
        PrimaryActionHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PrimaryActionHandler* p = (PrimaryActionHandler*)mem;
        p->vptr = &DAT_00B164A0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard = PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}
