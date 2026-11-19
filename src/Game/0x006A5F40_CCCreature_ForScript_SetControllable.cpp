// Candidate for 0x006A5F40 CCCreature::ForScript_SetControllable.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

class CCParty {
public:
    void Deselect(unsigned int id);
    void SelectFirstControllable();
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[1];                      // 0x000
    SmartData::Attribute attr;        // 0x004
    char pad1[0x7F9 - 0x8];
    bool controllable;                // 0x7F9
    CCParty* GetParty();
    void ForScript_SetControllable(bool value);
};

__declspec(noinline) CCParty* CCCreature::GetParty()
{
    return 0;
}

// FUNCTION: 0x006A5F40
void CCCreature::ForScript_SetControllable(bool value)
{
    controllable = value;
    if (!value)
    {
        CCParty* party = GetParty();
        if (party != 0)
        {
            unsigned int id = attr.Get();
            party->Deselect(id);
            if (g_clientExoApp == 0 || g_clientExoApp->GetControlledCreatureId() == -1)
            {
                party->SelectFirstControllable();
            }
        }
    }
}
