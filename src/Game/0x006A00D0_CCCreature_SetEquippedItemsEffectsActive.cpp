#include "SmartData/Attribute.h"
// Candidate for 0x006A00D0 CCCreature::SetEquippedItemsEffectsActive. Check: python tools/daocheck.py <this file>

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class Equipment;



class ItemLocation {
public:
    unsigned int GetItemCount();
};

class Item {
public:
    int pad0[0x70 / 4];
    // Storage for the abstract effects subobject at 0x70.
    int effects[sizeof(SEffectsHolder) / sizeof(int)];
};

class Equipment {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual Item* GetItemByIndex(unsigned int index);
};

class CCCreature {
public:
    int pad0[0xBE0 / 4];
    SmartData::Attribute<Equipment*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipment;  // 0xBE0
    void SetEquippedItemsEffectsActive(bool active);
};

// FUNCTION: 0x006A00D0
void CCCreature::SetEquippedItemsEffectsActive(bool active)
{
    unsigned int count = ((ItemLocation*)equipment.Get())->GetItemCount();
    unsigned int i = 0;
    if (active)
    {
        if (count > 0)
        {
            do
            {
                Item* item = equipment.Get()->GetItemByIndex(i);
                if (item != 0)
                {
                    reinterpret_cast<SEffectsHolder*>(item->effects)->ApplyAllEffects(0);
                }
                i = i + 1;
            } while (i < count);
            return;
        }
    }
    else if (count > 0)
    {
        do
        {
            Item* item = equipment.Get()->GetItemByIndex(i);
            if (item != 0)
            {
                reinterpret_cast<SEffectsHolder*>(item->effects)->RemoveAllEffects();
            }
            i = i + 1;
        } while (i < count);
    }
}
