// The registry's legacy Send facade shares its name with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "PerformUseObjectMessage.h"

void* operator_new(unsigned int size);
typedef Messages::ClassInfo ClassInfo;

// Function-local type-initialization guards (not members of the header classes).
extern int DAT_00C360E0;
extern int DAT_00C1D264;
#define PerformUseObjectMessage_GetType_guard DAT_00C360E0
#define GameMessage_GetType_guard DAT_00C1D264

struct UseObjectMessage {
    int unk0;
    int unk4;
    int unk8;
    unsigned short unkC;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class PerformUseObjectHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B164E8;

// FUNCTION: 0x0070DB50
void GameModeExplore::RegisterHandler_PerformUseObjectMessage() {
    PerformUseObjectHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(UseObjectMessage*) = &GameModeExplore::HandleMessage_PerformUseObjectMessage;
        PerformUseObjectHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PerformUseObjectHandler* p = (PerformUseObjectHandler*)mem;
        p->vptr = &DAT_00B164E8;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((PerformUseObjectMessage_GetType_guard & 1) == 0) {
        PerformUseObjectMessage_GetType_guard = PerformUseObjectMessage_GetType_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformUseObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&PerformUseObjectMessage::s_classInfo, (unsigned int)h);
}
