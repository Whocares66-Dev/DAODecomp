#include <deque>
#include <algorithm>
typedef std::deque<int>::iterator Iter;
// Copies a deque iterator range backward through the STL dispatch helper.
// FUNCTION: 0x004D8640 std::copy_backward
Iter (*instantiate_copy_backward)(Iter, Iter, Iter) = &std::copy_backward<Iter, Iter>;
