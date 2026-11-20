#include <algorithm>
namespace EC { namespace Cutscene { namespace Actor { struct OfferTag { int d[9]; OfferTag& operator=(const OfferTag&); }; } } }
template<> EC::Cutscene::Actor::OfferTag* __cdecl std::_Copy_backward_opt<EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, std::forward_iterator_tag>(EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}
// FUNCTION: 0x004987D0 std::_Copy_backward<OfferTag*,OfferTag*>
template EC::Cutscene::Actor::OfferTag* std::_Copy_backward(EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*);
