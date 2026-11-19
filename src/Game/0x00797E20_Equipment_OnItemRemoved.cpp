namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0[4];
};
}

class CCCreature {
public:
    void OnItemUnequipped(void* item, int slot);
    void DestroyMadeAmmo(int weaponSet);
};

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

struct ItemObj {
    char pad0[0x464];
    unsigned short templateId;
};

struct ItemEvent {
    char pad0[0xc];
    int slot;               // +0xC
    unsigned int weaponSet; // +0x10
    char pad1[8];
    void* item;             // +0x1C
    char pad2[0x30 - 0x20];
    unsigned char flag;     // +0x30
};

class Equipment {
public:
    char pad0[0xc];
    unsigned char dirty;                  // +0xC
    char pad1[3];
    SmartData::Attribute activeWeaponSet; // +0x10
    CCCreature* owner;                    // +0x20
    int GetSetCount();
    void OnItemRemoved(ItemEvent* ev);
};

// FUNCTION: 0x00797E20
void Equipment::OnItemRemoved(ItemEvent* ev)
{
    CCCreature* o = owner;
    if (o != 0) {
        unsigned int weaponSet = ev->weaponSet;
        if (!(weaponSet < (unsigned int)GetSetCount())) {
            weaponSet = activeWeaponSet.Get();
        }
        if (weaponSet == activeWeaponSet.Get() && ev->flag == 0) {
            o->OnItemUnequipped(ev->item, ev->slot);
        }
        int r = 0;
        g_rules->GetInt(6, ((ItemObj*)ev->item)->templateId, 0xe6203b7e, &r);
        if (r != 0) {
            owner->DestroyMadeAmmo(weaponSet);
        }
    }
    dirty = 1;
}
