#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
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

namespace SmartData { template<class T> class Attribute { public: T* Get(); }; }
class JournalEntry { public: int pad0[0x58/4]; SmartData::Attribute<ECBase::ECString> resref; };

class Stub {
public:
    void* GetAddress_0xC();
};

class Journal {
public:
    char pad0[0x74];
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*> > completedPlots;
    bool IsInCompletedPlots(const ECBase::ECString& resref);
};

// FUNCTION: 0x006EBBF0
bool Journal::IsInCompletedPlots(const ECBase::ECString& resref)
{
    ECBase::ECDynArray<JournalEntry*>* arr =
        completedPlots.Get();
    int count;
    if (arr->first == 0) {
        count = 0;
    } else {
        count = arr->last - arr->first;
    }
    unsigned i = 0;
    if (0 < count) {
        do {
            JournalEntry* entry = (*arr)[i];
            if (entry->resref.Get()->operator==(resref)) return true;
            ++i;
        } while ((int)i < count);
    }
    return false;
}

