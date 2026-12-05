// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0043C330.h"
#include <EASTL/memory.h>
#include <EASTL/vector.h>
#include <new>

typedef Fesl::GroupMap::base_type Records;

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type Definitions;

typedef Definitions::value_type Def;

typedef eastl::generic_iterator<Def *, void> DefIterator;

typedef eastl::vector<eastl::string> StringVector;

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;

typedef AttributeVector::value_type AttributePair;

typedef eastl::generic_iterator<AttributePair *, void> AttributeCursor;

template <>
template <>
Def *eastl::copy_backward_impl<false, std::random_access_iterator_tag>::do_copy(Def *, Def *, Def *);

template <> void eastl::string::RangeInitialize(const char *, const char *);

template <> eastl::string &eastl::string::assign(const char *, const char *);

template <> void Definitions::DoDestroyValues(Definitions::pointer, Definitions::pointer);

template <> template <> Def *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(Def *, Def *, Def *);

template <>
inline __declspec(noinline) DefIterator eastl::uninitialized_copy_impl(DefIterator first, DefIterator last,
                                                                       DefIterator dest, eastl::false_type)
{
    DefIterator cur(dest);
    for (; first != last; ++first, ++cur)
        ::new (static_cast<void *>(&*cur)) Def(*first);
    return cur;
}

template <> void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

template <>
template <>
eastl::string *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(eastl::string *,
                                                                                                   eastl::string *,
                                                                                                   eastl::string *);

template <>
template <>
AttributePair *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(AttributePair *,
                                                                                                   AttributePair *,
                                                                                                   AttributePair *);

template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

template <>
inline __declspec(noinline) AttributeCursor eastl::uninitialized_copy_impl(AttributeCursor first, AttributeCursor last,
                                                                           AttributeCursor dest, eastl::false_type)
{
    AttributeCursor cur(dest);
    for (; first != last; ++first, ++cur)
        ::new (static_cast<void *>(&*cur)) AttributePair(*first);
    return cur;
}

template <> Definitions &Definitions::operator=(const Definitions &);

inline Fesl::AchievementGroupEntry::AchievementGroupEntry(const AchievementGroupEntry &other) : AttributedRecord(other)
{
    indexed = other.indexed;
    entries = other.entries;
}

// FUNCTION: 0x00439D00 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::reserve
template void AttributeVector::reserve(AttributeVector::size_type);

// FUNCTION: 0x0043A9E0 eastl::vector<eastl::basic_string<char>>::DoInsertValue
template void StringVector::DoInsertValue(StringVector::iterator, const StringVector::value_type &);

// FUNCTION: 0x0043AC60 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoInsertValue
template void AttributeVector::DoInsertValue(AttributeVector::iterator, const AttributePair &);

// FUNCTION: 0x0043ADA0 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoAssignFromIterator
template void AttributeVector::DoAssignFromIterator<const AttributePair *>(const AttributePair *, const AttributePair *,
                                                                           EASTL_ITC_NS::random_access_iterator_tag);

// FUNCTION: 0x0043F290 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::DoRealloc
template Definitions::pointer Definitions::DoRealloc<Definitions::pointer>(Definitions::size_type, Definitions::pointer,
                                                                           Definitions::pointer);

// FUNCTION: 0x0043FEE0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::DoInsertValue
template void Definitions::DoInsertValue(Definitions::iterator, const Def &);

// FUNCTION: 0x004406F0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::insert
template Definitions::iterator Definitions::insert(Definitions::iterator, const Definitions::value_type &);

// FUNCTION: 0x00440E60 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::DoInsertValue
template void Records::DoInsertValue(Records::iterator, const Records::value_type &);

// FUNCTION: 0x00440FA0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::insert
template Records::iterator Records::insert(Records::iterator, const Records::value_type &);
