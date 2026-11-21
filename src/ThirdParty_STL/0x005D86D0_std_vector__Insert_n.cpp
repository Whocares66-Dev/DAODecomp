#include <vector>
#include <string>
#include <utility>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
}
// Inserts copies of a pair of wide strings into a vector.
// FUNCTION: 0x005D86D0 std::vector::_Insert_n
template class std::vector<std::pair<std::wstring,std::wstring> >;
