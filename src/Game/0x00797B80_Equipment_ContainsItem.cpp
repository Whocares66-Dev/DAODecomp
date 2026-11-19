namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class ItemLocation {
public:
    int pad0[8];
    bool ContainsItemOrFalse(void* item);
};

class EquipmentSet : public ItemLocation {
};

template<class T> T ECBase::ECDynArray<T>::s_default;

class EquipmentWeaponVec {
public:
    EquipmentSet* first;
    EquipmentSet* last;
    unsigned Size() {
        return first == 0 ? 0 : (((char*)last - (char*)first) >> 5);
    }
};

class Equipment {
public:
    int pad0[0x24 / 4];
    ItemLocation slots;            // +0x24
    int pad1;                      // +0x44
    EquipmentWeaponVec weaponSets; // +0x48
    bool ContainsItem(void* item);
};

// FUNCTION: 0x00797B80
bool Equipment::ContainsItem(void* item)
{
    if (slots.ContainsItemOrFalse(item))
        return true;
    unsigned i = 0;
    int off = 0;
    while (i < weaponSets.Size()) {
        EquipmentSet* e;
        if (i < weaponSets.Size())
            e = (EquipmentSet*)((char*)weaponSets.first + off);
        else
            e = &ECBase::ECDynArray<EquipmentSet>::s_default;
        if (e->ContainsItemOrFalse(item))
            return true;
        ++i;
        off += 0x20;
    }
    return false;
}
