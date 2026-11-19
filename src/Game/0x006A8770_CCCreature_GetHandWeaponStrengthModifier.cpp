// Candidate for 0x006A8770 CCCreature::GetHandWeaponStrengthModifier.

class CCCreature {
public:
    int pad0[0x70 / 4];
    void GetHandItems(void** mainHand, void** offHand);
    float GetHandWeaponStrengthModifier(int hand);
};

class CItem {
public:
    int pad0[0x464 / 4];
    unsigned short unk464;  // 0x464
};

class CClientExoApp {
public:
    CItem* GetItemById(unsigned int id);
};

class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

// FUNCTION: 0x006A8770
float CCCreature::GetHandWeaponStrengthModifier(int hand)
{
    float value = 0.0f;
    void* mainHand;
    void* offHand;
    GetHandItems(&mainHand, &offHand);
    CItem* item;
    if (hand == 1)
    {
        item = g_clientExoApp->GetItemById((unsigned int)mainHand);
    }
    else
    {
        item = g_clientExoApp->GetItemById((unsigned int)offHand);
    }
    if (item != 0)
    {
        unsigned short row = item->unk464;
        if (!g_rules->GetFloat(6, row, 0x1772174c, &value))
        {
            return 0.0f;
        }
    }
    return value;
}
