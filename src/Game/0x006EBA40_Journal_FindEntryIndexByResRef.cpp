#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
class JournalEntry;
namespace ECBase { class ECString; }

namespace SmartData {
template<class T> class Attribute {
public:
    T* Get();
};
}

namespace ECBase {


template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& vec_at(unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline T& operator[](unsigned index) {
        if (index < size()) return vec_at(index);
        return s_default;
    }
};
}

class JournalEntry {
public:
    int pad0[0x58 / 4];
    SmartData::Attribute<ECBase::ECString> resref;
};

class Journal {
public:
    static int __stdcall FindEntryIndexByResRef(const ECBase::ECString& key, ECBase::ECDynArray<JournalEntry*>* __restrict list);
};

// FUNCTION: 0x006EBA40
int __stdcall Journal::FindEntryIndexByResRef(const ECBase::ECString& key, ECBase::ECDynArray<JournalEntry*>* __restrict list)
{
    unsigned int count;
    if (list->first == 0) {
        count = 0;
    } else {
        count = (unsigned int)(list->last - list->first);
    }
    for (unsigned int i = 0; i < count; i++) {
        JournalEntry** p = &(*list)[i];
        if ((*p)->resref.Get()->operator==(key)) {
            return i;
        }
    }
    return -1;
}



