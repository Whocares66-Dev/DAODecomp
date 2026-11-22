#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { class ECString; }
extern ECBase::ECString g_emptyString;

class JournalEntry;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& vec_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned i) {
        if (i < size()) return vec_at(i);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[7];
    __declspec(noinline) T* Get() { (void)*(volatile int*)&pad[0]; return (T*)&pad[3]; }
};

}

class JournalEntry {
public:
    char pad0[0xe8];
    SmartData::Attribute<ECBase::ECString> parent;
    char pad1[0x148 - 0xe8 - sizeof(SmartData::Attribute<ECBase::ECString>)];
    SmartData::Attribute<ECBase::ECString> name;
};

class Journal {
public:
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> > plotList;
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> > completedPlots;
    int FindEntryIndexByResRef(const ECBase::ECString& key, ECBase::ECDynArray<JournalEntry*>* list);
    ECBase::ECString* GetPlotGroup(const ECBase::ECString* quest);
};

typedef ECBase::ECDynArray<JournalEntry*> EntryArray;

// FUNCTION: 0x006EBC70
ECBase::ECString* Journal::GetPlotGroup(const ECBase::ECString* quest)
{
    EntryArray* plots = plotList.Get();
    for (;;) {
        JournalEntry* e;
        int idx = FindEntryIndexByResRef(*quest, plots);
        if (idx != -1) {
            EntryArray* arr = plotList.Get();
            e = (*arr)[idx];
        } else {
            SmartData::Attribute<EntryArray>* completed = &completedPlots;
            idx = FindEntryIndexByResRef(*quest, completed->Get());
            if (idx == -1)
                return &g_emptyString;
            EntryArray* arr = completed->Get();
            e = (*arr)[idx];
        }
        if (e) {
            if (e->name.Get()->length() != 0
                || e->parent.Get()->length() == 0)
                return e->name.Get();
            quest = e->parent.Get();
        } else {
            return &g_emptyString;
        }
    }
}
