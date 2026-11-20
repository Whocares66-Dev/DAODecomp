#include <algorithm>
#include <string>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace EC { namespace Cutscene { namespace Actor {
struct OfferTag {
    std::wstring text;
    unsigned char unk1C;
    unsigned char unk1D;
    unsigned char unk1E;
    unsigned char unk1F;
    int unk20;
};
} } }
// FUNCTION: 0x00497F20 std::_Copy_opt<OfferTag*,OfferTag*>
template EC::Cutscene::Actor::OfferTag* std::_Copy_opt<EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*>(EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
