namespace Gff4 {
class BlockRef {
public:
    int unk0;
    int unk4;
    int unk8;
    void GetStructListField(void* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(unsigned int n);
    void SetUInt16(unsigned int label, unsigned short* value);
};
}

namespace SmartData {
class Attribute {
public:
    int unk[4];
    int Get();
};
}

class Stub {
public:
    bool GetByte_0xC();
};

class ArmyInfo {
public:
    void WriteToSave(void* saveStruct);
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned i) {
        if (i < size()) return vec_at(i);
        return s_default;
    }
};
}

class ArmyControl {
public:
    void WriteToSave(void* saveStruct);
    char pad0[0x58];
    ECBase::ECDynArray<ArmyInfo*> armyInfos;
    char pad1[0x84 - 0x68];
    SmartData::Attribute actionSet;
    SmartData::Attribute enabled;
};

__forceinline void WriteUInt16(Gff4::BlockRef* blk, unsigned int label, const unsigned short& value)
{
    unsigned int v = value;
    blk->SetUInt16(label, (unsigned short*)&v);
}

__forceinline unsigned short GetU16(Stub* s) { return s->GetByte_0xC(); }

struct U16Box {
    unsigned int v;
    U16Box(unsigned short s) : v(s) {}
    unsigned short* ptr() { return (unsigned short*)&v; }
};

__forceinline void SaveWord(Gff4::BlockRef* b, unsigned id, unsigned short v) { b->SetUInt16(id, &v); }

// FUNCTION: 0x006FCAE0
void ArmyControl::WriteToSave(void* saveStruct)
{
    Gff4::BlockRef* this_00 = (Gff4::BlockRef*)saveStruct;
    if (*(int*)this_00 != 0) {
        Gff4::BlockRef list;
        this_00->GetStructListField(&list, 0x41cb);
        if (list.unk0 != 0) {
            unsigned int count = armyInfos.size();
            list.ResizeList(count);
            for (unsigned int index = 0; index < count; ++index) {
                Gff4::BlockRef elem;
                list.GetStructListElement(&elem, index);
                armyInfos[index]->WriteToSave(&elem);
            }
        }
        SaveWord(this_00, 0x41c9, reinterpret_cast<Stub*>(&enabled)->GetByte_0xC());
        SaveWord(this_00, 0x41ca, (unsigned short)actionSet.Get());
    }
}
