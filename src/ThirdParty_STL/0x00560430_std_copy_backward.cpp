#include <algorithm>

struct Elem36 { int d[9]; Elem36& operator=(const Elem36& o) { for (int i = 0; i < 9; i++) d[i] = o.d[i]; return *this; } };

// FUNCTION: 0x00560430 std::_Copy_backward_opt
template Elem36* __cdecl std::_Copy_backward_opt(Elem36*, Elem36*, Elem36*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
