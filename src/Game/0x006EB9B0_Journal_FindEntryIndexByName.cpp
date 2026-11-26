#include "LocString.h"
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
template<class T> class Attribute {
public:
    T* Get();
};
}
class JournalEntry {
public:
    int pad0[0x80 / 4];
    SmartData::Attribute<LocString> unk80;
};
class Journal {
public:
    static int __stdcall FindEntryIndexByName(LocString& key, SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> >& list);
};
// FUNCTION: 0x006EB9B0
int __stdcall Journal::FindEntryIndexByName(LocString& key, SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> >& list)
{
    ECBase::ECDynArray<JournalEntry*>* arr = list.Get();
    unsigned count = arr->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            JournalEntry** p = &(*arr)[i];
            if ((*p)->unk80.Get()->operator==(key)) return (int)i;
            i = i + 1;
        } while (i < count);
    }
    return -1;
}
