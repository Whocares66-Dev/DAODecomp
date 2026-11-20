#include <algorithm>
#include <iterator>
struct Elem { int d[1]; };
namespace std {
struct TagC {};
template<class I, class O, class A, class B, class C> O __cdecl _Copy_backward_opt(I, I, O, A, B, C);
template<class I, class O> O __cdecl _Copy_backward(I first, I last, O volatile dest)
{
    return _Copy_backward_opt(first, last, dest, dest, dest, TagC());
}
}
// FUNCTION: 0x00822DF0 std::_Copy_backward<Elem*,Elem*>
template Elem* std::_Copy_backward<Elem*,Elem*>(Elem*, Elem*, Elem*);
