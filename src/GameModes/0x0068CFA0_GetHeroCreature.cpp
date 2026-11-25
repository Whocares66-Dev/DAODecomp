// Candidate for 0x0068CFA0 GetHeroCreature.

class CCParty;

#include "CClientExoApp.h"


class CCParty {
public:
    unsigned int GetHero();
};


// FUNCTION: 0x0068CFA0
void* __cdecl GetHeroCreature(void)
{
    CClientExoApp* app = g_clientExoApp;
    if (app == 0) {
        return 0;
    }
    CCParty* party = app->GetParty();
    unsigned int hero = party->GetHero();
    return app->GetCreatureById(hero);
}
