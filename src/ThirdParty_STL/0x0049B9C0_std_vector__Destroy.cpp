#include <vector>
#include <string>
struct OfferTag { std::wstring w; int d[2]; ~OfferTag(); bool operator==(const OfferTag& o) const { return d[0] == o.d[0]; } bool operator<(const OfferTag& o) const { return d[0] < o.d[0]; } };
OfferTag::~OfferTag() {}
// FUNCTION: 0x0049B9C0 std::vector<OfferTag>::_Destroy
template class std::vector<OfferTag>;
