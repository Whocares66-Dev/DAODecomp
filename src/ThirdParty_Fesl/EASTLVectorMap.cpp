// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0043C330.h"

typedef Fesl::GroupMap GroupMap;

typedef GroupMap::iterator GroupIterator;

typedef GroupMap::value_compare GroupCompare;

template <> GroupIterator GroupMap::base_type::insert(GroupIterator, const GroupMap::value_type &);

template <> bool eastl::operator<(const eastl::string &, const eastl::string &);

template <> GroupIterator eastl::lower_bound(GroupIterator, GroupIterator, const eastl::string &, GroupCompare);

template <> GroupMap::insert_return_type GroupMap::insert(const value_type &);

template <> GroupIterator GroupMap::insert(const_iterator position, const value_type &value);

template <> GroupMap::insert_return_type GroupMap::insert(const value_type &value);

template <> GroupIterator GroupMap::insert(GroupMap::const_iterator, const GroupMap::value_type &);

template <> void eastl::string::RangeInitialize(const char *, const char *);

template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &key);

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;

typedef AttributeMap::base_type AttributeVector;

typedef AttributeVector::value_type Attribute;

template <>
AttributeVector::iterator eastl::lower_bound(AttributeVector::iterator, AttributeVector::iterator,
                                             const eastl::string &, AttributeMap::value_compare);

template <> void AttributeVector::DoInsertValue(AttributeVector::iterator, const Attribute &);

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> EntryMap;

typedef EntryMap::base_type EntryVector;

template <> void EntryVector::DoDestroyValues(EntryVector::pointer, EntryVector::pointer);

typedef EntryVector::value_type EntryPair;

template <> template <> EntryPair *EntryVector::DoRealloc(EntryVector::size_type, EntryPair *, EntryPair *);

template <>
template <>
EntryPair *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(EntryPair *, EntryPair *, EntryPair *);

template <>
eastl::generic_iterator<EntryPair *, void> eastl::uninitialized_copy_impl(eastl::generic_iterator<EntryPair *, void>,
                                                                          eastl::generic_iterator<EntryPair *, void>,
                                                                          eastl::generic_iterator<EntryPair *, void>,
                                                                          eastl::false_type);

typedef EntryVector::iterator EntryIterator;

template <>
EntryIterator eastl::lower_bound(EntryIterator, EntryIterator, const eastl::string &, EntryMap::value_compare);

template <> EntryIterator EntryVector::insert(EntryIterator, const EntryPair &);

// FUNCTION: 0x0043B260 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::insert
template AttributeVector::iterator AttributeVector::insert(AttributeVector::iterator, const Attribute &);

// FUNCTION: 0x0043BFD0
template <> AttributeMap::insert_return_type AttributeMap::insert(const value_type &value)
{
    iterator last;
    iterator node;
    {
        AttributeMap *__restrict range = this;
        last = range->end();
        node = eastl::lower_bound(range->begin(), last, value.first, mValueCompare);
    }
    if (node != last && !mValueCompare(value, *node))
        return insert_return_type(node, false);
    return insert_return_type(base_type::insert(node, value), true);
}

// FUNCTION: 0x0043FD80 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::operator=
template EntryVector &EntryVector::operator=(const EntryVector &);

// FUNCTION: 0x004408B0
template <> eastl::pair<EntryIterator, bool> EntryMap::insert(const EntryPair &value)
{
    const EntryIterator last = mpEnd;
    const EntryIterator it = eastl::lower_bound(mpBegin, last, value.first, mValueCompare);
    if (it != last && !mValueCompare(value.first, *it))
        return eastl::pair<EntryIterator, bool>(it, false);
    return eastl::pair<EntryIterator, bool>(base_type::insert(it, value), true);
}

// Inserts a group only when its key is absent.
// FUNCTION: 0x004410D0
template <> GroupMap::insert_return_type GroupMap::insert(const value_type &value)
{
    iterator last;
    iterator node;
    {
        GroupMap *__restrict range = this;
        last = range->end();
        node = eastl::lower_bound(range->begin(), last, value.first, mValueCompare);
    }
    if (node != last && !mValueCompare(value, *node))
        return insert_return_type(node, false);
    return insert_return_type(base_type::insert(node, value), true);
}

// Uses the hint when it keeps the groups ordered, otherwise finds the insertion position.
// FUNCTION: 0x00441130
template <> GroupIterator GroupMap::insert(const_iterator position, const value_type &value)
{
    if ((position != end() && !mValueCompare(value, *position)) ||
        (position != begin() && !mValueCompare(*(position - 1), value)))
    {
        insert_return_type result = insert(value);
        return result.first;
    }
    return base_type::insert(const_cast<iterator>(position), value);
}

// Finds or inserts an achievement group by its key.
// FUNCTION: 0x00441250 eastl::vector_map<eastl::basic_string<char>, Fesl::AchievementGroupEntry>::operator[]
template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &key)
{
    iterator last;
    iterator pos;
    {
        GroupMap *__restrict range = this;
        last = range->end();
        pos = eastl::lower_bound(range->begin(), last, key, mValueCompare);
    }
    if (pos == last || mValueCompare(key, *pos))
        pos = insert(pos, value_type(key, mapped_type()));
    return pos->second;
}
