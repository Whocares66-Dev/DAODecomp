#include <algorithm>
#include <vector>
typedef std::vector<int>::iterator Iter;
// FUNCTION: 0x00504500 std::_Remove_copy
Iter (*force_it)(int*, int*, Iter, const int&, std::_Range_checked_iterator_tag) = &std::_Remove_copy<int*, Iter, int>;
