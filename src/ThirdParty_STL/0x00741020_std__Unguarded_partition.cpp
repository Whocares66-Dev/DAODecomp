#include <algorithm>
class ThreatTable {
public:
    struct Entry { int unk0; float unk4, unk8; __forceinline float value() const { return unk4 + unk8; } };
    struct EntryLess { bool operator()(const Entry& a, const Entry& b) const { return a.value() > b.value(); } };
};
// FUNCTION: 0x00741020 std::_Unguarded_partition<ThreatTable::Entry *,ThreatTable::EntryLess>
template std::pair<ThreatTable::Entry*, ThreatTable::Entry*> std::_Unguarded_partition(ThreatTable::Entry*, ThreatTable::Entry*, ThreatTable::EntryLess);


