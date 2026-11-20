#include <vector>
#include <string>
#include <utility>
template<> std::basic_string<wchar_t>::~basic_string();
#pragma inline_depth(255)
// FUNCTION: 0x007B4F80 std::vector<std::pair<std::basic_string<wchar_t>,int>>::_Tidy
template class std::vector<std::pair<std::wstring, int> >;
