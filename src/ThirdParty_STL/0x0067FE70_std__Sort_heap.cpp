#include <algorithm>
namespace CCArea { class CreatureTreeEntry; }
struct CompareByY {
    bool operator()(CCArea::CreatureTreeEntry* const& a, CCArea::CreatureTreeEntry* const& b) const;
};
// FUNCTION: 0x0067FE70 std::_Sort_heap<CCArea::CreatureTreeEntry*,CompareByY>
template void std::_Sort_heap<CCArea::CreatureTreeEntry**, CompareByY>(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, CompareByY);
