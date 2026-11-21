#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
class JournalEntry;
class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};
namespace ECBase {
class ECString;
template<class T> class ECDynArray : public Core {
public:
    int unk0;
    T* begin;
    T* end;
    T* capacity;
    static T s_default;
    unsigned size() const { return begin ? (unsigned)(end - begin) : 0; }
    T& operator[](unsigned index) {
        unsigned count = size();
        if (index < count) {
            if (index >= size()) _invalid_parameter_noinfo();
            return begin[index];
        }
        return s_default;
    }
};
}
namespace SmartData {
template<class T> class Attribute {
public:
    int unk0[7];
    T* Get();
};
}
class Journal {
public:
    int pad0[0x58 / 4];
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> > plotList;
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> > completedPlots;
    ECBase::ECDynArray<JournalEntry*> orphans;
    int FindEntryIndexByResRef(const ECBase::ECString& key, ECBase::ECDynArray<JournalEntry*>* list);
    unsigned char RemovePlot(const ECBase::ECString& plotResRef);
};

// FUNCTION: 0x006EF5E0
unsigned char Journal::RemovePlot(const ECBase::ECString& plotResRef)
{
    ECBase::ECDynArray<JournalEntry*>* lists[3];
    lists[0] = plotList.Get();
    lists[1] = completedPlots.Get();
    lists[2] = &orphans;
    volatile unsigned char removed = 0;
    _ReadWriteBarrier();
    for (unsigned i = 0; i < 3; ++i) {
        ECBase::ECDynArray<JournalEntry*>* list = lists[i];
        int idx = FindEntryIndexByResRef(plotResRef, list);
        if (idx != -1) {
            list->VectorRemoveValue<void*>(&(*list)[idx]);
            removed = 1;
        }
    }
    return removed;
}
