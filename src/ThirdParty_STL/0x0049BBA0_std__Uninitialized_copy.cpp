#include <vector>
struct OfferTag { int d[9]; bool operator==(const OfferTag& o) const { return d[0] == o.d[0]; } bool operator<(const OfferTag& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x0049BBA0 std::vector<OfferTag>::_Ucopy
template class std::vector<OfferTag>;
