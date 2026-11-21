#include <algorithm>
struct TintBlock { int data[47]; TintBlock& operator=(const TintBlock&); };
namespace std {
template<class In, class Out> Out _Copy(In first, In last, Out dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x006A4D60 std::_Copy<TintBlock*,TintBlock*>
template TintBlock* std::_Copy(TintBlock*, TintBlock*, TintBlock*);
