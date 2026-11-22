#include "../../include/ScriptVariableNames.h"

#include <stddef.h>
namespace {
typedef ScriptVariableNames StdLayoutClass0;
typedef char StdOffset0_entries[offsetof(StdLayoutClass0, entries) == 0x0 ? 1 : -1];
typedef char StdOffset0_buckets[offsetof(StdLayoutClass0, buckets) == 0x10 ? 1 : -1];
typedef char StdOffset0_unk4010[offsetof(StdLayoutClass0, unk4010) == 0x4010 ? 1 : -1];
typedef char StdOffset0_group[offsetof(StdLayoutClass0, group) == 0x4014 ? 1 : -1];
}

// From src/ThirdParty_STL/0x004E7EF0_ScriptVariableNames_RegisterEntry.cpp
// FUNCTION: 0x004E7EF0
void ScriptVariableNames::RegisterEntry(Entry* entry) {
    Entry* original = entry;
    unsigned hash = original->nameCRC & 0xfff;
    original->next = s_instance.buckets[hash];
    s_instance.buckets[hash] = original;
    int count = s_instance.entries.size();
    if (count <= original->id) {
        Entry* empty = 0;
        do { s_instance.entries.appendEmpty(empty); ++count; } while (count <= original->id);
    }
    s_instance.entries.Get(original->id);
    s_instance.entries.Get(original->id) = original;
}

// From src/ThirdParty_STL/0x004E9520_ScriptVariableNames_ScriptVariableNames.cpp
// FUNCTION: 0x004E9520
ScriptVariableNames::ScriptVariableNames() : entries(0), unk4010(0), group(std::vector<Elem20>(0))
{
    memset(names, 0, sizeof(names));
}

// From src/ThirdParty_STL/0x004E95B0_ScriptVariableNames_ScriptVariableNames.cpp
// FUNCTION: 0x004E95B0
ScriptVariableNames::~ScriptVariableNames() {}

