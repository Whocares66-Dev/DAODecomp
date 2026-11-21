#include <algorithm>
#include <string>
struct CCObject { char pad[0xb8]; std::wstring name; };
struct Pred { bool operator()(CCObject* a, CCObject* b) const { return a->name < b->name; } };
// FUNCTION: 0x00768D50 std::_Adjust_heap
 template void std::_Adjust_heap(CCObject**, int, int, CCObject*, Pred);
