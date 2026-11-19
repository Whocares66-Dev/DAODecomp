class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

class CCCreature {
public:
    void GetHandItems(void** mainHand, void** offHand);
    int GetWeaponBaseDamage(int hand);
};

// FUNCTION: 0x006A86F0
int CCCreature::GetWeaponBaseDamage(int hand)
{
    int result = 0;
    void* mainHand;
    void* offHand;
    GetHandItems(&mainHand, &offHand);
    void* pvVar2;
    if (hand == 1)
    {
        pvVar2 = g_clientExoApp->GetItemById((unsigned int)mainHand);
    }
    else
    {
        pvVar2 = g_clientExoApp->GetItemById((unsigned int)offHand);
    }
    if (pvVar2 != 0)
    {
        unsigned short row = *(unsigned short*)((char*)pvVar2 + 0x464);
        bool bVar1 = g_rules->GetInt(6, row, 0x3f1a84f6, &result);
        if (!bVar1)
        {
            return 0;
        }
    }
    return result;
}
