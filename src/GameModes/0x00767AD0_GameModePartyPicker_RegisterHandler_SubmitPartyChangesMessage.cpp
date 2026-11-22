// Candidate for 0x00767AD0 GameModePartyPicker::RegisterHandler_SubmitPartyChangesMessage.

#include "SubmitPartyChangesMessage.h"  // verified class header (tools/adopt.py)
// The registry declares a legacy send facade with the namespace name.
#define Messages RegistryMessageSender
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

class GameModePartyPicker {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    bool HandleMessage_SubmitPartyChangesMessage(void* msg);
    void RegisterHandler_SubmitPartyChangesMessage();
};

class PartyChangesHandler {
public:
    int* vptr;
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};

extern int DAT_00B1D1C4;
extern int DAT_00c1d264; // Messages::GameMessage type initialization guard

// FUNCTION: 0x00767AD0
void GameModePartyPicker::RegisterHandler_SubmitPartyChangesMessage() {
    PartyChangesHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        bool (GameModePartyPicker::*pm)(void*) = &GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage;
        PartyChangesHandler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        PartyChangesHandler* p = (PartyChangesHandler*)mem;
        p->vptr = &DAT_00B1D1C4;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SubmitPartyChangesMessage::GetType::s_guard & 1) == 0) {
        SubmitPartyChangesMessage::GetType::s_guard = SubmitPartyChangesMessage::GetType::s_guard | 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 = DAT_00c1d264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SubmitPartyChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModePartyPicker::GetClassInfo::s_guard & 1) == 0) {
        GameModePartyPicker::GetClassInfo::s_guard = GameModePartyPicker::GetClassInfo::s_guard | 1;
        GameModePartyPicker::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModePartyPicker::s_classInfo, (unsigned int*)&SubmitPartyChangesMessage::s_classInfo, (unsigned int)h);
}
