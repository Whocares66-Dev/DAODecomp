#include <algorithm>
#include <iterator>
struct OnlineRec24 { int d[9]; bool operator==(const OnlineRec24& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec24& o) const { return d[0] < o.d[0]; } };
namespace std {
template<class I, class O> O __cdecl _Copy_backward_opt(I, I, O, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
template<class In, class Out> Out _Copy_backward(In first, In last, Out dest) {
    _Copy_backward_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest - (last - first);
}
}
// FUNCTION: 0x00478810 std::_Copy_backward<OnlineRec24*,OnlineRec24*>
template OnlineRec24* std::_Copy_backward(OnlineRec24*, OnlineRec24*, OnlineRec24*);
