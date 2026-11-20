#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
namespace InputMapper { struct Entry { int unk0[2]; std::wstring name; int unk24; }; }
// FUNCTION: 0x0087BC40 std::vector<InputMapper::Entry>::_Tidy
template class std::vector<InputMapper::Entry>;
