#include <algorithm>

namespace ThreatTable {
struct Entry {
    int id;
    float threat;
    float proximity;
    bool operator<(const Entry& other) const { return threat < other.threat; }
};
}

struct EntryPred {
    int unk0;
    bool operator()(const ThreatTable::Entry& a, const ThreatTable::Entry& b) const { return a < b; }
};

// FUNCTION: 0x007416C0 std::_Make_heap<ThreatTable::Entry *,int,ThreatTable::Entry>
template void std::_Make_heap(ThreatTable::Entry*, ThreatTable::Entry*, EntryPred, int*, ThreatTable::Entry*);
