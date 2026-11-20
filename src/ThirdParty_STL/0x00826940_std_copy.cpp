#include <vector>
#include <algorithm>
typedef std::vector<bool>::iterator Iter;
// FUNCTION: 0x00826940 std::copy<std::_Vb_iterator,std::_Vb_iterator>
Iter (*force_copy)(Iter, Iter, Iter) = &std::copy<Iter, Iter>;
