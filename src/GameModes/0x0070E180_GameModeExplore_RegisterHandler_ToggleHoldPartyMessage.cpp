// Candidate for 0x0070E180 GameModeExplore::RegisterHandler_ToggleHoldPartyMessage.

// The registry's legacy send facade is a class, not the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Expose the otherwise omitted GameMessage local-static guard.  This adds
// only a nested type/static declaration; the verified instance layout is unchanged.
#define DAOH_CI_0 s_classInfo
#define DAOH_CI_1 s_classInfo; struct GetType { static int s_guard; }
#define DAOH_CI_2 s_classInfo
#define DAOH_CI_CAT_I(a,b) a##b
#define DAOH_CI_CAT(a,b) DAOH_CI_CAT_I(a,b)
#define s_classInfo DAOH_CI_CAT(DAOH_CI_, __COUNTER__)
#include "ToggleHoldPartyMessage.h"
#undef s_classInfo
#undef DAOH_CI_CAT
#undef DAOH_CI_CAT_I
#undef DAOH_CI_2
#undef DAOH_CI_1
#undef DAOH_CI_0

void* operator_new(unsigned int size);

#define GameMessage_GetType_guard Messages::GameMessage::GetType::s_guard

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

class ForwardHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B165E4;

// FUNCTION: 0x0070E180
void GameModeExplore::RegisterHandler_ToggleHoldPartyMessage() {
    ForwardHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::ForwardMessageToParty;
        ForwardHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        ForwardHandler* p = (ForwardHandler*)mem;
        p->vptr = &DAT_00B165E4;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0) {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleHoldPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&ToggleHoldPartyMessage::s_classInfo, (unsigned int)h);
}
