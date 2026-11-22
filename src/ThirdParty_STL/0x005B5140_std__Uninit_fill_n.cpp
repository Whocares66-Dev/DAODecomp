#include <memory>
#include <string>
#include <utility>
// The executable supplies this constructor; keep its definition out of this unit.
namespace std {
template<> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
template<> basic_string<wchar_t>::~basic_string();
}
typedef std::pair<std::wstring, std::wstring> Pair;
// FUNCTION: 0x005B5140 std::_Uninit_fill_n
void (*force_it)(Pair*, unsigned int, const Pair&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) = &std::_Uninit_fill_n<Pair*, unsigned int, Pair>;

