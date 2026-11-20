#include <algorithm>
class CCObject {};
struct Predicate { bool operator()(CCObject* a, CCObject* b) const; };
// FUNCTION: 0x00768CA0 std::_Median<CCObject **>
template void std::_Median<CCObject**, Predicate>(CCObject**, CCObject**, CCObject**, Predicate);
