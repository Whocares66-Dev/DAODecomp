#include <memory>
#include <string>
#include <utility>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
typedef std::pair<std::wstring, std::wstring> Pair;
// FUNCTION: 0x005D8100 std::_Uninit_fill_n
void* force_it = (void*)(void(*)(Pair*, unsigned int, const Pair&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Pair*, unsigned int, Pair>;


