#include <algorithm>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

template<> AddInRecord* __cdecl std::_Copy_backward_opt<AddInRecord*, AddInRecord*, std::forward_iterator_tag>(AddInRecord*, AddInRecord*, AddInRecord*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x005F2DE0 std::_Copy_backward_opt
template AddInRecord* __cdecl std::_Copy_backward_opt(AddInRecord*, AddInRecord*, AddInRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
