#include <algorithm>
#include <string>
struct AreaEntry { int pad0[6]; std::wstring name; std::wstring path; };
// FUNCTION: 0x0067D410 std::_Copy_opt<AreaEntry*,AreaEntry*>
template AreaEntry* std::_Copy_opt(AreaEntry*, AreaEntry*, AreaEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
