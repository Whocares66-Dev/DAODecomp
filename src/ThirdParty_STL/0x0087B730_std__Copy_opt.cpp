#include <algorithm>
#include <string>
#pragma inline_depth(0)
namespace InputMapper { struct Entry { int unk0; int unk4; std::wstring name; unsigned char unk24; __forceinline Entry& operator=(const Entry& o) { unk0=o.unk0; unk4=o.unk4; name=o.name; unk24=o.unk24; return *this; } }; }
// FUNCTION: 0x0087B730 std::_Copy_opt
template InputMapper::Entry* std::_Copy_opt(InputMapper::Entry*, InputMapper::Entry*, InputMapper::Entry*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
