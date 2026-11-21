#include <algorithm>
class ThreatTable {
public:
    struct Entry { int unk0; float unk4, unk8; __forceinline float sum() const { return unk4 + unk8; } };
    struct EntryLess {
        bool operator()(const Entry& a, const Entry& b) const { return a.sum() > b.sum(); }
    };
};
// FUNCTION: 0x00741610 std::_Insertion_sort<ThreatTable::Entry *,ThreatTable::EntryLess>
void (*force_it)(ThreatTable::Entry*, ThreatTable::Entry*, ThreatTable::EntryLess) = &std::_Insertion_sort<ThreatTable::Entry*, ThreatTable::EntryLess>;

