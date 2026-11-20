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

    OfferTag& operator=(const OfferTag& other) {
        text = other.text;
        unk1C = other.unk1C;
        unk1D = other.unk1D;
        unk1E = other.unk1E;
        unk1F = other.unk1F;
        unk20 = other.unk20;
        return *this;
    }
};
} } }

namespace std {
template<>
void fill<EC::Cutscene::Actor::OfferTag*, EC::Cutscene::Actor::OfferTag>(
    EC::Cutscene::Actor::OfferTag* first,
    EC::Cutscene::Actor::OfferTag* last,
    const EC::Cutscene::Actor::OfferTag& value) {
    for (; first != last; ++first)
        *first = value;
}
}

// FUNCTION: 0x00498720 std::fill<OfferTag*,OfferTag>
