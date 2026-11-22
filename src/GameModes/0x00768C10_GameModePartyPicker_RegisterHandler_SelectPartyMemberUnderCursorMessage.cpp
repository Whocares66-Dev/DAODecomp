// Candidate for 0x00768C10 GameModePartyPicker::RegisterHandler_SelectPartyMemberUnderCursorMessage.

// The registry's legacy sender class shares the message namespace's name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SelectPartyMemberUnderCursorMessage.h"

void* operator_new(unsigned int size);
typedef Messages::ClassInfo ClassInfo;
extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModePartyPicker {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_SelectPartyMemberUnderCursorMessage(void* message);
    void RegisterHandler_SelectPartyMemberUnderCursorMessage();
};

class MemberHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1D1B8;

// FUNCTION: 0x00768C10
void GameModePartyPicker::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    MemberHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage;
        MemberHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        MemberHandler* p = (MemberHandler*)mem;
        p->vptr = &DAT_00B1D1B8;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard = SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePartyPicker::GetClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::GetClassInfo::s_guard = GameModePartyPicker::GetClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModePartyPicker::s_classInfo, (unsigned int*)&SelectPartyMemberUnderCursorMessage::s_classInfo, (unsigned int)h);
}
