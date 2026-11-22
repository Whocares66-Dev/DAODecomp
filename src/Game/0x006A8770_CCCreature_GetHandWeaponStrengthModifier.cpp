// Candidate for 0x006A8770 CCCreature::GetHandWeaponStrengthModifier.

#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CItem.h"  // verified class header (tools/adopt.py)
class CCCreature {
public:
    int pad0[0x70 / 4];
    void GetHandItems(void** mainHand, void** offHand);
    float GetHandWeaponStrengthModifier(int hand);
};

class CCItem {
public:
    int pad0[0x440 / 4];
    CItem itemBase;  // 0x440
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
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
    CCItem* item;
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
        unsigned short row = item->itemBase.baseItemRow;
        if (!g_rules->GetFloat(6, row, 0x1772174c, &value))
        {
            return 0.0f;
        }
    }
    return value;
}
