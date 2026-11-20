#include <algorithm>
#include <iterator>

namespace OnlineFeatures { struct Achievement { int data[73]; }; }

namespace std {
template<class In, class Out> Out __cdecl _Copy_backward_opt(
    In, In, Out, random_access_iterator_tag,
    _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

template<class In, class Out> Out __cdecl _Copy_backward(
    In first, In last, Out dest)
{
    _Copy_backward_opt(first, last, dest,
        random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(),
        _Range_checked_iterator_tag());
    return dest - (last - first);
}
}

// FUNCTION: 0x004788D0 std::_Copy_backward<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
template OnlineFeatures::Achievement* std::_Copy_backward<OnlineFeatures::Achievement*, OnlineFeatures::Achievement*>(
    OnlineFeatures::Achievement*, OnlineFeatures::Achievement*, OnlineFeatures::Achievement*);
