#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const { if (!first) return 0; return last - first; }

    __forceinline T& checked(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> struct Attribute {
    int unk0, unk4, unk8;
    T value;

    __forceinline const T* valuePtr() const { return this ? &value : 0; }
    __forceinline const int* metaPtr() const { return this ? &unk4 : 0; }

    __forceinline Attribute& operator=(const Attribute& source) {
        value = *source.valuePtr();
        unk8 = source.metaPtr()[1];
        return *this;
    }
};
}

class PartyTacticEntry {
public:
    char pad0[0x58];
    SmartData::Attribute<bool> enabled;
    SmartData::Attribute<int> target;
    SmartData::Attribute<unsigned> targetId;
    SmartData::Attribute<int> condition;
    SmartData::Attribute<unsigned> conditionId;
    SmartData::Attribute<int> command;
    SmartData::Attribute<int> commandParam;
};

typedef ECBase::ECDynArray<PartyTacticEntry*> TacticEntries;

class PartyTactics {
public:
    static void CopyEntryValues(TacticEntries* dst, TacticEntries* src);
};

// FUNCTION: 0x007AE160
void PartyTactics::CopyEntryValues(TacticEntries* dst, TacticEntries* src)
{
    TacticEntries* const& d = dst;
    TacticEntries* const& s = src;
    PartyTacticEntry** first = d->first;
    unsigned n;
    if (!first) n = 0;
    else { _ReadWriteBarrier(); n = d->last - first; }
    if (n == s->size()) {
        for (unsigned i = 0; i < n; ++i) {
            (*d)[i]->command = (*s)[i]->command;
            (*d)[i]->commandParam = (*s)[i]->commandParam;
            (*d)[i]->condition = (*s)[i]->condition;
            (*d)[i]->conditionId = (*s)[i]->conditionId;
            (*d)[i]->enabled = (*s)[i]->enabled;
            (*d)[i]->target = (*s)[i]->target;
            (*d)[i]->targetId = (*s)[i]->targetId;
        }
    }
}

