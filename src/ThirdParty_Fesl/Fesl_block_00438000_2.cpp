// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00438300.h"
#include "Fesl/FeslUnknown_004384C0.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "ServiceHubImpl.h"
#include <EASTL/sort.h>
#include <EASTL/string.h>
#include <EASTL/vector.h>
#include <EASTL/vector_map.h>
#include <string.h>

#pragma function(memcmp)

typedef eastl::list<Fesl::AchievementHistoryEntry>::iterator HistoryIterator;
typedef bool(__cdecl *HistoryOrder)(Fesl::AchievementHistoryEntry, Fesl::AchievementHistoryEntry);
template <> void eastl::insertion_sort(HistoryIterator, HistoryIterator, HistoryOrder);

int __cdecl FUN_00437500(void *a, void *b); // 0x00437500

namespace Fesl
{
// Finds the award with the given name and owner id.
// FUNCTION: 0x00438300
FeslUnknown_004371B0 *AchievementAwardList::FindOwned(const char *name, __int64 id)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<FeslUnknown_004371B0>::iterator it = values.begin(); it != values.end(); ++it)
    {
        FeslUnknown_004371B0 *award = &*it;
        const AchievementService::Owner *owner = static_cast<const AchievementService::Owner *>(award->vf10());
        if (owner->id == id && strcmp(name, award->GetName()) == 0)
            return &*it;
    }
    return 0;
}

bool __cdecl FUN_00437BB0(AchievementHistoryEntry a, AchievementHistoryEntry b); // 0x00437BB0
extern int(__cdecl *PTR_FUN_00BF1E0C)(const AchievementHistoryEntry *, const AchievementHistoryEntry *);

// Sorts the history with the given comparator, which the by-value adaptor reads from a global.
// FUNCTION: 0x004383A0
void AchievementHistoryList::Sort(int(__cdecl *compare)(const AchievementHistoryEntry *,
                                                        const AchievementHistoryEntry *))
{
    if (compare)
        PTR_FUN_00BF1E0C = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_00437BB0);
    PTR_FUN_00BF1E0C =
        reinterpret_cast<int(__cdecl *)(const AchievementHistoryEntry *, const AchievementHistoryEntry *)>(
            ::FUN_00437500);
}
} // namespace Fesl

typedef Fesl::GroupMap::iterator GroupIterator;
typedef Fesl::GroupMap::value_compare GroupCompare;

// Finds the first group whose key is not less than the given key; the key comparison is expanded inline.
// FUNCTION: 0x00438970
template <>
GroupIterator eastl::lower_bound(GroupIterator first, GroupIterator last, const eastl::string &value, GroupCompare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        while (count > 0)
        {
            int half = count >> 1;
            GroupIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = memcmp(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
            {
                if (nameLength < keyLength)
                    result = -1;
                else
                    result = (nameLength > keyLength);
            }
            if (result < 0)
            {
                first = middle + 1;
                count = count + (-1 - half);
            }
            else
            {
                count = half;
            }
        }
    }
    return first;
}

template <> void eastl::ListBase<Fesl::AwardHistoryRecord, eastl::allocator>::DoClear();

extern Fesl::AchievementAwardList::Compare DAT_00BF1E08;

namespace Fesl
{
static __forceinline TransactionCanceller *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<TransactionCanceller *>(service->vf00()) : 0;
}

__forceinline AwardHistoryList::~AwardHistoryList()
{
}

// Cancels the award's pending transactions, then destroys its history.
// FUNCTION: 0x004392B0
FeslUnknown_004371B0::~FeslUnknown_004371B0()
{
    if (Transactions())
        Transactions()->CancelByOwner(this);
}

// FUNCTION: 0x00439930 Fesl::FeslUnknown_004371B0::`scalar deleting destructor'

extern FeslUnknown_0043AED0::Compare PTR_FUN_00BF1E00;

// Orders two awards by the comparator the award-list sort installed.
// FUNCTION: 0x004395A0
bool __cdecl FUN_004395A0(FeslUnknown_00436F30 a, FeslUnknown_00436F30 b)
{
    return PTR_FUN_00BF1E00(&a, &b) < 0;
}

// Orders two indexed awards by the comparator the award-list sort installed.
// FUNCTION: 0x004395E0
bool __cdecl FUN_004395E0(FeslUnknown_004371B0 a, FeslUnknown_004371B0 b)
{
    return DAT_00BF1E08(&a, &b) < 0;
}
} // namespace Fesl

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
typedef AttributeVector::value_type Attribute;
typedef eastl::generic_iterator<Attribute *, void> AttributeIterator;
template <>
AttributeIterator eastl::uninitialized_copy_impl(AttributeIterator, AttributeIterator, AttributeIterator,
                                                 eastl::false_type);
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

// FUNCTION: 0x00439D00 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::reserve
template void AttributeVector::reserve(AttributeVector::size_type);

namespace Fesl
{
// Copies the award's texts, count, owner, date and history.
// FUNCTION: 0x00439E70
FeslUnknown_00436F30 &FeslUnknown_00436F30::operator=(const FeslUnknown_00436F30 &other)
{
    for (int i = 0; i < 32; i++)
        key[i] = other.key[i];
    for (int i = 0; i < 32; i++)
        name[i] = other.name[i];
    count = other.count;
    owner = other.owner;
    date = other.date;
    history.values = other.history.values;
    return *this;
}
} // namespace Fesl

typedef eastl::vector<eastl::string> StringVector;
template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::string &eastl::string::assign(const char *, const char *);
template <>
template <>
eastl::string *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(eastl::string *,
                                                                                                   eastl::string *,
                                                                                                   eastl::string *);
template <> void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

// Inserts a copy of a string at the position, growing the storage when it is full.
// FUNCTION: 0x0043A9E0 eastl::vector<eastl::basic_string<char>>::DoInsertValue
template void StringVector::DoInsertValue(StringVector::iterator, const StringVector::value_type &);
