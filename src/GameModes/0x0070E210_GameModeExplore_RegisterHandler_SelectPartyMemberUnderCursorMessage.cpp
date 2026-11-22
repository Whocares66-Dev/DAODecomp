// Candidate for 0x0070E210 GameModeExplore::RegisterHandler_SelectPartyMemberUnderCursorMessage.

// The registry's legacy Send facade is distinct from the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// Supply the missing function-local guard declaration in GameMessage.
// This adds only a nested type and static data, leaving the header layout intact.
#define GUARD_DECL_0 s_classInfo
#define GUARD_DECL_1 s_classInfo; struct GetType { static int s_guard; }
#define GUARD_DECL_2 s_classInfo
#define GUARD_JOIN_(a, b) a##b
#define GUARD_JOIN(a, b) GUARD_JOIN_(a, b)
#define s_classInfo GUARD_JOIN(GUARD_DECL_, __COUNTER__)
#include "SelectPartyMemberUnderCursorMessage.h"
#undef s_classInfo
#undef GUARD_JOIN
#undef GUARD_JOIN_
#undef GUARD_DECL_0
#undef GUARD_DECL_1
#undef GUARD_DECL_2
#define GameMessage_GetType_guard Messages::GameMessage::GetType::s_guard
void* operator_new(unsigned int size);

class GameMode {
public:
    static void* StaticClassInfo();
};

struct GameModeExploreClassInfo {
    int id;
    Messages::ClassInfo* parent;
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

extern int DAT_00B165F0;

// FUNCTION: 0x0070E210
void GameModeExplore::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    MemberHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage;
        MemberHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MemberHandler* p = (MemberHandler*)mem;
        p->vptr = &DAT_00B165F0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard = SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((GameMessage_GetType_guard & 1) == 0) {
            GameMessage_GetType_guard = GameMessage_GetType_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard = GameModeExplore::GetClassInfo::s_guard | 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeExplore::s_classInfo, (unsigned int*)&SelectPartyMemberUnderCursorMessage::s_classInfo, (unsigned int)h);
}
