#include <algorithm>
class CCArea { public: struct CreatureTreeEntry; };
struct CompareByX { bool operator()(CCArea::CreatureTreeEntry*, CCArea::CreatureTreeEntry*) const; };
// FUNCTION: 0x00680C00 std::_Sort
template void std::_Sort(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, int, CompareByX);
