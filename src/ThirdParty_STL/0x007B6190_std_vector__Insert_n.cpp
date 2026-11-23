#include <string>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >&);
}
#include <vector>
#include <utility>
typedef std::pair<std::wstring,int> Elem;
template<> void std::vector<Elem>::_Destroy(pointer, pointer);
namespace std { template<> void fill(Elem*, Elem*, const Elem&); }
// FUNCTION: 0x007B6190 std::vector::_Insert_n
template class std::vector<Elem>;
