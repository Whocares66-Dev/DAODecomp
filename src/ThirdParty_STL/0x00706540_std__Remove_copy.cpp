#include <vector>
#include <algorithm>
class KeyedEntryList { public: struct Entry { int a, b, c; bool operator==(const Entry& x) const { return a == x.a && b == x.b && c == x.c; } }; };
typedef KeyedEntryList::Entry E;
typedef std::vector<E>::iterator Iter;
// FUNCTION: 0x00706540 std::_Remove_copy
template Iter std::_Remove_copy(E*, E*, Iter, const E&, std::_Range_checked_iterator_tag);
