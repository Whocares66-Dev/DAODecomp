#include <algorithm>
struct Tail { float g,h; Tail& operator=(const Tail& o) {g=o.g;h=o.h;return *this;} }; struct Inner { float b;int c,d,e,f;Tail tail; Inner& operator=(const Inner& o) {b=o.b;c=o.c;d=o.d;e=o.e;f=o.f;tail=o.tail;return *this;} };struct Elem32 {float a;Inner inner;};
// FUNCTION: 0x0053E210 std::_Copy_backward_opt<Elem32*,Elem32*>
template Elem32* __cdecl std::_Copy_backward_opt(Elem32*, Elem32*, Elem32*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
