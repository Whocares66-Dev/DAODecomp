#include <algorithm>
#include "ThreatTable.h"
#include "ThreatEntry.h"

class EntryLess {
public:
    bool operator()(const ThreatEntry& l, const ThreatEntry& r) const;
};

// FUNCTION: 0x00741A60
void ThreatTable::Sort(const EntryLess& comparer)
{
    std::sort(entries.begin(), entries.end(), comparer);
}
