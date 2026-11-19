// Candidate for 0x00711E80 GameModeExplore::CheckTargeting.

namespace SmartData {
class Attribute {
public:
    int unk0;
    void* Get();
};
}

class CCParty {
public:
    int unk0;
};

class CCCreatureStats {
public:
    int CanUseAbility(int ability, int* a, int* b);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class AbilityTargeting {
public:
    SmartData::Attribute attr;
    int pad4[15];
    int ability;
    int pad44[3];
    int caster;
};

class GameModeExplore {
public:
    void EndTargeting();
    void CheckTargeting();
    static AbilityTargeting g_abilityTargeting;
};

// FUNCTION: 0x00711E80
void GameModeExplore::CheckTargeting()
{
    if (g_abilityTargeting.attr.Get() == 0)
        return;
    if (g_abilityTargeting.ability == 0)
        return;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        if (id == g_abilityTargeting.caster)
            goto check;
    }
    EndTargeting();
check:
    {
        int creature = g_clientExoApp->GetCreatureById(g_abilityTargeting.caster);
        if (creature != 0) {
            SmartData::Attribute* a = (SmartData::Attribute*)((char*)creature + 0x7c4);
            CCCreatureStats* stats = (CCCreatureStats*)a->Get();
            if (stats->CanUseAbility(g_abilityTargeting.ability, 0, 0) != 0)
                return;
        }
    }
    EndTargeting();
}
