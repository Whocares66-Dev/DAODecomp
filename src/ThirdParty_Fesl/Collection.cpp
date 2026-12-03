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

// The record list's sort comparator (installed by Sort, reset to FUN_004373A0 after).
extern Fesl::AchievementAwardList::Compare DAT_00BF1E08;
int FUN_004373A0(Fesl::AchievementAwardBase *left, Fesl::AchievementAwardBase *right);
namespace Fesl
{
bool __cdecl FUN_004395E0(FeslUnknown_004371B0 a, FeslUnknown_004371B0 b);
}

// The list collections' Count, Find and At: every collection's copy compiles to the same code and the exe keeps
// one of each (the first collection's here; the others fold into it).
namespace Fesl
{
// FUNCTION: 0x00438280
FeslUnknown_00436F30 *FeslUnknown_0043AED0::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<FeslUnknown_00436F30>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

// FUNCTION: 0x00438D40
FeslUnknown_00436F30 *FeslUnknown_0043AED0::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<FeslUnknown_00436F30>::iterator it = values.begin();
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

// FUNCTION: 0x0043FB10
unsigned FeslUnknown_0043AED0::Count() const
{
    return values.size();
}

FeslUnknown_004371B0 *AchievementAwardList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<FeslUnknown_004371B0>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

FeslUnknown_004371B0 *AchievementAwardList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<FeslUnknown_004371B0>::iterator it = values.begin();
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

// FUNCTION: 0x0043AF10
void AchievementAwardList::Sort(Compare compare)
{
    if (compare)
        DAT_00BF1E08 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_004395E0);
    DAT_00BF1E08 = reinterpret_cast<Compare>(FUN_004373A0);
}
} // namespace Fesl
