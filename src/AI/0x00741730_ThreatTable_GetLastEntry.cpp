struct ThreatEntry { int id; float a, b; };
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector { int unk0; T* first; T* last; T* end; };
}
class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    static ThreatEntry s_outOfRangeEntry;
    ThreatEntry* GetLastEntry();
};
struct CheckedEntryIterator {
    const std::vector<ThreatEntry>* cont;
    ThreatEntry* ptr;
    __forceinline CheckedEntryIterator(ThreatEntry* p, const std::vector<ThreatEntry>* c) {
        if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
        cont = c; ptr = p;
    }
    __forceinline CheckedEntryIterator operator-(int off) const {
        CheckedEntryIterator tmp = *this;
        if (!(tmp.cont != 0)) _invalid_parameter_noinfo();
        if (!(tmp.ptr - off <= tmp.cont->last && tmp.ptr - off >= tmp.cont->first)) _invalid_parameter_noinfo();
        tmp.ptr -= off;
        return tmp;
    }
    __forceinline ThreatEntry& operator*() const {
        if (!(cont != 0)) _invalid_parameter_noinfo();
        if (!(ptr < cont->last)) _invalid_parameter_noinfo();
        return *ptr;
    }
};
// FUNCTION: 0x00741730
ThreatEntry* ThreatTable::GetLastEntry() {
    if (entries.first != 0) {
        ThreatEntry* end = entries.last;
        int diff = (unsigned)end - (unsigned)entries.first;
        if (diff / 12 != 0) {
            CheckedEntryIterator it(end, &entries);
            return &*(it - 1);
        }
    }
    return &s_outOfRangeEntry;
}
