// Candidate for 0x00710AD0 GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage.

#include "SelectPreviousUsableObjectMessage.h"  // verified class header (tools/adopt.py)
// The registry's unrelated send facade shares a name with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class GameMode {
public:
    static void* StaticClassInfo();
};

struct GameModeExploreClassInfo {
    int id;
    ClassInfo* parent;
};

#define DAOH_GCI_GUARD_T int
#define DAOH_STATIC_s_classInfo GameModeExploreClassInfo
#include <GameModeExplore.h>

class MemberHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1653C;

// FUNCTION: 0x00710AD0
void GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage()
{
    MemberHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage;
        MemberHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MemberHandler* p = (MemberHandler*)mem;
        p->vptr = &DAT_00B1653C;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectPreviousUsableObjectMessage::s_classInfo, (unsigned int)h);
}
