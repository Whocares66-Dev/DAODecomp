#define _SECURE_SCL 1
#include <algorithm>
struct AreaEntry { int d[20]; AreaEntry& operator=(const AreaEntry& o) { for (int i=0;i<20;++i) d[i]=o.d[i]; return *this; } };
// FUNCTION: 0x0067BD70 std::_Copy_backward_opt<AreaEntry*,AreaEntry*>
template AreaEntry* std::_Copy_backward_opt<AreaEntry*,AreaEntry*>(AreaEntry*, AreaEntry*, AreaEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
