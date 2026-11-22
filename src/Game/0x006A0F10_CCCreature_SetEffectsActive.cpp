// Candidate for 0x006A0F10 CCCreature::SetEffectsActive.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class Item;
class Equipment;

class SlotItemLocation {
public:
    Item* ItemIn(int slot);
};

class Equipment {
public:
    char pad0[0x24];
    SlotItemLocation slots;
};

namespace SmartData {
template<class T>
class Attribute {
public:
    T Get();
};
}

class Item {
public:
    char pad0[0x70];
    unsigned char effects[sizeof(SEffectsHolder)];
};

class CCCreature {
public:
    char pad0[0x70];
    unsigned char effects[sizeof(SEffectsHolder)];  // 0x070
    char pad1[0xBE0 - 0x70 - sizeof(SEffectsHolder)];
    SmartData::Attribute<Equipment*> equipment;  // 0xBE0
    void SetEffectsActive(bool run);
};

// FUNCTION: 0x006A0F10
void CCCreature::SetEffectsActive(bool run)
{
    if (run)
    {
        reinterpret_cast<SEffectsHolder*>(effects)->ApplyAllEffects(0);
        unsigned int i = 0;
        do
        {
            Equipment* eq = equipment.Get();
            Item* item = eq->slots.ItemIn(i);
            if (item != 0)
            {
                reinterpret_cast<SEffectsHolder*>(item->effects)->ApplyAllEffects(0);
            }
            i = i + 1;
        } while (i < 0x14);
        return;
    }
    reinterpret_cast<SEffectsHolder*>(effects)->RemoveAllEffects();
    unsigned int i = 0;
    do
    {
        Equipment* eq = equipment.Get();
        Item* item = eq->slots.ItemIn(i);
        if (item != 0)
        {
            reinterpret_cast<SEffectsHolder*>(item->effects)->RemoveAllEffects();
        }
        i = i + 1;
    } while (i < 0x14);
}
