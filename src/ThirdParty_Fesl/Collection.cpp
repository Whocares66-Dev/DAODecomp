// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Collection.h"
#include <string.h>
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/FeslUnknown_00438300.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004384C0.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include <EASTL/sort.h>

int FUN_004373A0(const Fesl::AchievementAward *left, const Fesl::AchievementAward *right);

// The record list's sort comparator (installed by Sort, reset to FUN_004373A0 after).
Fesl::AchievementAwardList::Compare DAT_00BF1E08 = FUN_004373A0;

namespace Fesl
{
bool __cdecl FUN_004395E0(AchievementAward a, AchievementAward b);

} // namespace Fesl
// The list collections' Count, Find and At: every collection's copy compiles to the same code and the exe keeps
// one of each (the first collection's here; the others fold into it).

namespace Fesl
{
// FUNCTION: 0x00438280
AchievementGrant *AchievementGrantList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementGrant>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

// FUNCTION: 0x00438D40
AchievementGrant *AchievementGrantList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementGrant>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

// FUNCTION: 0x0043AF10
void AchievementAwardList::Sort(Compare compare)
{
    if (compare)
        DAT_00BF1E08 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_004395E0);
    DAT_00BF1E08 = FUN_004373A0;
}

AchievementAward *AchievementAwardList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementAward>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

AchievementAward *AchievementAwardList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementAward>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

unsigned AchievementAwardList::Count() const
{
    return values.size();
}

AchievementGroup *AchievementGroupList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementGroup>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

AchievementGroup *AchievementGroupList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementGroup>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

unsigned AchievementGroupList::Count() const
{
    return values.size();
}

AchievementHistoryEntry *AchievementHistoryList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementHistoryEntry>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

unsigned AchievementHistoryList::Count() const
{
    return values.size();
}

AwardHistoryRecord *AwardHistoryList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AwardHistoryRecord>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

unsigned AwardHistoryList::Count() const
{
    return values.size();
}

// FUNCTION: 0x0043FB10
unsigned AchievementGrantList::Count() const
{
    return values.size();
}

} // namespace Fesl
