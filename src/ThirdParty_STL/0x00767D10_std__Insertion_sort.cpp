#include <algorithm>
#include <string>
class CCObject { public: char pad[0xb8]; std::wstring unkBC; };
struct Pred { bool operator()(CCObject* a, CCObject* b) const { return a->unkBC < b->unkBC; } };
// FUNCTION: 0x00767D10 std::_Insertion_sort<CCObject **>
template void std::_Insertion_sort(CCObject**, CCObject**, Pred);
