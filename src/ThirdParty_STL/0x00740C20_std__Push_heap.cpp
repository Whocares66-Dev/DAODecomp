#include <algorithm>
class ThreatTable {
public:
    struct Entry {
        int id;
        float a, b;
        float Get() const { return b + a; }
        bool operator<(const Entry& other) const { return Get() > other.Get(); }
    };
};
// FUNCTION: 0x00740C20 std::_Push_heap<ThreatTable::Entry *,int,ThreatTable::Entry>
template void std::_Push_heap(ThreatTable::Entry*, int, int, ThreatTable::Entry);


