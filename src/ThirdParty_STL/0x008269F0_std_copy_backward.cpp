#include <vector>
#include <algorithm>
typedef std::vector<bool>::iterator Iter;
// FUNCTION: 0x008269F0 std::copy_backward
Iter (*force_it)(Iter, Iter, Iter) = &std::copy_backward<Iter, Iter>;
