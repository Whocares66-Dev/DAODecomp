// Candidate for 0x006A0F10 CCCreature::SetEffectsActive.

class Item;
class Equipment;

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void ApplyAllEffects(unsigned char param_1);
    virtual void RemoveAllEffects();
};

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
    SEffectsHolder effects;
};

class CCCreature {
public:
    char pad0[0x70];
    SEffectsHolder effects;  // 0x070
    char pad1[0xBE0 - 0x74];
    SmartData::Attribute<Equipment*> equipment;  // 0xBE0
    void SetEffectsActive(bool run);
};

// FUNCTION: 0x006A0F10
void CCCreature::SetEffectsActive(bool run)
{
    if (run)
    {
        effects.ApplyAllEffects(0);
        unsigned int i = 0;
        do
        {
            Equipment* eq = equipment.Get();
            Item* item = eq->slots.ItemIn(i);
            if (item != 0)
            {
                item->effects.ApplyAllEffects(0);
            }
            i = i + 1;
        } while (i < 0x14);
        return;
    }
    effects.RemoveAllEffects();
    unsigned int i = 0;
    do
    {
        Equipment* eq = equipment.Get();
        Item* item = eq->slots.ItemIn(i);
        if (item != 0)
        {
            item->effects.RemoveAllEffects();
        }
        i = i + 1;
    } while (i < 0x14);
}
