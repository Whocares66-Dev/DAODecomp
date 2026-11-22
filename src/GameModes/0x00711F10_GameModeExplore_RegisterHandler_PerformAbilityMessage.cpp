// Candidate for 0x00711F10 GameModeExplore::RegisterHandler_PerformAbilityMessage.

// The registry's legacy Send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Expose the named initialization guards without changing object layout or
// the virtual declarations in the verified header.
#define s_classInfo s_classInfo; struct GetType { static int s_guard; }
#include "PerformAbilityMessage.h"
#undef s_classInfo

void* operator_new(unsigned int size);
typedef Messages::ClassInfo ClassInfo;

#define PerformAbilityMessage_GetType_guard PerformAbilityMessage::GetType::s_guard
#define GameMessage_GetType_guard Messages::GameMessage::GetType::s_guard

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
    void* mem = operator_new(0x10);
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
    if ((PerformAbilityMessage_GetType_guard & 1) == 0) {
        PerformAbilityMessage_GetType_guard = PerformAbilityMessage_GetType_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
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
