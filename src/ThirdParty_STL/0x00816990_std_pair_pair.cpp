#include <string>
#include <utility>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
}
// FUNCTION: 0x00816990 std::pair<std::basic_string<wchar_t>,std::basic_string<wchar_t> >::~pair
template class std::pair<std::wstring, std::wstring>;
void destroy(std::pair<std::wstring, std::wstring>* p) { p->~pair(); }
