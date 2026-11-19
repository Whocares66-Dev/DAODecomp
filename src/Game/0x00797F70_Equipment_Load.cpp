// Candidate for 0x00797F70 Equipment::Load.

namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int fieldId, unsigned int* out);
};
}

namespace SmartData {
template <class T>
class Attribute {
public:
    void* vftable;   // +0x0
    T Get();
    int pad0[3];
};
}

class ItemLocation {
public:
    void LoadItemList(void* structReader, unsigned int listId);
};

class Equipment : public ItemLocation {
public:
    int pad0[4];                                         // 0x00..0x0F
    SmartData::Attribute<unsigned int> activeWeaponSet;  // 0x10
    void Load(void* saveStruct);
};

// FUNCTION: 0x00797F70
void Equipment::Load(void* saveStruct)
{
    if (*(int*)saveStruct != 0) {
        unsigned int value = activeWeaponSet.Get();
        void** vt = (void**)activeWeaponSet.vftable;
        unsigned int raw = reinterpret_cast<Gff4::BlockRef*>(saveStruct)->GetRawDword(0x3f5a, &value);
        typedef void (__thiscall *SetFn)(void*, unsigned int);
        ((SetFn)vt[21])(&activeWeaponSet, raw);
        LoadItemList(saveStruct, 0x3f5b);
    }
}
