// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include <EASTL/string.h>

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
Fesl::GroupMap::iterator eastl::lower_bound(Fesl::GroupMap::iterator, Fesl::GroupMap::iterator, const eastl::string &,
                                            Fesl::GroupMap::value_compare);

template <> inline Fesl::GroupMap::iterator Fesl::GroupMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

void __fastcall FUN_0043CF10(Fesl::GroupMap::mapped_type *self, void *, const Fesl::AchievementDefinitionEntry *entry);

// From src/ThirdParty_Fesl/0x0043D000_FUN_0043D000.cpp
// Looks up a string key and updates the corresponding record.
// FUNCTION: 0x0043D000
void Fesl::AchievementManagerImpl::UpsertEntry(const AchievementDefinitionEntry &entry)
{
    eastl::string key(entry.name);
    GroupMap::iterator it = groups.find(key);
    if (it != groups.end())
        ((void(__thiscall *)(Fesl::GroupMap::mapped_type *, const Fesl::AchievementDefinitionEntry *))FUN_0043CF10)(
            &it->second, &entry);
}
