// Candidate for 0x0070E570 GameModeExplore::RegisterHandler_ActivateLinearTargetModeMessage.

// The registry header's legacy Send facade shares a name with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Forward-declare the nested type metadata alongside each class-info record.
// The header defines the derived GetType record but omits the base guard.
#define s_classInfo s_classInfo; struct GetType
#include "ActivateLinearTargetModeMessage.h"
#undef s_classInfo

struct Messages::GameMessage::GetType {
    static int s_guard;
};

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

class LinearTargetHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16644;

// FUNCTION: 0x0070E570
void GameModeExplore::RegisterHandler_ActivateLinearTargetModeMessage() {
    LinearTargetHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage;
        LinearTargetHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        LinearTargetHandler* p = (LinearTargetHandler*)mem;
        p->vptr = &DAT_00B16644;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ActivateLinearTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateLinearTargetModeMessage::GetType::s_guard = ActivateLinearTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ActivateLinearTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&ActivateLinearTargetModeMessage::s_classInfo, (unsigned int)h);
}
