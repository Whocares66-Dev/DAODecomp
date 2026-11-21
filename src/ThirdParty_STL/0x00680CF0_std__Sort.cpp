#include <algorithm>
namespace CCArea { class CreatureTreeEntry; }
struct CompareByY {
    bool operator()(CCArea::CreatureTreeEntry* const& a, CCArea::CreatureTreeEntry* const& b) const;
};
// FUNCTION: 0x00680CF0 std::_Sort<CCArea::CreatureTreeEntry*,int,CompareByY>
template void std::_Sort(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, int, CompareByY);
