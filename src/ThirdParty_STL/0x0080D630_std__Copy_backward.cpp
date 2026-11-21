#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)

namespace std {
struct TagC {};
template<class I, class O, class A, class B, class C> O __cdecl _Copy_backward_opt(I, I, O, A, B, C);
template<class I, class O> O __cdecl _Copy_backward(I first, I last, O volatile dest)
{
    return _Copy_backward_opt(first, last, dest, dest, dest, TagC());
}
}
// FUNCTION: 0x0080D630 std::_Copy_backward<MapTrailPoint*,MapTrailPoint*>
template MapTrailPoint* std::_Copy_backward<MapTrailPoint*,MapTrailPoint*>(MapTrailPoint*, MapTrailPoint*, MapTrailPoint*);
