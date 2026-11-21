#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >&); }
struct PRCItem { std::wstring text; int unk1C; PRCItem& operator=(const PRCItem& x); };
// FUNCTION: 0x00482E20 std::vector<PRCItem>::_Insert_n
template class std::vector<PRCItem>;
