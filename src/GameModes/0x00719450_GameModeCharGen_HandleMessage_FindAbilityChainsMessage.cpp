class CCCreatureStats {
public:
    void FindAbilityChains(int a, int b);
};

class CCCreature {
public:
    CCCreatureStats* GetStats();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeCharGen {
public:
    bool HandleMessage_FindAbilityChainsMessage(void* message);
};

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
