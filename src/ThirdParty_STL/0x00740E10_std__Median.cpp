#include <algorithm>
class ThreatTable {
public:
    struct Entry { int unk0, unk4, unk8; };
    struct EntryLess { bool operator()(const Entry&, const Entry&) const; };
};
// FUNCTION: 0x00740E10 std::_Median<ThreatTable::Entry *,ThreatTable::EntryLess>
template void std::_Median(ThreatTable::Entry*, ThreatTable::Entry*, ThreatTable::Entry*, ThreatTable::EntryLess);
