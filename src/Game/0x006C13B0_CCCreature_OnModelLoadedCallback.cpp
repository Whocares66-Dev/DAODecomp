// Candidate for 0x006C13B0 CCCreature::OnModelLoadedCallback.

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int creatureId);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    void OnModelLoaded(int mode);
    static void OnModelLoadedCallback(unsigned int creatureId, int mode);
};

// FUNCTION: 0x006C13B0
void CCCreature::OnModelLoadedCallback(unsigned int creatureId, int mode)
{
    CCCreature* c = g_clientExoApp->GetCreatureById(creatureId);
    if (c != 0) {
        c->OnModelLoaded(mode);
    }
}
