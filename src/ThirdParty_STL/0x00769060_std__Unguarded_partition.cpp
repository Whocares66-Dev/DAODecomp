#include <algorithm>
#include <string>
class CCObject { public: char pad[0xb8]; std::wstring name; };
struct Predicate { bool operator()(CCObject* a, CCObject* b) const { return a->name < b->name; } };
// FUNCTION: 0x00769060 std::_Unguarded_partition<CCObject **>
template std::pair<CCObject**, CCObject**> std::_Unguarded_partition(CCObject**, CCObject**, Predicate);
