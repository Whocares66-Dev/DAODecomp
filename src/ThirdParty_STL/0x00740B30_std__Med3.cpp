#include <algorithm>
class ThreatTable {
public:
 struct Entry { int unk0; float unk4, unk8; };
 struct EntryLess {
  bool operator()(const Entry& a, const Entry& b) const { return (float)(a.unk8 + a.unk4) > (float)(b.unk8 + b.unk4); }
 };
};
// FUNCTION: 0x00740B30 std::_Med3<ThreatTable::Entry *,ThreatTable::EntryLess>
template void std::_Med3(ThreatTable::Entry*, ThreatTable::Entry*, ThreatTable::Entry*, ThreatTable::EntryLess);



