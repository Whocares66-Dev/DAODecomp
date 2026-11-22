#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
#include <list>
// FUNCTION: 0x004E0820 std::list<std::basic_string<wchar_t>>::sort
template class std::list<std::wstring>;
