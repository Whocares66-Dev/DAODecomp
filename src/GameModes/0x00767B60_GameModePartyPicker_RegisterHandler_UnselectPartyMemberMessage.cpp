// Candidate for 0x00767B60 GameModePartyPicker::RegisterHandler_UnselectPartyMemberMessage.

#include "UnselectPartyMemberMessage.h"  // verified class header (tools/adopt.py)
// Avoid the legacy sender facade colliding with the Messages namespace.
#define Messages RegistryMessageSender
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

class GameModePartyPicker {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_UnselectPartyMemberMessage(void* msg);
    void RegisterHandler_UnselectPartyMemberMessage();
};

class PartyHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1D1F4;

// FUNCTION: 0x00767B60
void GameModePartyPicker::RegisterHandler_UnselectPartyMemberMessage() {
    PartyHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage;
        PartyHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PartyHandler* p = (PartyHandler*)mem;
        p->vptr = &DAT_00B1D1F4;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((UnselectPartyMemberMessage::GetType::s_guard & 1) == 0) {
        UnselectPartyMemberMessage::GetType::s_guard = UnselectPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnselectPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePartyPicker::GetClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::GetClassInfo::s_guard = GameModePartyPicker::GetClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModePartyPicker::s_classInfo, (unsigned int*)&UnselectPartyMemberMessage::s_classInfo, (unsigned int)h);
}
