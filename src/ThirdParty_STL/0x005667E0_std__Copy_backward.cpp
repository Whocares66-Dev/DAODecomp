#include <algorithm>
#include <iterator>
struct OnlineRec84 { int d[21]; bool operator==(const OnlineRec84& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0] < o.d[0]; } };
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* dest, int unused) {
    return std::copy_backward(first, last, dest);
}
}
// FUNCTION: 0x005667E0 std::_Copy_backward<OnlineRec84*,OnlineRec84*>
template OnlineRec84* std::_Copy_backward(OnlineRec84*, OnlineRec84*, OnlineRec84*, int);
