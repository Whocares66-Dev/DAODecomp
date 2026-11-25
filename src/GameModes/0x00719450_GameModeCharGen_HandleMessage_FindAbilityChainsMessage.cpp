#include "GameModeCharGen.h"
#include "CCCreatureStats.h"


#include "CCCreature.h"


#include "CClientExoApp.h"




struct FindAbilityMessage {
    int pad0;
    unsigned int creatureId;   // +4
    int a;                     // +8
    int b;                     // +0xc
};

// FUNCTION: 0x00719450
bool GameModeCharGen::HandleMessage_FindAbilityChainsMessage(void* message)
{
    FindAbilityMessage* msg = (FindAbilityMessage*)message;
    CCCreature* creature = g_clientExoApp->GetCreatureById(msg->creatureId);
    if (creature != 0) {
        creature->GetStats()->FindAbilityChains(msg->a, msg->b);
        return true;
    }
    return false;
}
