#include <algorithm>
#include <string>
struct OnlineRec84 { std::wstring w; int d[26]; bool operator==(const OnlineRec84& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0] < o.d[0]; } };
namespace std {
template<class In, class Out> Out _Copy(In first, In last, Out dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x004785F0 std::_Copy<OnlineRec84*,OnlineRec84*>
template OnlineRec84* std::_Copy(OnlineRec84*, OnlineRec84*, OnlineRec84*);
