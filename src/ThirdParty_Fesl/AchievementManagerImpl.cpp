// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include <string.h>

typedef Fesl::GroupMap GroupMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
GroupMap::iterator eastl::lower_bound(GroupMap::iterator, GroupMap::iterator, const eastl::string &,
                                      GroupMap::value_compare);
template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &);

static __forceinline eastl::pair<GroupMap::iterator, GroupMap::iterator> FindGroupRange(GroupMap *groups,
                                                                                        const eastl::string &key,
                                                                                        GroupMap::iterator end)
{
    // Capture the range before the out-of-line search.
    GroupMap::iterator pos = eastl::lower_bound(groups->mpBegin, end, key, groups->value_comp());
    if (pos != end && !(key < pos->first))
        return eastl::pair<GroupMap::iterator, GroupMap::iterator>(pos, pos + 1);
    return eastl::pair<GroupMap::iterator, GroupMap::iterator>(end, end);
}

static __forceinline void ApplyGroupEntry(Fesl::AchievementManagerImpl *manager,
                                          const Fesl::AchievementDefinitionEntry &entry,
                                          const eastl::allocator &allocator)
{
    Fesl::AchievementManagerImpl *self = manager;
    const char *name = entry.name;
    eastl::string key(name, allocator);
    GroupMap *map = &manager->groups;
    GroupMap::iterator end = map->end();
    eastl::pair<GroupMap::iterator, GroupMap::iterator> range = FindGroupRange(map, key, end);
    GroupMap::iterator pos = range.first != range.second ? range.first : end;
    Fesl::AchievementGroupEntry *group;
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
    group->indexed = entry.awardIndex >= 0;
    group->InsertEntry(entry);
}

// From src/ThirdParty_Fesl/0x00437630_FUN_00437630.cpp
// FUNCTION: 0x00437630
int Fesl::AchievementManagerImpl::PrimarySlot20() const
{
    int size = unk44 * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}

// From src/ThirdParty_Fesl/0x00437650_FUN_00437650.cpp
// FUNCTION: 0x00437650
int Fesl::AchievementManagerImpl::TranslateError(int code)
{
    int result;
    switch (code)
    {
    case 0:
        result = 0;
        break;
    case -102:
        result = -102;
        break;
    case -109:
    case -105:
    case -104:
    case -103:
    case -100:
    case 20:
        result = -702;
        break;
    case 99:
        result = -701;
        break;
    case 19052:
        result = -722;
        break;
    case 19042:
        result = -709;
        break;
    case 19001:
        result = -721;
        break;
    case 19020:
    case 19021:
    case 19023:
        result = -717;
        break;
    default:
        result = code;
        break;
    }
    lastStatus = code;
    return result;
}

// From src/ThirdParty_Fesl/0x00437910_FUN_00437910.cpp
// FUNCTION: 0x00437910
void Fesl::AchievementManagerImpl::PrimarySlot64(const AchievementService::Owner *owner, const char **names,
                                                 unsigned count)
{
    PrimarySlot60(owner, names, count);
}

// From src/ThirdParty_Fesl/0x00437C20_FUN_00437C20.cpp
// Clears entry fields in each group unless the state is 3.
// FUNCTION: 0x00437C20
void Fesl::AchievementManagerImpl::FUN_00437C20(int unused)
{
    if (state != 3)
    {
        GroupMap::iterator group = groups.begin();
        GroupMap::iterator end = groups.end();
        GroupMap::iterator cursor = group;
        for (; group != end; ++group, ++cursor)
        {
            eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator entry =
                cursor->second.entries.begin();
            eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator endEntry =
                cursor->second.entries.end();
            eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator cursorEntry = entry;
            for (; entry != endEntry; ++entry, ++cursorEntry)
            {
                cursorEntry->second.awardIndex = -1;
                cursorEntry->second.count = 0;
            }
        }
    }
}

// Finds or inserts the achievement group and applies the entry to it.
// FUNCTION: 0x00441330
void Fesl::AchievementManagerImpl::FUN_00441330(const AchievementDefinitionEntry &entry)
{
    ApplyGroupEntry(this, entry, eastl::allocator("EASTL basic_string"));
}

// Folded virtual methods on Fesl::AchievementManagerImpl.
int Fesl::AchievementManagerImpl::GetStatus() const
{
    return lastStatus;
}

void *Fesl::AchievementManagerImpl::PrimarySlot40()
{
    return &ownedGrants;
}

void *Fesl::AchievementManagerImpl::PrimarySlot4C()
{
    return &ownedAwards;
}

void Fesl::AchievementManagerImpl::Idle(int)
{
}

void Fesl::AchievementManagerImpl::vf08(int)
{
}

void Fesl::AchievementManagerImpl::vf0C()
{
}

void Fesl::AchievementManagerImpl::vf14()
{
}

void Fesl::AchievementManagerImpl::vf1C()
{
}

void Fesl::AchievementManagerImpl::vf20(unsigned)
{
}

int Fesl::AchievementManagerImpl::vf24()
{
    return state;
}

int Fesl::AchievementManagerImpl::vf28()
{
    return 0;
}

int Fesl::AchievementManagerImpl::vf2C()
{
    return error;
}

int Fesl::AchievementManagerImpl::vf30()
{
    return 0;
}
