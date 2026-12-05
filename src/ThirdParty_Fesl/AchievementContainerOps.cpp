// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00440040.h"
#include <EASTL/algorithm.h>
#include <EASTL/list.h>
#include <EASTL/memory.h>
#include <EASTL/string.h>
#include <EASTL/utility.h>
#include <EASTL/vector.h>
#include <EASTL/vector_map.h>
#include <iosfwd>
#include <new>
#include <string.h>

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;

typedef ErrorMap::base_type::base_type ErrorTree;

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;

typedef eastl::list<Fesl::AwardHistoryRecord> RecordList;

typedef eastl::list<Fesl::AchievementGrant> AwardList;

typedef eastl::vector<eastl::string> StringVector;

typedef eastl::generic_iterator<eastl::string *, void> StringIterator;

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;

typedef AttributeMap::base_type AttributeVector;

typedef AttributeVector::value_type Attribute;

typedef AttributeVector::iterator AttributeIterator;

typedef eastl::generic_iterator<Attribute *, void> AttributeCursor;

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionMap;

typedef DefinitionMap::base_type DefinitionVector;

typedef DefinitionVector::value_type DefinitionPair;

typedef DefinitionVector::iterator DefinitionIterator;

typedef eastl::generic_iterator<DefinitionPair *, void> DefIterator;

typedef Fesl::GroupMap::base_type GroupVector;

typedef GroupVector::value_type GroupPair;

typedef Fesl::GroupMap::iterator GroupIterator;

typedef Fesl::GroupMap::value_compare GroupCompare;

template <> void eastl::string::RangeInitialize(const char *, const char *);

template <> eastl::string &eastl::string::assign(const char *, const char *);

template <> ErrorTree::rbtree(const ErrorTree::allocator_type &);

template <> void eastl::ListBase<Fesl::AchievementHistoryEntry, eastl::allocator>::DoClear();

template <> void eastl::ListBase<Fesl::AwardHistoryRecord, eastl::allocator>::DoClear();

template <> void eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear();

template <> HistoryList::iterator HistoryList::erase(HistoryList::iterator, HistoryList::iterator);

template <> RecordList::iterator RecordList::erase(RecordList::iterator, RecordList::iterator);

template <> AwardList::iterator AwardList::erase(AwardList::iterator, AwardList::iterator);

template <>
template <>
void HistoryList::DoInsert<HistoryList::const_iterator>(eastl::ListNodeBase *, HistoryList::const_iterator,
                                                        HistoryList::const_iterator, eastl::false_type);

template <>
template <>
void RecordList::DoInsert<RecordList::const_iterator>(eastl::ListNodeBase *, RecordList::const_iterator,
                                                      RecordList::const_iterator, eastl::false_type);

template <>
template <>
void AwardList::DoInsert<AwardList::const_iterator>(eastl::ListNodeBase *, AwardList::const_iterator,
                                                    AwardList::const_iterator, eastl::false_type);

template <> DefinitionVector &DefinitionVector::operator=(const DefinitionVector &);

// FUNCTION: 0x00438210
template <> bool eastl::operator<(const eastl::string &a, const eastl::string &b)
{
    const char *right = b.begin();
    const char *left = a.begin();
    int leftLength = a.end() - left;
    int rightLength = b.end() - right;
    unsigned result = (unsigned)std::char_traits<char>::compare(left, right, eastl::min_alt(leftLength, rightLength));
    if (result == 0)
    {
        if (leftLength < rightLength)
            result = 0xffffffffu;
        else
            result = (unsigned)(leftLength > rightLength);
    }
    return (int)result < 0;
}

// FUNCTION: 0x00438650 eastl::vector<eastl::basic_string<char>>::DoDestroyValues
template void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

template <>
GroupIterator eastl::lower_bound(GroupIterator first, GroupIterator last, const eastl::string &value, GroupCompare);

template <>
DefinitionIterator eastl::lower_bound(DefinitionIterator first, DefinitionIterator last, const eastl::string &value,
                                      DefinitionMap::value_compare);

template <>
AttributeIterator eastl::lower_bound(AttributeIterator first, AttributeIterator last, const eastl::string &value,
                                     AttributeMap::value_compare);

// FUNCTION: 0x00438690 eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>::pair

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

// FUNCTION: 0x004388A0
template <>
DefinitionIterator eastl::lower_bound(DefinitionIterator first, DefinitionIterator last, const eastl::string &value,
                                      DefinitionMap::value_compare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        do
        {
            int half = count >> 1;
            DefinitionIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = std::char_traits<char>::compare(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
                result = nameLength < keyLength ? -1 : (nameLength > keyLength ? 1 : 0);
            if (result < 0)
            {
                first = middle + 1;
                count = count - 1 - half;
            }
            else
            {
                count = half;
            }
        } while (count > 0);
    }
    return first;
}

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
            int result = std::char_traits<char>::compare(name, key, eastl::min_alt(nameLength, keyLength));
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

// FUNCTION: 0x00438A30 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>>
template AttributeCursor eastl::uninitialized_copy_impl(AttributeCursor, AttributeCursor, AttributeCursor,
                                                        eastl::false_type);

// FUNCTION: 0x00438AC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::basic_string<char> *>>
template StringIterator eastl::uninitialized_copy_impl(StringIterator, StringIterator, StringIterator,
                                                       eastl::false_type);

// FUNCTION: 0x00438B20 eastl::copy_backward_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::basic_string<char> *>
template eastl::string *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(
    eastl::string *, eastl::string *, eastl::string *);

// FUNCTION: 0x00438B60 eastl::copy_backward_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>
template Attribute *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(Attribute *,
                                                                                                        Attribute *,
                                                                                                        Attribute *);

// FUNCTION: 0x00438BD0 eastl::copy_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>
template Attribute *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(Attribute *, Attribute *,
                                                                                               Attribute *);

// FUNCTION: 0x00438D90 eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>::pair
template Attribute::pair(const eastl::string &, const eastl::string &);

// FUNCTION: 0x00438DF0 eastl::list<Fesl::AchievementHistoryEntry>::operator=
template HistoryList &HistoryList::operator=(const HistoryList &);

// FUNCTION: 0x00438E60 eastl::list<Fesl::AwardHistoryRecord>::operator=
template RecordList &RecordList::operator=(const RecordList &);

// FUNCTION: 0x00438ED0 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoDestroyValues
template void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

// FUNCTION: 0x00439420 eastl::fixed_map<Fesl::AchievementGrant *,int,50,1,eastl::less<Fesl::AchievementGrant *>,eastl::allocator>::fixed_map
template ErrorMap::fixed_map();

// FUNCTION: 0x0043C030 eastl::list<Fesl::AchievementGrant>::operator=
template AwardList &AwardList::operator=(const AwardList &);

// FUNCTION: 0x0043CB30 eastl::pair<eastl::basic_string<char, eastl::allocator>, Fesl::AchievementDefinitionEntry>::pair

namespace
{
void EmitPairCopyCtor(DefinitionPair *dst, const DefinitionPair &src)
{
    new (dst) DefinitionPair(src);
    new (dst + 1) DefinitionPair(src);
}

} // namespace
// FUNCTION: 0x0043CB70 eastl::uninitialized_copy_impl
template DefIterator eastl::uninitialized_copy_impl(DefIterator, DefIterator, DefIterator, eastl::false_type);

static __forceinline void CopyDefinition(Fesl::AchievementDefinitionEntry *output,
                                         const Fesl::AchievementDefinitionEntry *input)
{
    *static_cast<Fesl::AttributedRecord *>(output) = *input;
    strcpy(output->key, input->key);
    output->points = input->points;
    output->awardIndex = input->awardIndex;
    output->count = input->count;
    output->date = input->date;
    output->binary = input->binary;
}

// FUNCTION: 0x0043CBE0 eastl::copy_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementDefinitionEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementDefinitionEntry> *>
template <>
template <>
DefinitionPair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(DefinitionPair *first,
                                                                                           DefinitionPair *last,
                                                                                           DefinitionPair *dest)
{
    if (first != last)
    {
        do
        {
            if (first != dest)
                dest->first.assign(first->first.begin(), first->first.end());
            CopyDefinition(&dest->second, &first->second);
            ++dest;
            ++first;
        } while (first != last);
    }
    return dest;
}

// FUNCTION: 0x0043CC90 eastl::copy_backward_impl<0,std::random_access_iterator_tag>::do_copy
template <>
template <>
DefinitionPair *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(
    DefinitionPair *first, DefinitionPair *last, DefinitionPair *dest)
{
    while (last != first)
    {
        --last;
        --dest;
        dest->first = last->first;
        CopyDefinition(&dest->second, &last->second);
    }
    return dest;
}

// FUNCTION: 0x0043F250 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::DoDestroyValues
template void GroupVector::DoDestroyValues(GroupVector::pointer, GroupVector::pointer);

namespace Fesl
{
__forceinline AchievementGroupEntry::AchievementGroupEntry(const AchievementGroupEntry &other) : AttributedRecord(other)
{
    indexed = other.indexed;
    entries = other.entries;
}

} // namespace Fesl
struct GroupEntry
{
    __forceinline GroupEntry(const GroupEntry &other) : first(other.first), second(other.second)
    {
    }
    eastl::string first;
    Fesl::AchievementGroupEntry second;
};

// FUNCTION: 0x004409A0
void FUN_004409A0(GroupEntry **out, GroupEntry *first, GroupEntry *last, GroupEntry *dest)
{
    *out = dest;
    for (; first != last; ++first, ++*out)
    {
        GroupEntry *p = *out;
        if (p)
            new (p) GroupEntry(*first);
    }
}

// FUNCTION: 0x00440A60 eastl::copy_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *>
template <>
template <>
GroupPair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(GroupPair *src, GroupPair *srcEnd,
                                                                                      GroupPair *dst)
{
    if (src != srcEnd)
    {
        int *d = &dst->second.indexed;
        int *s = &src->second.indexed;
        do
        {
            if (src != dst)
                dst->first.assign(src->first.begin(), reinterpret_cast<const char *>(s[-0x12]));
            *reinterpret_cast<Fesl::AttributedRecord *>(d - 15) =
                *reinterpret_cast<const Fesl::AttributedRecord *>(s - 15);
            *d = *s;
            *reinterpret_cast<DefinitionVector *>(d + 1) = *reinterpret_cast<const DefinitionVector *>(s + 1);
            *reinterpret_cast<char *>(d + 5) = *reinterpret_cast<const char *>(s + 5);
            ++dst;
            ++src;
            d += 25;
            s += 25;
        } while (src != srcEnd);
    }
    return dst;
}
