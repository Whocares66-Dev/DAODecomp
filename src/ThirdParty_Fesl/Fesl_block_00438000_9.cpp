// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0043C330.h"
#include <EASTL/string.h>

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
DefinitionMap::iterator eastl::lower_bound(DefinitionMap::iterator, DefinitionMap::iterator, const eastl::string &,
                                           DefinitionMap::value_compare);

template <> inline DefinitionMap::iterator DefinitionMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

// From src/ThirdParty_Fesl/0x00439AD0_FUN_00439AD0.cpp
// Looks up a string key in an ordered collection of records and returns its
// payload.
// FUNCTION: 0x00439AD0
Fesl::AchievementDefinitionEntry *Fesl::AchievementGroupEntry::FindEntry(const char *key)
{
    eastl::string str(key);
    DefinitionMap::iterator result = entries.find(str);
    if (result == entries.end())
        return 0;
    return &result->second;
}
