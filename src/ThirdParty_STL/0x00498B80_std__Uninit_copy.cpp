#include <algorithm>
#include <string>
namespace EC { namespace Cutscene { namespace Actor {
struct OfferTag { std::wstring unk0; unsigned char unk1C, unk1D, unk1E, unk1F; int unk20; OfferTag(const OfferTag&); ~OfferTag(); };
} } }
using EC::Cutscene::Actor::OfferTag;
namespace std { template<> __declspec(noinline) void _Construct<OfferTag, OfferTag>(OfferTag* p, const OfferTag& v) { ::new (p) OfferTag(v); } }
// FUNCTION: 0x00498B80 std::_Uninit_copy<OfferTag*,OfferTag*>
template OfferTag* std::_Uninit_copy(OfferTag*, OfferTag*, OfferTag*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

