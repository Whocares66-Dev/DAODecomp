extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x007AD9B0 PartyTactics::WriteEntriesToSave.

class PartyTacticEntry;

namespace Gff4 {
class BlockRef {
public:
    int unk0;
    int unk4;
    int unk8;
    void GetStructListField(void* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(unsigned int count);
};
}

class PartyTacticEntry {
public:
    void WriteToSave(void* saveStruct);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() {
        return first == 0 ? 0 : (((int)last - (int)first) >> 2);
    }
    __forceinline T& at(unsigned int index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    T& operator[](unsigned int index) {
        if (index < size()) {
            return at(index);
        }
        return s_default;
    }
};
}

class PartyTactics {
public:
    static void __stdcall WriteEntriesToSave(Gff4::BlockRef* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector);
};

// FUNCTION: 0x007AD9B0
void __stdcall PartyTactics::WriteEntriesToSave(Gff4::BlockRef* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    saveBlock->GetStructListField(&list, 0x41b8);
    if (list.unk0 != 0) {
        ECBase::ECDynArray<PartyTacticEntry*>& ev = *entryVector;
        unsigned int count = ev.size();
        list.ResizeList(count);
        for (unsigned int index = 0; index < count; ++index) {
            list.GetStructListElement(&elem, index);
            (ev[index])->WriteToSave(&elem);
        }
    }
}
