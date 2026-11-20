#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Offer { std::wstring w; int d[86];  ~Offer(); bool operator==(const Offer& o) const { return d[0] == o.d[0]; } bool operator<(const Offer& o) const { return d[0] < o.d[0]; } }; Offer::~Offer() {}
namespace std {
template<class _InIt, class _OutIt> inline _OutIt _Copy(_InIt _First, _InIt _Last, _OutIt _Dest) {
    _Copy_opt(_First, _Last, _Dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return (_Dest + (_Last - _First));
}
}
// FUNCTION: 0x004986C0 std::_Copy<Offer*,Offer*>
template Offer* std::_Copy<Offer*,Offer*>(Offer*, Offer*, Offer*);
