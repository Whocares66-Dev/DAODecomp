#pragma inline_depth(8)
#include <string>
#include <vector>
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template __forceinline void _Destroy(wstring*);
}
// FUNCTION: 0x00406A60 std::vector<std::basic_string<wchar_t> >::_Tidy
template class std::vector<std::wstring>;
