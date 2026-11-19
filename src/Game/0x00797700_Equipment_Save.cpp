// Candidate for 0x00797700 Equipment::Save.

namespace Gff4 {
class BlockRef {
public:
    void SetUInt32(unsigned int fieldId, void* value);
};
}

namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
    int pad0[4];
};
}

class ItemLocation {
public:
    void SaveItemList(void* structBuilder, unsigned int listId);
};

class Equipment : public ItemLocation {
public:
    int pad0[3];                                   // 0x00..0x0B
    int unk0C;                                     // 0x0C

    SmartData::Attribute<unsigned int> activeWeaponSet;  // 0x10
    void Save(void* saveStruct);
};

// FUNCTION: 0x00797700
void Equipment::Save(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        unsigned int value = activeWeaponSet.Get();
        reinterpret_cast<Gff4::BlockRef*>(saveStruct)->SetUInt32(0x3f5a, &value);
        SaveItemList(saveStruct, 0x3f5b);
    }
}
