// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0043C330.h"

typedef Fesl::GroupMap GroupMap;
typedef GroupMap::iterator GroupIterator;
typedef GroupMap::value_compare GroupCompare;

template <> GroupIterator GroupMap::base_type::insert(GroupIterator, const GroupMap::value_type &);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <> GroupIterator eastl::lower_bound(GroupIterator, GroupIterator, const eastl::string &, GroupCompare);
template <> GroupMap::insert_return_type GroupMap::insert(const value_type &);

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

template <> GroupIterator GroupMap::insert(GroupMap::const_iterator, const GroupMap::value_type &);
template <> void eastl::string::RangeInitialize(const char *, const char *);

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
