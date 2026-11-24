#include "Gff4/BlockRef.h"
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Gff4 {
}

struct SaveEntry {
    int a;
    int b;
    int c;
};

class PartyTacticEntry {
public:
    void ReadFromSave(void* save);
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* m_first;
    T* m_last;
    __forceinline unsigned int size() const { return m_first == 0 ? 0 : (unsigned int)(m_last - m_first); }
    __forceinline T& at(unsigned int i)
    {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T& operator[](unsigned int i)
    {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

class PartyTactics {
public:
    void ResizeEntries(ECBase::ECDynArray<PartyTacticEntry*>* entryVector, unsigned int n);
    void ReadEntriesFromSave(void* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector);
};

// FUNCTION: 0x007AF420
void PartyTactics::ReadEntriesFromSave(void* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector)
{
    SaveEntry entry;
    Gff4::BlockRef list;
    SaveEntry elem;

    ((Gff4::BlockRef*)saveBlock)->GetStructListField(&list, 0x41b8);
    if (list.block != 0) {
        entry.a = 0;
        entry.b = 0;
        entry.c = 0;
        unsigned int n = list.GetListCount();
        ResizeEntries(entryVector, n);
        for (unsigned int index = 0; index < n; ++index) {
            SaveEntry* src = (SaveEntry*)list.GetStructListElement(&elem, index);
            entry.a = src->a;
            entry.b = src->b;
            entry.c = src->c;
            if (entry.a != 0) {
                (*entryVector)[index]->ReadFromSave(&entry);
            }
        }
    }
}
