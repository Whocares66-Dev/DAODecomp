#include <algorithm>
#include <functional>
class ThreatTable {
public:
    struct Entry {
        int id;
        float a, b;
        float Get() const { return b + a; }
        bool operator<(const Entry& other) const { return Get() > other.Get(); }
    };
};
// FUNCTION: 0x00740ED0 std::_Adjust_heap<ThreatTable::Entry *,int,ThreatTable::Entry>
template void std::_Adjust_heap(ThreatTable::Entry*, int, int, ThreatTable::Entry, std::less<ThreatTable::Entry>);

