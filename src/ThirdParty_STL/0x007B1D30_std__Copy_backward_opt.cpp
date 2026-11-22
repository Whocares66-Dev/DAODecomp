#include <algorithm>
#include <new>
#pragma push_macro("VectorUA4f")
#define VectorUA4f(...) VectorUA4f(__VA_ARGS__) throw() __pragma(pop_macro("VectorUA4f"))
#include "Math/VectorUA4f.h"

// Isolate the legacy vector declaration embedded in Rec4C.h.
#pragma push_macro("Math")
#define Math Rec4CLegacyMath
#define v __pragma(pop_macro("Math")) v

// Supply the assignment declarations missing from the record header.
#pragma push_macro("wstring")
#define wstring(...) wstring(__VA_ARGS__); wstring& operator=(const wstring&) __pragma(pop_macro("wstring"))
#define Rec4C(...) Rec4C(__VA_ARGS__); Rec4C& operator=(const Rec4C&)
#include "Rec4C.h"
#undef Rec4C
#undef wstring
#undef v

__forceinline Rec4C& Rec4C::operator=(const Rec4C& src) {
    name = src.name;
    other = src.other;
    unk38 = src.unk38;
    Math::VectorUA4f* p = &vec;
    __assume(p != 0);
    ::new (p) Math::VectorUA4f(src.vec);
    return *this;
}
// FUNCTION: 0x007B1D30 std::_Copy_backward_opt<Rec4C*,Rec4C*,std::random_access_iterator_tag>
template Rec4C* std::_Copy_backward_opt<Rec4C*, Rec4C*, std::random_access_iterator_tag>(Rec4C*, Rec4C*, Rec4C*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
