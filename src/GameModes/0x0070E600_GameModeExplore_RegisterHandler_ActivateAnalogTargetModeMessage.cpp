// Candidate for 0x0070E600 GameModeExplore::RegisterHandler_ActivateAnalogTargetModeMessage.

#include "ActivateAnalogTargetModeMessage.h"  // verified class header (tools/adopt.py)
// The registry's legacy send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {



}



class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfo
#include <GameModeExplore.h>

class AnalogTargetHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B16650;

// FUNCTION: 0x0070E600
void GameModeExplore::RegisterHandler_ActivateAnalogTargetModeMessage() {
    AnalogTargetHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        AnalogTargetHandler::Target v;
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        AnalogTargetHandler* p = (AnalogTargetHandler*)mem;
        p->vptr = &DAT_00B16650;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ActivateAnalogTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&ActivateAnalogTargetModeMessage::s_classInfo, (unsigned int)h);
}
