// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include <string.h>

typedef Fesl::GroupMap GroupMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <> GroupMap::iterator eastl::lower_bound(GroupMap::iterator, GroupMap::iterator, const eastl::string &,
                                                 GroupMap::value_compare);
template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &);

static __forceinline eastl::pair<GroupMap::iterator, GroupMap::iterator>
FindGroupRange(GroupMap *groups, const eastl::string &key, GroupMap::iterator end)
{
    // Capture the range before the out-of-line search.
    GroupMap::iterator pos = eastl::lower_bound(groups->mpBegin, end, key, groups->value_comp());
    if (pos != end && !(key < pos->first))
        return eastl::pair<GroupMap::iterator, GroupMap::iterator>(pos, pos + 1);
    return eastl::pair<GroupMap::iterator, GroupMap::iterator>(end, end);
}

static __forceinline void ApplyGroupEntry(Fesl::AchievementManagerImpl *manager, const Fesl::FeslUnknown_0043C3A0 &entry,
                                        const eastl::allocator &allocator)
{
    Fesl::AchievementManagerImpl *self = manager;
    const char *name = entry.name;
    eastl::string key(name, allocator);
    GroupMap *map = &manager->groups;
    GroupMap::iterator end = map->end();
    eastl::pair<GroupMap::iterator, GroupMap::iterator> range = FindGroupRange(map, key, end);
    GroupMap::iterator pos = range.first != range.second ? range.first : end;
    Fesl::FeslUnknown_0043C330 *group;
    if (pos == self->groups.end())
    {
        group = &(*map)[key];
        char *destination = group->name;
        if (!name)
            *destination = 0;
        else
            strncpy(destination, name, sizeof(group->name));
    }
    else
        group = &pos->second;
    group->unk3C = entry.unk60 >= 0;
    group->FUN_00440D80(entry);
}

// Finds or inserts the achievement group and applies the entry to it.
// FUNCTION: 0x00441330
void Fesl::AchievementManagerImpl::FUN_00441330(const FeslUnknown_0043C3A0 &entry)
{
    ApplyGroupEntry(this, entry, eastl::allocator("EASTL basic_string"));
}
