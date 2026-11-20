#include <vector>
struct OfferTag { int data[9]; OfferTag(); OfferTag(const OfferTag&); ~OfferTag(); OfferTag& operator=(const OfferTag&); };
// FUNCTION: 0x0049D290 std::vector<OfferTag>::push_back
template class std::vector<OfferTag>;
