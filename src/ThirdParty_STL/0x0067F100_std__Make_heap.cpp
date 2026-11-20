// Candidate for 0x0067F100 std::_Make_heap<CCArea::CreatureTreeEntry*,CompareByX>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <algorithm>

namespace CCArea {
class CreatureTreeEntry;
}

struct CompareByX {
    bool operator()(CCArea::CreatureTreeEntry* const& a, CCArea::CreatureTreeEntry* const& b) const;
};

// FUNCTION: 0x0067F100 std::_Make_heap<CCArea::CreatureTreeEntry*,CompareByX>
template void std::_Make_heap<CCArea::CreatureTreeEntry**, int, CCArea::CreatureTreeEntry*, CompareByX>(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, CompareByX, int*, CCArea::CreatureTreeEntry**);
