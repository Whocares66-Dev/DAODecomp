// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include <EASTL/list.h>
#include <EASTL/sort.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>
#include <iosfwd>
#include <string.h>

typedef eastl::list<Fesl::AwardHistoryRecord>::iterator RecordIterator;
typedef bool(__cdecl *RecordOrder)(Fesl::AwardHistoryRecord, Fesl::AwardHistoryRecord);
template <> void eastl::insertion_sort(RecordIterator, RecordIterator, RecordOrder);

int __cdecl FUN_00437500(const Fesl::AchievementHistoryEntry *a,
                         const Fesl::AchievementHistoryEntry *b); // 0x00437500 (folded)

namespace Fesl
{
bool __cdecl FUN_00437BD0(AwardHistoryRecord a, AwardHistoryRecord b); // 0x00437BD0
AwardHistoryList::Compare DAT_00BF1E10 = reinterpret_cast<AwardHistoryList::Compare>(::FUN_00437500);

// Sorts the award history with the given comparator, which the by-value adaptor reads from a global.
// FUNCTION: 0x004383E0
void AwardHistoryList::Sort(int(__cdecl *compare)(const AwardHistoryRecord *, const AwardHistoryRecord *))
{
    if (compare)
        DAT_00BF1E10 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_00437BD0);
    DAT_00BF1E10 = reinterpret_cast<Compare>(::FUN_00437500);
}
} // namespace Fesl

// FUNCTION: 0x00438530 eastl::ListBase<Fesl::FeslDateTime>::DoClear
template void eastl::ListBase<Fesl::FeslDateTime, eastl::allocator>::DoClear();

typedef eastl::list<Fesl::AwardHistoryRecord> RecordList;

// FUNCTION: 0x00438560 eastl::list<Fesl::AwardHistoryRecord>::DoInsert
template void RecordList::DoInsert(eastl::ListNodeBase *, RecordList::const_iterator, RecordList::const_iterator,
                                   eastl::false_type);

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;
typedef AttributeMap::base_type AttributeVector;
typedef AttributeVector::value_type Attribute;
typedef AttributeVector::iterator AttributeIterator;

// Finds the first attribute whose key is not less than the given key; the key comparison is expanded inline.
// FUNCTION: 0x004387F0
template <>
AttributeIterator eastl::lower_bound(AttributeIterator first, AttributeIterator last, const eastl::string &value,
                                     AttributeMap::value_compare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        do
        {
            int half = count >> 1;
            AttributeIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = std::char_traits<char>::compare(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
            {
                if (nameLength < keyLength)
                    result = -1;
                else
                    result = nameLength > keyLength;
            }
            if (result < 0)
            {
                first = middle + 1;
                count -= half + 1;
            }
            else
                count = half;
        } while (count > 0);
    }
    return first;
}

template <> void eastl::string::RangeInitialize(const char *, const char *);
typedef eastl::generic_iterator<Attribute *, void> AttributeCursor;

// Copy-constructs a range of attributes into raw storage.
// FUNCTION: 0x00438A30 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>>
template AttributeCursor eastl::uninitialized_copy_impl(AttributeCursor, AttributeCursor, AttributeCursor,
                                                        eastl::false_type);

// FUNCTION: 0x00438F30 eastl::ListBase<eastl::basic_string<char>>::DoClear
template void eastl::ListBase<eastl::string, eastl::allocator>::DoClear();

namespace Fesl
{
// Looks up an attribute of the entry with the given index.
// FUNCTION: 0x00439A80
bool AchievementGroupEntry::GetEntryAttribute(int index, const char *key, char *out, unsigned size)
{
    for (eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = entries.begin();
         it != entries.end(); ++it)
    {
        AchievementDefinitionEntry &entry = it->second;
        if (entry.awardIndex == index)
            return entry.GetAttribute(key, out, size);
    }
    return false;
}

// Refreshes the award's count and returns it.
// FUNCTION: 0x0043AEA0
int AchievementGrant::vf18()
{
    FUN_0043A0D0();
    return count;
}

// Refreshes the award's count and reports whether it has been granted.
// FUNCTION: 0x0043AEB0
bool AchievementGrant::HasDate()
{
    FUN_0043A0D0();
    return 0 < count;
}
} // namespace Fesl

template <> void AttributeVector::DoInsertValue(AttributeVector::iterator, const Attribute &);

// FUNCTION: 0x00438690 eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>::pair

// Inserts an attribute at the position, appending in place when there is room at the end.
// FUNCTION: 0x0043B260 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::insert
template AttributeVector::iterator AttributeVector::insert(AttributeVector::iterator, const Attribute &);

bool FUN_00436E80(); // 0x00436E80

namespace Fesl
{
// Finds a granted award by name, refreshing the list when it is empty or lacks the award, and stamps it with the
// active user while connected.
// FUNCTION: 0x0043B620
void *AchievementManagerImpl::PrimarySlot2C(const char *name)
{
    if (!name || !*name)
        return 0;
    if ((int)granted.Count() <= 0)
    {
        FUN_0043B390();
        return granted.Find(name);
    }
    AchievementGrant *award = granted.Find(name);
    if (!award)
    {
        FUN_0043B390();
        award = granted.Find(name);
    }
    if (FUN_00436E80())
    {
        UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
        AchievementService::Owner owner(static_cast<UserInfo *>(users->GetCurrentUser())->GetUnk88());
        award->SetOwner(&owner);
    }
    return award;
}
} // namespace Fesl
