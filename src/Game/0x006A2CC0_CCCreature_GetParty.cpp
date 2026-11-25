// Candidate for 0x006A2CC0 CCCreature::GetParty.

class CCParty;

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

#include "CClientExoApp.h"



#include "CCCreature.h"


// FUNCTION: 0x006A2CC0
CCParty* CCCreature::GetParty()
{
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        return p->party;
    }
    return 0;
}
