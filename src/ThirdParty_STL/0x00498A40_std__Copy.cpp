#include <algorithm>
namespace EC { namespace Cutscene { namespace Actor { struct OfferTag { int d[9]; OfferTag& operator=(const OfferTag&); }; } } }
namespace std {
template<class In, class Out> Out _Copy(In first, In last, Out dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x00498A40 std::_Copy<OfferTag*,OfferTag*>
template EC::Cutscene::Actor::OfferTag* std::_Copy(EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*);
