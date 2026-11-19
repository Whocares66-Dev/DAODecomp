// Candidate for 0x006A2CC0 CCCreature::GetParty.

class CCParty;

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CClientExoApp {
public:
    char pad0[0xD0];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    CCParty* GetParty();
};

// FUNCTION: 0x006A2CC0
CCParty* CCCreature::GetParty()
{
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        return p->party;
    }
    return 0;
}
