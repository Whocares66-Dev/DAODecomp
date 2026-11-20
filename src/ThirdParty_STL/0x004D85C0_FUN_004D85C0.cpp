#include <deque>
#include <algorithm>
typedef std::deque<int>::iterator Iter;
// Copies a deque iterator range through the STL dispatch helper.
// FUNCTION: 0x004D85C0 std::copy
Iter (*instantiate_copy)(Iter, Iter, Iter) = &std::copy<Iter, Iter>;
