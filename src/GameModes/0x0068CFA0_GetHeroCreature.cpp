// Candidate for 0x0068CFA0 GetHeroCreature.

class CCParty;

class CClientExoApp {
public:
    CCParty* GetParty();
    void* GetCreatureById(unsigned int id);
};

class CCParty {
public:
    unsigned int GetHero();
};

extern CClientExoApp* g_clientExoApp;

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
