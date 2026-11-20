namespace Gff4 {
class BlockRef {
public:
    void* a;
    int b, c;
    void SetUInt32(unsigned int fieldId, void* value);
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    void ResizeList(unsigned int count);
    void SetListElementDword(int index, int* value);
};
}

void __cdecl _invalid_parameter_noinfo();
extern unsigned int DAT_00C348B4;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (i < Size()) {
            if (!(i < Size())) _invalid_parameter_noinfo();
            return first[i];
        }
        return DAT_00C348B4;
    }
};
}

class HostilityRow {
public:
    int unk0;
    ECBase::ECDynArray<unsigned int>* groups;
    void Save(void* saveStruct);
};

// FUNCTION: 0x0064B690
void HostilityRow::Save(void* saveStruct) {
    Gff4::BlockRef* block = (Gff4::BlockRef*)saveStruct;
    if (block->a) {
        Gff4::BlockRef local;
        saveStruct = (void*)unk0;
        block->SetUInt32(0x4043, &saveStruct);
        block->GetStructFieldRef(&local, 0x4044);
        if (local.a) {
            unsigned int count = groups ? groups->Size() : 0;
            local.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i) {
                saveStruct = (void*)(*groups)[i];
                local.SetListElementDword(i, (int*)&saveStruct);
            }
        }
    }
}
