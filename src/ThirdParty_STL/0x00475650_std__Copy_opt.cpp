#include <xutility>
#include <StdWString.h>
struct PrereqItem { std::wstring name; int unk1C; int unk20; std::wstring value; };
// FUNCTION: 0x00475650 std::_Copy_opt<PrereqItem*,PrereqItem*>
template PrereqItem* std::_Copy_opt(PrereqItem*, PrereqItem*, PrereqItem*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
