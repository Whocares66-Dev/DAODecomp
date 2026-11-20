#include <algorithm>
class CCObject {};
struct CCPred { bool operator()(CCObject* const& a, CCObject* const& b) const { return a < b; } };
// FUNCTION: 0x0076A0B0 std::_Sort_heap<CCObject **,CCPred>
template void std::_Sort_heap<CCObject**, CCPred>(CCObject**, CCObject**, CCPred);
