#include "ThreatTable.h"
#include "ThreatEntry.h"
#include <vector>
#include <algorithm>

extern "C" void __cdecl _invalid_parameter_noinfo();

class EntryLess {
public:
    bool operator()(const ThreatEntry& l, const ThreatEntry& r) const;
};

class ScriptBackend {
public:
    ThreatTable threatTable;
    void ForScript_ClearEnemyThreat(unsigned int objectId);
};

// From src/AI/0x00740D10_ThreatTable_ForScript_GetThreatValueByIndex.cpp
// FUNCTION: 0x00740D10
float ThreatTable::ForScript_GetThreatValueByIndex(unsigned int index)
{
    float result = 0.0f;
    if (index < entries.size()) {
        ThreatEntry* e = &entries[index]; result = e->b + e->a;
    }
    return result;
}

// From src/AI/0x00741840_ThreatTable_RemoveAt.cpp
// FUNCTION: 0x00741840
void ThreatTable::RemoveAt(unsigned int index)
{
    if (index < entries.size()) {
        entries.erase(entries.begin() + index, entries.begin() + index + 1);
    }
}

// FUNCTION: 0x00741900
void ScriptBackend::ForScript_ClearEnemyThreat(unsigned int objectId)
{
    unsigned int index = threatTable.FindEntryIndex(objectId);
    if (index != 0xffffffff) {
        threatTable.RemoveAt(index);
    }
}

// From src/AI/0x00741A60_ThreatTable_Sort.cpp
// FUNCTION: 0x00741A60
void ThreatTable::Sort(const EntryLess& comparer)
{
    std::sort(entries.begin(), entries.end(), comparer);
}
