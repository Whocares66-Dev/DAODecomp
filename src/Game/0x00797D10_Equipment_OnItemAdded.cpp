// Candidate for 0x00797D10 Equipment::OnItemAdded.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int pad[4];
};
}

namespace std {
template<class T> class vector {
public:
    T* operator[](unsigned int index);
    int pad[4];
};
}

struct EquipmentSet;

class CCCreature {
public:
    void OnItemEquipped(void* item, int slot);
    void MakeAmmunition(void* ammoBaseItem, void* launcher, unsigned int weaponSet);
};

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

struct Item {
    char pad0[0x464];
    unsigned short id464;
    char pad1[0x4e8 - 0x466];
    void* ptr4e8;
};

struct ItemEvent {
    int pad0[3];
    int slot0c;
    unsigned int index10;
    int pad1[2];
    Item* item1c;
    char pad2[0x10];
    unsigned char flag30;
};

struct ItemSlot {
    int type, index;
    __forceinline ItemSlot(int t, int i) { type = t; index = i; }
};

struct SlotKey {
    int a, b;
    ItemSlot slot;
    int c, d;
    __forceinline SlotKey(const ItemSlot& s) : a(0), b(0), slot(s), c(-1), d(-1) {}
};

class ItemLocation {
public:
    Item* GetItemAt(SlotKey* key);
};

class Equipment : public ItemLocation {
public:
    char pad0[0xc];
    unsigned char dirty;
    char pad1[3];
    SmartData::Attribute activeWeaponSet;   // +0x10
    CCCreature* owner;                       // +0x20
    char pad3[0x20];
    std::vector<EquipmentSet> weaponSets;    // +0x44
    int GetSetCount();
    void OnItemAdded(int param);
};

// FUNCTION: 0x00797D10
void Equipment::OnItemAdded(int param)
{
    CCCreature* ow = owner;
    if (ow != 0) {
        ItemEvent* ev = (ItemEvent*)param;
        unsigned int index = ev->index10;
        if (index >= (unsigned int)GetSetCount()) {
            index = activeWeaponSet.Get();
        }
        if (index == activeWeaponSet.Get()) {
            if (ev->flag30 == 0) {
                ow->OnItemEquipped(ev->item1c, ev->slot0c);
            }
        } else if (index < (unsigned int)GetSetCount()) {
            ev->item1c->ptr4e8 = weaponSets[index];
        }
        int ammo = 0;
        g_rules->GetInt(6, ev->item1c->id464, 0xe6203b7e, &ammo);
        if (ammo != 0) {
            ItemSlot slot(2, index);
            SlotKey key(slot);
            Item* it = GetItemAt(&key);
            if (it == 0 || it->id464 != ammo) {
                owner->MakeAmmunition(reinterpret_cast<void*>(ammo), ev->item1c, index);
            }
        }
    }
    dirty = 1;
}
