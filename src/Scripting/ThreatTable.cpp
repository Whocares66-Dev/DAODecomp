#include "ThreatTable.h"
#include "ThreatEntry.h"

// FUNCTION: 0x00740CC0
unsigned int ThreatTable::ForScript_GetThreatEnemy(unsigned int index)
{
    unsigned int result = 0xffffffff;
    if (index < entries.size()) {
        const volatile ThreatEntry* entry = &entries[index];
        result = entry->id;
    }
    return result;
}
