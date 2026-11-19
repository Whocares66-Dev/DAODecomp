// Candidate for 0x006A6740 CCCreature::ConsumeAmmunition. Check: python tools/daocheck.py <this file>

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

class CCItem {
public:
    virtual ~CCItem();
    char pad0[0x464 - 4];
    unsigned short baseItem;   // 0x464
    char pad1[0x5d0 - 0x466];
    Stub stub5d0;              // 0x5d0
};

class ItemMove {
public:
    unsigned char success;     // 0x00
    char pad0[0x1b];
    CCItem* item;              // 0x1c
    char pad1[0x60 - 0x20];
    ~ItemMove();
};

class ItemLocation {
public:
    static ItemMove __cdecl RemoveItemFromItsLocation(CCItem* item, int count);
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

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};
extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0xBE0];
    SmartData::Attribute equipment;  // 0xBE0
    void MakeAmmunition(void* ammoBaseItem, CCItem* launcher, int weaponSet);
    void ConsumeAmmunition();
};

// FUNCTION: 0x006A6740
void CCCreature::ConsumeAmmunition()
{
    Equipment* eq = equipment.Get();
    CCItem* loc = eq->slots.ItemIn(2);
    if (loc != 0)
    {
        if (!loc->stub5d0.GetByte_0xC())
        {
            int rule = 0;
            unsigned short row = loc->baseItem;
            g_rules->GetInt(6, row, 0x15032bb, &rule);
            if (rule != 0)
            {
                ItemMove move = ItemLocation::RemoveItemFromItsLocation(loc, 1);
                if (move.success == 1 && move.item != 0)
                {
                    delete move.item;
                }
                eq = equipment.Get();
                if (eq->slots.ItemIn(2) == 0)
                {
                    eq = equipment.Get();
                    CCItem* w = eq->slots.ItemIn(0);
                    if (w != 0)
                    {
                        void* ammo = 0;
                        unsigned short row2 = w->baseItem;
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
