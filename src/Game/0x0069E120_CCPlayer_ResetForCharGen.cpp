// Candidate for 0x0069E120 CCPlayer::ResetForCharGen. Check: python tools/daocheck.py <this file>

class CCParty {
public:
    unsigned int GetHero();
};

class CCreature {
public:
    virtual void Slot0(int flag);
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
    void ResetPlayTime();
    void DestroyParty();
    void* CreateParty(unsigned int arg);
    bool LoadFromSavegame(void* arg);
    void ResetForCharGen();
};

// FUNCTION: 0x0069E120
void CCPlayer::ResetForCharGen()
{
    ResetPlayTime();
    CClientExoApp* app = g_clientExoApp;
    unsigned int hero = party->GetHero();
    CCreature* c = app->GetCreatureById(hero);
    if (c != 0) {
        c->Slot0(1);
    }
    DestroyParty();
    CreateParty(0xffffffff);
    LoadFromSavegame(0);
}
