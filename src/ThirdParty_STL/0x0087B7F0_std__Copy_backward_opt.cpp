#include <string>
#include <algorithm>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
class InputMapper { public: struct Entry { int unk0, unk4; std::wstring unk8; unsigned char unk24; }; };
// FUNCTION: 0x0087B7F0 std::_Copy_backward_opt
template InputMapper::Entry* std::_Copy_backward_opt(InputMapper::Entry*, InputMapper::Entry*, InputMapper::Entry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
