#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
// Candidate for 0x00797660 Equipment::RemoveItem.

#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)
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





class SlotItemLocation : public ItemLocation {
public:
    int pad[6];
};

class EquipmentSet : public ItemLocation { public: int pad[6]; };
extern "C" void __cdecl _invalid_parameter_noinfo();


class Equipment : public ItemLocation, public DirtyFlaggable {
public:
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeWeaponSet;   // +0x10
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
