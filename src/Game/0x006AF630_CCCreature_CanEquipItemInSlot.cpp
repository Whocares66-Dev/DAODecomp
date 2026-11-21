// Candidate for 0x006AF630 CCCreature::CanEquipItemInSlot.

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
    int pad[4];
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CCItem;

class SlotItemLocation {
public:
    CCItem* ItemIn(int slot);
};

class Equipment {
public:
    char pad0[0x24];
    SlotItemLocation slots;  // 0x24
};

class CCCreatureStats {
public:
    bool HasAbility(unsigned int ability, int abilityType);
};

class CCParty {
public:
    int IsInPartyPool(unsigned int value);
};

class CItem {
public:
    unsigned int GetEquippableSlots();
    bool IsTwoHanded();
    bool IsHeavyOneHanded();
};

class CCItem {
public:
    char pad0[0x440];
    CItem item;
    char pad1[0x630 - 0x441];
    Stub unk630;
};

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> partyId;          // 0x004
    char pad1[0x7C4 - 0x14];
    SmartData::Attribute<CCCreatureStats*> stats;        // 0x7C4
    char pad2[0xBE0 - 0x7D4];
    SmartData::Attribute<Equipment*> equipment;          // 0xBE0

    CCParty* GetParty();
    bool ForScript_CanUseItem(CCItem* item);
    bool CanEquipItemInSlot(CCItem* item, int slot, unsigned char* reason);
};

// FUNCTION: 0x006AF630
bool CCCreature::CanEquipItemInSlot(CCItem* item, int slot, unsigned char* reason)
{
    if (slot != 0xff)
    {
        CItem* it = &item->item;
        if (((1u << slot) & it->GetEquippableSlots()) != 0)
        {
            bool bl = false;
            Equipment* eq = equipment.Get();
            CCItem* s = eq->slots.ItemIn(slot);
            if (s != 0 && s->unk630.GetByte_0xC())
                bl = true;
            bool fail = false;
            if (it->IsTwoHanded())
            {
                eq = equipment.Get();
                s = eq->slots.ItemIn(1);
                if (s != 0 && s->unk630.GetByte_0xC())
                    fail = true;
            }
            if (!fail && !bl)
            {
                if (ForScript_CanUseItem(item))
                {
                    *(unsigned char*)&item = 1;
                    if (it->IsHeavyOneHanded() && slot == 1)
                    {
                        bool inPool = GetParty() && GetParty()->IsInPartyPool(partyId.Get());
                        CCCreatureStats* st = stats.Get();
                        bool has = st->HasAbility(0xbdc, 1);
                        if (inPool && !has)
                            *(unsigned char*)&item = 2;
                    }
                }
                else
                {
                    *(unsigned char*)&item = 2;
                }
            }
            else
            {
                *(unsigned char*)&item = 0;
            }
        }
        else
        {
            *(unsigned char*)&item = 0;
        }
    }
    else
    {
        *(unsigned char*)&item = 0;
    }
    if (reason != 0)
        *reason = *(unsigned char*)&item;
    if (*(unsigned char*)&item == 1)
        return true;
    return false;
}


