#include <algorithm>
namespace OnlineFeatures { struct Achievement { int data[73]; }; }
namespace std {
template<class In, class Out> Out _Copy(In first, In last, Out dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x00478650 std::_Copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
template OnlineFeatures::Achievement* std::_Copy(OnlineFeatures::Achievement*, OnlineFeatures::Achievement*, OnlineFeatures::Achievement*);
