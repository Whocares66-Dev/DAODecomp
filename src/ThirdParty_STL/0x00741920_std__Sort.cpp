#include <algorithm>
class ThreatTable {
public:
    struct Entry { int unk0; float unk4, unk8; __forceinline float sum() const { return unk4 + unk8; } };
    struct EntryLess { bool operator()(const Entry& a, const Entry& b) const { return a.sum() > b.sum(); } };
};
// FUNCTION: 0x00741920 std::_Sort<ThreatTable::Entry *,int,ThreatTable::EntryLess>
template void std::_Sort(ThreatTable::Entry*, ThreatTable::Entry*, int, ThreatTable::EntryLess);
