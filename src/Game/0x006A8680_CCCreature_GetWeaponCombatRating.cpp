// Candidate for 0x006A8680 CCCreature::GetWeaponCombatRating.

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

class CCCreature {
public:
    void GetHandItems(void** mainHand, void** offHand);
    float GetWeaponCombatRating(int hand);
};

// FUNCTION: 0x006A8680
float CCCreature::GetWeaponCombatRating(int hand)
{
    float rating = 0.0f;
    void* mainHand;
    void* offHand;
    GetHandItems(&mainHand, &offHand);
    void* pItem;
    if (hand == 1)
        pItem = g_clientExoApp->GetItemById((unsigned int)mainHand);
    else
        pItem = g_clientExoApp->GetItemById((unsigned int)offHand);
    if (pItem != 0)
    {
        g_rules->GetFloat(6, (unsigned int)*(unsigned short*)((char*)pItem + 0x464), 0xa2ce7725, &rating);
    }
    return rating;
}
