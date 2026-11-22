#include <string>
#include <memory>
#include <utility>
typedef std::pair<std::wstring, std::wstring> Pair;
namespace std {
template __declspec(noinline) pair<wstring,wstring>::~pair();
template<> __forceinline void _Destroy(Pair* ptr) { ptr->~Pair(); }
template<> __declspec(noinline) basic_string<wchar_t>::basic_string(const basic_string&);
template<> __forceinline pair<wstring,wstring>::pair(const wstring& firstValue, const wstring& secondValue)
    : first(firstValue), second(secondValue) {}
template<> __forceinline void _Construct(Pair* ptr, const Pair& value) {
    void* storage = ptr;
    ::new (storage) Pair(value.first, value.second);
}
}
// FUNCTION: 0x005D70D0 std::_Uninit_copy
template Pair* std::_Uninit_copy(Pair*, Pair*, Pair*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);


