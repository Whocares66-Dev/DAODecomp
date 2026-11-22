// The registry's legacy Send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Expose the out-of-line GetType local-static guard without changing
// the virtual declaration or adding any object storage.
#define GetType GetType(); struct GetType { static int s_guard; }; typedef void* GetTypeSignature
#include "PerformAbilityOnSelectedTargetMessage.h"
#undef GetType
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

// Storage for the concrete member-function adapter (base plus target payload).
struct AbilityHandlerStorage {
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164DC;

// FUNCTION: 0x007120C0
void GameModeExplore::RegisterHandler_PerformAbilityOnSelectedTargetMessage() {
    AbilityHandlerStorage* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage;
        AbilityHandlerStorage::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        AbilityHandlerStorage* p = (AbilityHandlerStorage*)mem;
        p->vptr = &DAT_00B164DC;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard = PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnSelectedTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformAbilityOnSelectedTargetMessage::s_classInfo, (unsigned int)h);
}
