#include <algorithm>

namespace CCArea {
class CreatureTreeEntry;
}

struct CompareByX {
    bool operator()(CCArea::CreatureTreeEntry* const& a, CCArea::CreatureTreeEntry* const& b) const;
};

// FUNCTION: 0x0067FE20 std::_Sort_heap<CCArea::CreatureTreeEntry*,CompareByX>
template void std::_Sort_heap<CCArea::CreatureTreeEntry**, CompareByX>(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, CompareByX);
