#include <string>
#include <algorithm>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
struct PrereqItem { std::wstring first; int unk1C; int unk20; std::wstring second; };
// FUNCTION: 0x00475780 std::_Copy_backward_opt<PrereqItem*,PrereqItem*>
template PrereqItem* __cdecl std::_Copy_backward_opt(PrereqItem*, PrereqItem*, PrereqItem*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
