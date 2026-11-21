#include "CItem.h"

class CCCreature {
public:
    void GetHandItems(void** mainHand, void** offHand);
};

class CCObject {
public:
    virtual ~CCObject();
    char pad4[0x440 - 4];
};

class CCItem : public CCObject, public CItem {
public:
    int GetBaseItemType();
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    unsigned int GetWeaponStyleCondition();
};

// FUNCTION: 0x0071A0C0
unsigned int CCCreatureStats::GetWeaponStyleCondition()
{
    int mainType = 0;
    int offType = 0;
    unsigned int condition = 0xff;

    if (creature != 0) {
        void* mainHandId = (void*)0xffffffff;
        void* offHandId = (void*)0xffffffff;
        creature->GetHandItems(&mainHandId, &offHandId);

        CCItem* mainHand = g_clientExoApp->GetItemById((unsigned int)mainHandId);
        CCItem* offHand = g_clientExoApp->GetItemById((unsigned int)offHandId);
        if (mainHand != 0) {
            mainType = mainHand->GetBaseItemType();
        }
        if (offHand != 0) {
            offType = offHand->GetBaseItemType();
        }

        if (mainType == 6 || mainType == 5) {
            condition = 0x10;
        } else if (mainType == 2 && offType == 0) {
            condition = mainHand->IsTwoHanded() ? 4 : 1;
        } else if (mainType == 2 && offType == 3) {
            condition = 2;
        } else if (mainType == 2 && offType == 2) {
            condition = 8;
        } else {
            condition = 0xff;
        }
    }
    return condition;
}
