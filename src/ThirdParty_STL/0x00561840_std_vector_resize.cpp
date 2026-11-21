#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
struct Elem36 { int unk0[2]; std::wstring unk8; };
// FUNCTION: 0x00561840 std::vector<Elem36>::resize
template class std::vector<Elem36>;
