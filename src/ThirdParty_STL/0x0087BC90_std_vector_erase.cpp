#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
class InputMapper { public: struct Entry { int unk0[2]; std::wstring unk8; int unk24; }; };
// FUNCTION: 0x0087BC90 std::vector<InputMapper::Entry>::erase
template class std::vector<InputMapper::Entry>;
