#include <algorithm>

namespace CCArea {
class CreatureTreeEntry;
}

struct CompareByY {
    bool operator()(CCArea::CreatureTreeEntry* const& a, CCArea::CreatureTreeEntry* const& b) const;
};

// FUNCTION: 0x0067F140 std::_Make_heap<CCArea::CreatureTreeEntry*,CompareByY>
template void std::_Make_heap<CCArea::CreatureTreeEntry**, int, CCArea::CreatureTreeEntry*, CompareByY>(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, CompareByY, int*, CCArea::CreatureTreeEntry**);
