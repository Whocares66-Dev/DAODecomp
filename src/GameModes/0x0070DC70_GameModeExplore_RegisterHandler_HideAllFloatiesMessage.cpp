#include "HideAllFloatiesMessage.h"  // verified class header (tools/adopt.py)
// The registry's send facade and the message namespace share a legacy name.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
struct ClassInfoRecord {
    int classId;
    ClassInfoRecord* parent;
};

void* operator_new(unsigned int size);

extern int DAT_00B1656C;

class GameMode {
public:
    static void* StaticClassInfo();
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo ClassInfoRecord
#include <GameModeExplore.h>

class HideAllFloatiesHandler {
public:
    struct Target {
        bool (GameModeExplore::*fn)(void*);
        int adj;
    };
    int* vptr;
    int pad4;
    Target target;
};

// FUNCTION: 0x0070DC70
void GameModeExplore::RegisterHandler_HideAllFloatiesMessage() {
    HideAllFloatiesHandler* p = (HideAllFloatiesHandler*)operator_new(0x10);
    HideAllFloatiesHandler* h;
    if (p != 0) {
        HideAllFloatiesHandler::Target v;
        v.fn = &GameModeExplore::HandleMessage_HideAllFloatiesMessage;
        v.adj = 0;
        p->vptr = &DAT_00B1656C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfoRecord*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&HideAllFloatiesMessage::s_classInfo, (unsigned int)h);
}
