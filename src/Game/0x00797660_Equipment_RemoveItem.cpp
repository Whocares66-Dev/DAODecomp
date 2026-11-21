// Candidate for 0x00797660 Equipment::RemoveItem.

struct ItemLocationKey {
    int unk0;
    int unk4;
    int slot;
    unsigned int set;
    int unk10;
    int unk14;
};

struct ItemMove {
    int pad[24];
    ~ItemMove();
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual ItemMove Remove(void* item, int count);
    virtual void RemoveByTag(void* outRecord, void* tag, int count);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool SameKey(int* a, int* b);
    virtual unsigned int GetItemByIndex(unsigned int index);
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location);
    virtual void RemoveItem(void* item);
    int ownerId;
    ItemLocationKey FindItemLocationOrInvalid(void* item);
};

class DirtyFlaggable {
public:
    virtual ~DirtyFlaggable();
    virtual void vf04();
    int dirtyPad;
};

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class SlotItemLocation : public ItemLocation {
public:
    int pad[6];
};

class EquipmentSet : public ItemLocation { public: int pad[6]; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
    void* unk0; T* first; T* last; void* unk1;
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at(unsigned int n) { if (!(n < Size())) _invalid_parameter_noinfo(); return *(first + n); }
    T& operator[](unsigned int i) { if (i < Size()) return at(i); return s_default; }
};
}

class Equipment : public ItemLocation, public DirtyFlaggable {
public:
    SmartData::Attribute activeWeaponSet;   // +0x10
    int pad20;
    SlotItemLocation slots;                 // +0x24
    ECBase::ECDynArray<EquipmentSet> weaponSets;
    void RemoveItem(void* item);
};

// FUNCTION: 0x00797660
void Equipment::RemoveItem(void* item)
{
    void* it = item;
    ItemLocationKey key = FindItemLocationOrInvalid(it);
    if (key.slot != 0xff) {
        unsigned int active = activeWeaponSet.Get();
        unsigned int idx = key.set;
        if (idx == active) {
            slots.Remove(it, -1);
            return;
        }
        weaponSets[idx].Remove(it, -1);
    }
}
