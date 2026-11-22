#include <memory>
#include <string>
#include <utility>
typedef std::pair<std::wstring, std::wstring> Pair;
// Keep the string copy out of line while exposing the aggregate copy.
template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::wstring&);
template __forceinline std::pair<std::wstring, std::wstring>::pair(const Pair&);
template __forceinline void std::_Construct<Pair, Pair>(Pair*, const Pair&);
template __declspec(noinline) std::pair<std::wstring, std::wstring>::~pair();
// FUNCTION: 0x005B5060 std::_Uninit_copy
void* force_it = (void*)(Pair*(*)(Pair*, Pair*, Pair*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<Pair*, Pair*>;
