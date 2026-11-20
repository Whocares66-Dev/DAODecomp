extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute {
public:
    T Get();
    int pad[4];
};
}

class SlotItemLocation {
public:
    void* ItemIn(int id);
    int pad[8];
};

class EquipmentSet : public SlotItemLocation {
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int pad0;
    T* begin;
    T* end;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    T& At(unsigned int index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
    static T s_default;
};
}

class ItemLocation {
public:
    void* GetItemAt(void* locationRecord);
    int ownerId;
};

struct LocationRecord {
    int pad0[2];
    int slotId;          // +0x8
    unsigned setIndex;   // +0xC
};

class Equipment {
public:
    int pad0[4];          // 0x00..0x0F
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeWeaponSet; // +0x10
    int pad1[1];          // +0x20
    SlotItemLocation slots; // +0x24
    ECBase::ECDynArray<EquipmentSet> weaponSets; // +0x44
    unsigned GetSetCount();
    void* GetItemAt(LocationRecord* locationRecord);
};

// FUNCTION: 0x00797C00
void* Equipment::GetItemAt(LocationRecord* locationRecord)
{
    unsigned idx = locationRecord->setIndex;
    if (idx >= GetSetCount()) {
        idx = activeWeaponSet.Get();
    }
    if (idx == activeWeaponSet.Get()) {
        return ((ItemLocation*)&slots)->GetItemAt(locationRecord);
    }
    return weaponSets.At(idx).ItemIn(locationRecord->slotId);
}
