// Candidate for 0x0070E690 GameModeExplore::RegisterHandler_EnableObjectGlowMessage.

// The registry's legacy Send facade is a class, not the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Supply the omitted function-local-static guard declaration on GameMessage.
// The three class-info declarations belong to Message, GameMessage and
// EnableObjectGlowMessage respectively. This adds no object storage or vslots.
#define DAOH_INFO_0 s_classInfo
#define DAOH_INFO_1 s_classInfo; struct GetType { static int s_guard; }
#define DAOH_INFO_2 s_classInfo
#define DAOH_INFO_SELECT_I(n) DAOH_INFO_##n
#define DAOH_INFO_SELECT(n) DAOH_INFO_SELECT_I(n)
#define s_classInfo DAOH_INFO_SELECT(__COUNTER__)
#include "EnableObjectGlowMessage.h"
#undef s_classInfo
#undef DAOH_INFO_SELECT
#undef DAOH_INFO_SELECT_I
#undef DAOH_INFO_0
#undef DAOH_INFO_1
#undef DAOH_INFO_2
void* operator_new(unsigned int size);

typedef Messages::ClassInfo ClassInfo;

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class EnableObjectGlowHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1665C;

// FUNCTION: 0x0070E690
void GameModeExplore::RegisterHandler_EnableObjectGlowMessage() {
    EnableObjectGlowHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_EnableObjectGlowMessage;
        EnableObjectGlowHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        EnableObjectGlowHandler* p = (EnableObjectGlowHandler*)mem;
        p->vptr = &DAT_00B1665C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((EnableObjectGlowMessage::GetType::s_guard & 1) == 0) {
        EnableObjectGlowMessage::GetType::s_guard = EnableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&EnableObjectGlowMessage::s_classInfo, (unsigned int)h);
}
