#include <vector>
#include <string>
namespace EC { namespace Cutscene { namespace Actor {
struct OfferTag { std::wstring w; int d[2]; ~OfferTag(); bool operator==(const OfferTag& o) const { return d[0] == o.d[0]; } bool operator<(const OfferTag& o) const { return d[0] < o.d[0]; } };
OfferTag::~OfferTag() {}
} } }
// FUNCTION: 0x0049BB30 std::vector<EC::Cutscene::Actor::OfferTag>::erase
template class std::vector<EC::Cutscene::Actor::OfferTag>;
