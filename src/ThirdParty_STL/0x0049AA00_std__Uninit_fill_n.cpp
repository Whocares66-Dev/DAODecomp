#include <memory>
struct OfferTag { int data[9]; OfferTag(const OfferTag&); ~OfferTag(); };
namespace std {
template<> void _Construct<OfferTag, OfferTag>(OfferTag*, const OfferTag&);
}
// Copies OfferTag values into successive uninitialized elements.
// FUNCTION: 0x0049AA00 std::_Uninit_fill_n<OfferTag*,unsigned int,OfferTag>
template void std::_Uninit_fill_n(OfferTag*, unsigned int, const OfferTag&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
