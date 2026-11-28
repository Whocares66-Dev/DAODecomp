// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0043C330.h"

typedef Fesl::GroupMap GroupMap;
typedef GroupMap::iterator GroupIterator;
typedef GroupMap::value_compare GroupCompare;

template <> GroupIterator GroupMap::base_type::insert(GroupIterator, const GroupMap::value_type &);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <> GroupIterator eastl::lower_bound(GroupIterator, GroupIterator, const eastl::string &, GroupCompare);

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
