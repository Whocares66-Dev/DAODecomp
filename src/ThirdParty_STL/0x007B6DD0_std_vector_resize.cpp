#include <vector>
#include <string>
#include <utility>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
// FUNCTION: 0x007B6DD0 std::vector::resize
template class std::vector<std::pair<std::wstring,int> >;
