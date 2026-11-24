// Candidate for 0x00711F10 GameModeExplore::RegisterHandler_PerformAbilityMessage.

#include "MessageRegistry.h"
// Expose the named initialization guards without changing object layout or
// the virtual declarations in the verified header.
#include "PerformAbilityMessage.h"

typedef Messages::ClassInfo ClassInfo;


class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class PerformAbilityHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164B8;

// FUNCTION: 0x00711F10
void GameModeExplore::RegisterHandler_PerformAbilityMessage() {
    PerformAbilityHandler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformAbilityMessage;
        PerformAbilityHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PerformAbilityHandler* p = (PerformAbilityHandler*)mem;
        p->vptr = &DAT_00B164B8;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformAbilityMessage::s_classInfo, (unsigned int)h);
}
