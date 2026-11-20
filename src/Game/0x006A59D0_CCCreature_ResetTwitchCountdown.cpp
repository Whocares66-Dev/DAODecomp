#include <stdlib.h>

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    int GetGameMode();
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CRules {
public:
    static float __cdecl GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute attr;   // 0x004
    char pad1[0x7E0 - 0x008];
    int idleTwitchCountdown;     // 0x7E0

    CCParty* GetParty();
    int IsHostileTo(int otherId);
    void ResetTwitchCountdown(int initial);
};

// FUNCTION: 0x006A59D0
void CCCreature::ResetTwitchCountdown(int initial)
{
    static float s_twitchCountdownSpreadFraction = 0.5f;
    int base;
    if (g_clientExoApp->GetGameMode() != 3)
    {
        if (GetParty() != 0 && GetParty()->IsInParty(attr.Get()))
        {
            base = (int)CRules::GetGlobalFloat(0xc, 0x3fc13de1, 0.0f);
        }
        else if (IsHostileTo(g_clientExoApp->GetControlledCreatureId()))
        {
            base = (int)CRules::GetGlobalFloat(0xd, 0x3fc13de1, 0.0f);
        }
        else
        {
            base = (int)CRules::GetGlobalFloat(0xe, 0x3fc13de1, 0.0f);
        }
    }
    else
    {
        base = (int)CRules::GetGlobalFloat(0xf, 0x3fc13de1, 0.0f);
    }
    if (base > 0)
        idleTwitchCountdown = rand() % (int)((float)base * s_twitchCountdownSpreadFraction) + base;
    else
        idleTwitchCountdown = 0;
    idleTwitchCountdown += initial;
}
