#include <algorithm>
#include <string>
class CCObject { public: char pad[0xb8]; std::wstring name; };
struct CCObjectPred { bool operator()(CCObject* a, CCObject* b) const { return a->name < b->name; } };
// FUNCTION: 0x00768880 std::_Med3
template void std::_Med3(CCObject**, CCObject**, CCObject**, CCObjectPred);
