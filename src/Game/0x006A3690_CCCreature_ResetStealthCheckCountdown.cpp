// Candidate for 0x006A3690 CCCreature::ResetStealthCheckCountdown.

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CRules {
public:
    static float GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

class CCCreature {
public:
    int pad0[0x4F8 / 4];           // 0x000 - 0x4F7
    int isInParty[4];              // 0x4F8
    int pad1[(0xC38 - 0x508) / 4]; // 0x508 - 0xC37
    int stealthCheckCountdown;     // 0xC38

    CCParty* GetParty();
    void ResetStealthCheckCountdown(int otherId, bool force);
};

// FUNCTION: 0x006A3690
void CCCreature::ResetStealthCheckCountdown(int otherId, bool force)
{
    if (force || stealthCheckCountdown <= 0)
    {
        CCParty* party = GetParty();
        int b = reinterpret_cast<Stub*>(&isInParty)->GetByte_0xC();
        int in = party->IsInParty(otherId);
        if (b != 0)
        {
            if (in == 0)
            {
            }
            else
            {
                return;
            }
        }
        else
        {
            if (in == 0)
            {
                return;
            }
        }
        float v = CRules::GetGlobalFloat(0xb, 0x3fc13de1, 0.0f);
        stealthCheckCountdown = (int)v;
    }
}
