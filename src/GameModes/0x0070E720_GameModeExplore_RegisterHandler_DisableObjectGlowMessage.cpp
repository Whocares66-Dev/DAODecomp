// Candidate for 0x0070E720 GameModeExplore::RegisterHandler_DisableObjectGlowMessage.

// The registry header's legacy Send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "DisableObjectGlowMessage.h"

void* operator_new(unsigned int size);

// Function-local GetType guards, not exposed by the message declarations.
extern int DAT_00C36128;
extern int DAT_00C1D264;
#define DisableObjectGlowMessage_GetType_guard DAT_00C36128
#define GameMessage_GetType_guard DAT_00C1D264

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GameModeExplore.h>

class DisableGlowHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16668;

// FUNCTION: 0x0070E720
void GameModeExplore::RegisterHandler_DisableObjectGlowMessage() {
    DisableGlowHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_DisableObjectGlowMessage;
        DisableGlowHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        DisableGlowHandler* p = (DisableGlowHandler*)mem;
        p->vptr = &DAT_00B16668;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((DisableObjectGlowMessage_GetType_guard & 1) == 0) {
        DisableObjectGlowMessage_GetType_guard = DisableObjectGlowMessage_GetType_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&DisableObjectGlowMessage::s_classInfo, (unsigned int)h);
}
