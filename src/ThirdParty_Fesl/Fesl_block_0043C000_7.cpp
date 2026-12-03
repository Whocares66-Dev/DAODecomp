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

// From src/ThirdParty_Fesl/0x0043CF10_FUN_0043CF10.cpp
// Finds a record by the input text and copies its payload.
// FUNCTION: 0x0043CF10
void __fastcall FUN_0043CF10(Fesl::GroupMap::mapped_type *self, void *, const Fesl::AchievementDefinitionEntry *input)
{
    eastl::string key(input->key);
    DefinitionMap::iterator it = self->entries.find(key);
    if (it != self->entries.end())
    {
        Fesl::AchievementDefinitionEntry *owner = &it->second;
        *static_cast<Fesl::AttributedRecord *>(owner) = *input;
        owner->awardIndex = input->awardIndex;
        owner->count = input->count;
        owner->date = input->date;
    }
}
