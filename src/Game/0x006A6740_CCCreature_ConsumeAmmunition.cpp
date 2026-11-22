// Candidate for 0x006A6740 CCCreature::ConsumeAmmunition. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)
// Supply the missing static method declaration inside ItemLocation.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); static ItemMove RemoveItemFromItsLocation(CCItem*, int)
#include "ItemMove.h"
#undef MoveItemFindingPlace
class Equipment;

namespace SmartData {
class Attribute {
public:
    Equipment* Get();
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

// The first vtable slot is the deleting destructor.
class ItemDestructor {
public:
    virtual ~ItemDestructor();
};

class SlotItemLocation {
public:
    CCItem* ItemIn(int slot);
};

class Equipment {
public:
    char pad0[0x24];
    SlotItemLocation slots;    // 0x24
    int GetActiveWeaponSet();
};


extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0xBE0];
    SmartData::Attribute equipment;  // 0xBE0
    void MakeAmmunition(void* ammoBaseItem, CCItem* launcher, int weaponSet);
    void ConsumeAmmunition();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x006A6740
void CCCreature::ConsumeAmmunition()
{
    Equipment* eq = equipment.Get();
    CCItem* loc = eq->slots.ItemIn(2);
    if (loc != 0)
    {
        if (!reinterpret_cast<Stub*>(reinterpret_cast<char*>(loc) + 0x5d0)->GetByte_0xC())
        {
            int rule = 0;
            unsigned short row = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(loc) + 0x464);
            g_rules->GetInt(6, row, 0x15032bb, &rule);
            if (rule != 0)
            {
                ItemMove move = ItemLocation::RemoveItemFromItsLocation(loc, 1);
                if (move.success == 1 && move.item != 0)
                {
                    delete reinterpret_cast<ItemDestructor*>(move.item);
                }
                eq = equipment.Get();
                if (eq->slots.ItemIn(2) == 0)
                {
                    eq = equipment.Get();
                    CCItem* w = eq->slots.ItemIn(0);
                    if (w != 0)
                    {
                        void* ammo = 0;
                        unsigned short row2 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(w) + 0x464);
                        g_rules->GetInt(6, row2, 0xe6203b7e, (int*)&ammo);
                        if (ammo != 0)
                        {
                            int ws = equipment.Get()->GetActiveWeaponSet();
                            MakeAmmunition(ammo, w, ws);
                        }
                    }
                }
            }
        }
    }
}
