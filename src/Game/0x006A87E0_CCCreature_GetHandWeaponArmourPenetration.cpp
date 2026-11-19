// Candidate for 0x006A87E0 CCCreature::GetHandWeaponArmourPenetration.

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CRules {
public:
    bool GetFloat(int table, unsigned int row, unsigned int column, float* out);
};

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

class CCCreature {
public:
    void GetHandItems(void** mainHand, void** offHand);
    float GetHandWeaponArmourPenetration(void* target, int hand);
};

// FUNCTION: 0x006A87E0
float CCCreature::GetHandWeaponArmourPenetration(void* target, int hand)
{
    float result = 0.0f;
    void* offHand;
    void* mainHand;
    GetHandItems(&mainHand, &offHand);
    void* item;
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
        float v = 0.0f;
        g_rules->GetFloat(6, *(unsigned short*)((char*)item + 0x464), 0x16731bcd, &v);
        double d = (double)v + 0.0;
        result = (float)d;
    }
    return result;
}
