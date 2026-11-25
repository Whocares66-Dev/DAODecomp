#include "SmartData/Attribute.h"
// Candidate for 0x007AD120 PartyTactics::HandleMessage_SetBehaviourMessage.

class CCCreatureStats {
public:
    void SetBase(unsigned int id, float value, int flag);
    void RefreshCreatureAttributes();
};



class CCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class PartyTactics {
public:
    int pad0[0x58 / 4];
    unsigned int ownerId;
    bool HandleMessage_SetBehaviourMessage(void* message);
};

// FUNCTION: 0x007AD120
bool PartyTactics::HandleMessage_SetBehaviourMessage(void* message)
{
    int* msg = (int*)message;
    CCreature* creature = g_clientExoApp->GetCreatureById(ownerId);
    if (creature != 0) {
        creature->attr.Get()->SetBase(0x12, (float)msg[1], 1);
        creature->attr.Get()->RefreshCreatureAttributes();
    }
    return true;
}
