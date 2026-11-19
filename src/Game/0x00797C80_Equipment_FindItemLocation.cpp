// Candidate for 0x00797C80 Equipment::FindItemLocation.

class EquipmentSet {
public:
    char pad[0x20];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class ItemLocation {
public:
    void* FindItemLocationOrInvalid(void* out, void* item);
};

class SlotItemLocation : public ItemLocation {
public:
    int GetSlotOfItem(unsigned int itemId);
    char pad[0x20 - 1];
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    char pad[0x10];
};
}

namespace std {
template<class T> class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const {
        return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst);
    }
    T& operator[](unsigned int i) {
        return (i < size()) ? _Myfirst[i] : ECBase::ECDynArray<T>::s_default;
    }
};
}

struct LocRecord {
    int pad0[2];
    int slot;
    unsigned int index;
};

class Equipment {
public:
    char pad0[0x10];
    SmartData::Attribute activeWeaponSet;  // +0x10
    void* owner;                           // +0x20
    SlotItemLocation slots;                // +0x24
    int pad1;                              // +0x44
    std::vector<EquipmentSet> weaponSets;  // +0x48
    void* FindItemLocation(void* outRecord, void* item);
};

// FUNCTION: 0x00797C80
void* Equipment::FindItemLocation(void* outRecord, void* item)
{
    slots.FindItemLocationOrInvalid(outRecord, item);
    if (((LocRecord*)outRecord)->slot != 0xff) {
        unsigned int v = activeWeaponSet.Get();
        ((LocRecord*)outRecord)->index = v;
        return outRecord;
    }
    unsigned int i = 0;
    for (i = 0; i < weaponSets.size(); ++i) {
        int slot = ((SlotItemLocation*)&weaponSets[i])->GetSlotOfItem((unsigned int)item);
        if (slot != 0xff) {
            ((LocRecord*)outRecord)->slot = slot;
            ((LocRecord*)outRecord)->index = i;
        }
    }
    return outRecord;
}
