#include <vector>
#include <algorithm>
typedef std::vector<bool>::iterator Iter;
// FUNCTION: 0x008264E0 std::_Copy_opt<std::_Vb_iterator,std::_Vb_iterator>
Iter (*force_copy)(Iter, Iter, Iter, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) = &std::_Copy_opt<Iter, Iter>;
