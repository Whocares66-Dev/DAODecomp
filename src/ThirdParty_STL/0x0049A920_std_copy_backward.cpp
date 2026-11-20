#include <algorithm>
struct OfferTag { int d[9]; bool operator==(const OfferTag& o) const { return d[0] == o.d[0]; } bool operator<(const OfferTag& o) const { return d[0] < o.d[0]; } };
namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int) { return std::copy_backward(first, last, result); } }
// FUNCTION: 0x0049A920 std::copy_backward<OfferTag*,OfferTag*>
template OfferTag* std::copy_backward<OfferTag*, OfferTag*>(OfferTag*, OfferTag*, OfferTag*, int);
