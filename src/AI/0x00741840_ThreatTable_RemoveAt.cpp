#include "ThreatEntry.h"
#include "ThreatTable.h"
#include <vector>



// FUNCTION: 0x00741840
void ThreatTable::RemoveAt(unsigned int index)
{
    if (index < entries.size()) {
        entries.erase(entries.begin() + index, entries.begin() + index + 1);
    }
}
