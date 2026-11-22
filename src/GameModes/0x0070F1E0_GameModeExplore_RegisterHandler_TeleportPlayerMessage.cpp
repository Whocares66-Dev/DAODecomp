// Candidate for 0x0070F1E0 GameModeExplore::RegisterHandler_TeleportPlayerMessage.

// Supply the legacy type-initialization guard omitted from GameMessage's
// declaration. This adds only a nested type, not object storage or virtuals.
#define DAOH_JOIN_I(a, b) a##b
#define DAOH_JOIN(a, b) DAOH_JOIN_I(a, b)
#define DAOH_TYPEINFO_0 s_classInfo
#define DAOH_TYPEINFO_1 s_classInfo; struct GetType { static int s_guard; }
#define DAOH_TYPEINFO_2 s_classInfo
#define s_classInfo DAOH_JOIN(DAOH_TYPEINFO_, __COUNTER__)
#include "TeleportPlayerMessage.h"
#undef s_classInfo
#undef DAOH_TYPEINFO_2
#undef DAOH_TYPEINFO_1
#undef DAOH_TYPEINFO_0
#undef DAOH_JOIN
#undef DAOH_JOIN_I
// The registry's send facade is unrelated to the Messages namespace.
#define Messages MessageSendFacade
#include "MessageRegistry.h"
#undef Messages

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

#define g_gameMessageGetTypeGuard Messages::GameMessage::GetType::s_guard

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class TeleportPlayerHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B165C0;

// FUNCTION: 0x0070F1E0
void GameModeExplore::RegisterHandler_TeleportPlayerMessage() {
    TeleportPlayerHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_TeleportPlayerMessage;
        TeleportPlayerHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        TeleportPlayerHandler* p = (TeleportPlayerHandler*)mem;
        p->vptr = &DAT_00B165C0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((TeleportPlayerMessage::GetType::s_guard & 1) == 0) {
        TeleportPlayerMessage::GetType::s_guard = TeleportPlayerMessage::GetType::s_guard | 1;
        if ((g_gameMessageGetTypeGuard & 1) == 0) {
            g_gameMessageGetTypeGuard = g_gameMessageGetTypeGuard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        TeleportPlayerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&TeleportPlayerMessage::s_classInfo, (unsigned int)h);
}
