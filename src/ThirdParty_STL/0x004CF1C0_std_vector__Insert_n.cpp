#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
#include <vector>
template<> void std::vector<std::wstring>::_Destroy(std::wstring*, std::wstring*);
template<> std::basic_string<wchar_t>::~basic_string();
// FUNCTION: 0x004CF1C0 std::vector<std::basic_string<wchar_t>>::_Insert_n
template class std::vector<std::wstring>;
