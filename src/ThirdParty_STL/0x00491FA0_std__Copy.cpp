#include <algorithm>
struct OnlineRec48 { int data[18]; };
namespace std {
template<class In, class Out> Out* _Copy(In* first, In* last, Out* dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
template OnlineRec48* _Copy(OnlineRec48*, OnlineRec48*, OnlineRec48*);
}
// FUNCTION: 0x00491FA0 std::_Copy<OnlineRec48*,OnlineRec48*>
