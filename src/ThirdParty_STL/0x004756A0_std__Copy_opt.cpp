#pragma inline_depth(0)
#include <string>
#include <algorithm>
struct PRCItem { std::wstring name; int unk1C; __forceinline PRCItem& operator=(const PRCItem& rhs) { name = rhs.name; unk1C = rhs.unk1C; return *this; } };
// FUNCTION: 0x004756A0 std::_Copy_opt<PRCItem*,PRCItem*>
template PRCItem* std::_Copy_opt<PRCItem*, PRCItem*, std::random_access_iterator_tag>(PRCItem*, PRCItem*, PRCItem*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
