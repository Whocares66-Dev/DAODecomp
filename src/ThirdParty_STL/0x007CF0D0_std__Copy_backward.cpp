#include <algorithm>
struct Elem24 { int d[6]; };
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}
// FUNCTION: 0x007CF0D0 std::_Copy_backward<Elem24*>
template Elem24* std::_Copy_backward(Elem24*, Elem24*, Elem24*);
